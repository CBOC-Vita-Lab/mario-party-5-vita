#define _MATH_H
#include "REL/m544Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "dolphin/gx.h"

#include <string.h>

// The original calls sprintf through a non-variadic declaration (no crclr emitted); all args are pointers.
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif

double sin(double);
double cos(double);

// The original callers see this as returning s32 (no extsh on the result).
s32 fn_1_18E8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);

// Spawn schedule of the ten targets (bss_8D8).
typedef struct M544Spawn_s {
    s16 delay;      // 0x00 frames before the target appears
    s16 stay;       // 0x02 frames it stays up
    s16 kind;       // 0x04 model slot (0..5 normal, 6..9 bonus)
} M544Spawn;

// Hit effect/marker slot (bss_828, 4 entries of 0x2C).
typedef struct M544Obj_s {
    Vec posA;       // 0x00
    Vec posB;       // 0x0C
    s32 unk18;      // 0x18
    s32 unk1C;      // 0x1C
    s32 unk20;      // 0x20
    s32 unk24;      // 0x24
    f32 unk28;      // 0x28
} M544Obj;

// Game state, bss of this unit.
void *lbl_1_bss_820;
s16 lbl_1_bss_824;
s16 lbl_1_bss_826;
M544Obj lbl_1_bss_828[4];
M544Spawn lbl_1_bss_8D8[10];
M544Work *lbl_1_bss_914;

#ifndef TARGET_PC
static
#endif
s32 fn_1_4328(M544Work *arg0); // TARGET_PC: m544Dll.h declares it non-static (m544.c calls it)
s32 fn_1_4E08(void);
s32 fn_1_4E3C(void);
s32 fn_1_4EB4(void);
s32 fn_1_5098(void);
s32 fn_1_511C(void);
s32 fn_1_5158(void);
s32 fn_1_5514(void);
s32 fn_1_5544(void);
void fn_1_5574(void);
void fn_1_5B0C(void);
void fn_1_5C48(void);
s32 fn_1_5E38(void);
s32 fn_1_5EFC(s16 arg0);
s32 fn_1_614C(s16 arg0);
s32 fn_1_6274(s16 arg0);
s32 fn_1_65EC(void);
s32 fn_1_6B64(void);
void fn_1_6E9C(s16 arg0);
s32 fn_1_6F38(s16 arg0, s16 arg1);
s32 fn_1_7288(void);
s32 fn_1_753C(void);
s32 fn_1_7F30(void);
s16 fn_1_817C(void);
void fn_1_8710(s32 arg0, s32 arg1);
void fn_1_86BC(void);
void fn_1_B36C(void);
void fn_1_89AC(OMOBJ *obj);
void fn_1_8E98(s32 arg0, s32 arg1);
void fn_1_91B4(s32 arg0, s32 arg1);
s32 fn_1_9364(s32 arg0, s32 arg1);
void fn_1_95D8(s32 arg0, s32 arg1);
void fn_1_9798(s16 arg0);
s16 fn_1_9C84(s16 arg0);

char lbl_1_data_3B8[] = "%s";
char lbl_1_data_3BB[] = "g003m1-itemhook_R";


// Byte-offset access to the per-player records, as the original indexes them (offsets from the work start).
#define PL_S(type, i, off) (*(type *) ((u8 *) lbl_1_bss_914 + (i) * 0x1C + (off)))

#define MODEL(i) (lbl_1_bss_914->models[i].modelId)

s32 fn_1_4328(M544Work *arg0)
{
    s32 ret = 1;
    s16 tbl[10] = { 5, 6, 7, 8, 9, 9, 9, 9, 9, 9 };
    s16 i;
    s16 j;
    s16 k;
    s16 r;

    memset(&lbl_1_bss_D0, 0, 0x60);
    memset(&lbl_1_bss_80, 0, 0x50);
    memset(&lbl_1_bss_C, 0, 0x74);
    for (i = 0; i < 6; i++) {
        lbl_1_bss_D0.fxPlaying[i] = -1;
    }
    lbl_1_bss_914 = arg0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_80[i].scale.x = 1.0f;
        lbl_1_bss_80[i].scale.y = 1.0f;
        lbl_1_bss_80[i].scale.z = 1.0f;
        lbl_1_bss_80[i].hook = CharModelItemHookGet(lbl_1_bss_914->pl[i].charNo, 1, 0);
    }
    sprintf(lbl_1_bss_C.name, lbl_1_data_3B8, lbl_1_data_3BB);
    lbl_1_bss_C.alpha = 1.0f;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_8D8[i].delay = (frandmod(0x2D) + 5) * 6;
        lbl_1_bss_8D8[i].stay = (frandmod(0xF) + 5) * 6;
        r = frandmod(0xB);
        if (i >= 10 || r <= tbl[i]) {
            lbl_1_bss_8D8[i].kind = frandmod(6);
        } else {
            lbl_1_bss_8D8[i].kind = frandmod(4) + 6;
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_914->pl[i].dif != 0) {
            fn_1_9798(i);
        }
    }
    i = 0;
    j = 0;
    k = 0;
    for (; i < 10; i++, j++, k++) {
        MODEL(k) = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_914->data[j], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODEL(k), 1);
        Hu3DModelCameraSet(MODEL(k), 1);
        Hu3DModelLayerSet(MODEL(k), 2);
        Hu3DModelShadowSet(MODEL(k));
        lbl_1_bss_914->models[k].pos.x = 0.0f;
        lbl_1_bss_914->models[k].pos.y = 0.0f;
        lbl_1_bss_914->models[k].pos.z = 0.0f;
        lbl_1_bss_914->models[k].rot.x = 0.0f;
        lbl_1_bss_914->models[k].rot.y = 0.0f;
        lbl_1_bss_914->models[k].rot.z = -50.0f;
    }
    Hu3DModelAttrReset(MODEL(lbl_1_bss_8D8[0].kind), 1);
    Hu3DModelHookSet(MODEL(0x22), lbl_1_bss_C.name, MODEL(lbl_1_bss_8D8[0].kind));
    i = 0;
    k = 10;
    for (; i < 2; i++, k++) {
        MODEL(k) = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_914->data[10], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODEL(k), 1);
        Hu3DModelCameraSet(MODEL(k), 1);
        Hu3DModelLayerSet(MODEL(k), 0);
        Hu3DModelShadowSet(MODEL(k));
        Hu3DModelAttrReset(MODEL(k), 1);
        lbl_1_bss_914->models[k].pos.x = 0.0f;
        lbl_1_bss_914->models[k].pos.y = 0.0f;
        lbl_1_bss_914->models[k].pos.z = 0.0f;
        lbl_1_bss_914->models[k].rot.x = 0.0f;
        lbl_1_bss_914->models[k].rot.y = 0.0f;
        lbl_1_bss_914->models[k].rot.z = 0.0f;
        Hu3DModelHookSet(MODEL(i + 0x20), lbl_1_bss_80[i].hook, MODEL(k));
    }
    i = 0;
    for (; i < 4; i++) {
        MODEL(i + 0xC) = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_914->data[11], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODEL(i + 0xC), 1);
        Hu3DModelCameraSet(MODEL(i + 0xC), 1);
        Hu3DModelLayerSet(MODEL(i + 0xC), 0);
        Hu3DMotionSpeedSet(MODEL(i + 0xC), 0.0f);
        Hu3DMotionTimeSet(MODEL(i + 0xC), 0.0f);
    }
    k = 0x10;
    for (; k <= 0x13; k++) {
        MODEL(k) = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_914->data[12], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODEL(k), 1);
        Hu3DModelCameraSet(MODEL(k), 1);
        Hu3DModelLayerSet(MODEL(k), 0);
        Hu3DMotionSpeedSet(MODEL(i + 0xC), 0.0f);
        Hu3DMotionTimeSet(MODEL(i + 0xC), 0.0f);
    }
    fn_1_2330();
    fn_1_34D0();
    fn_1_5C48();
    lbl_1_bss_D0.timer = fn_1_1A1C(0, 5, 0, 292.0f, 64.0f);
    return ret;
}

s32 fn_1_4E08(void)
{
    s32 ret = 0;

    fn_1_7F30();
    fn_1_5C48();
    return ret;
}

s32 fn_1_4E3C(void)
{
    s32 ret = 1;

    if (lbl_1_bss_D0.flag2E == 0) {
        fn_1_3F28();
        lbl_1_bss_D0.flag2E = 1;
    }
    lbl_1_bss_D0.mode = 0;
    lbl_1_bss_D0.unk6 = 0;
    fn_1_5C48();
    return ret;
}

s32 fn_1_4EB4(void)
{
    s32 plIdx;
    s32 sum;
    s32 ret;

    ret = 0;
    sum = 0;
    switch (lbl_1_bss_D0.mode) {
        case 0:
            sum += fn_1_6B64();
            sum += fn_1_65EC();
            if ((s16) sum != 0) {
                fn_1_1AE4(lbl_1_bss_D0.timer);
                lbl_1_bss_D0.mode++;
            }
            break;
        case 1:
            sum = fn_1_5E38();
            if ((s16) sum != 0) {
                lbl_1_bss_D0.mode++;
            }
            break;
        case 2:
            lbl_1_bss_D0.mode++;
            break;
        case 3:
            if (lbl_1_bss_D0.unk20 != 0) {
                MgSeqWinnerSet(lbl_1_bss_914->pl[lbl_1_bss_D0.unk20 & 1].charNo, -1, -1, -1);
                plIdx = lbl_1_bss_914->pl[lbl_1_bss_D0.unk20 & 1].plIdx;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[plIdx].mgCoinBonus = 10;
                }
            } else {
                MgSeqWinnerSet(-1, -1, -1, -1);
            }
            lbl_1_bss_D0.flag2E = 0;
            ret = 1;
            break;
    }
    fn_1_5C48();
    return ret;
}

s32 fn_1_5098(void)
{
    s32 ret = 0;

    if (lbl_1_bss_D0.flag2E == 0) {
        fn_1_3F58(1, 0x64);
        lbl_1_bss_D0.flag2E = 1;
    }
    lbl_1_bss_D0.unk6 = 0;
    lbl_1_bss_D0.mode = 0;
    fn_1_753C();
    fn_1_5C48();
    return ret;
}

s32 fn_1_511C(void)
{
    s32 ret = 0;

    ret = fn_1_817C();
    fn_1_753C();
    fn_1_5C48();
    return ret;
}

#define ANIM_SET(a, no, attrReset_) \
    do { \
        (a)->motNo = (no); \
        (a)->speed = 1.0f; \
        (a)->time = 0.0f; \
        (a)->attr = 0; \
        (a)->attrReset = (attrReset_); \
    } while (0)

s32 fn_1_5158(void)
{
    M544Anim *anim;
    f32 spd;
    s32 ret = 0;

    if (lbl_1_bss_914->flag178 == 0) {
        if (lbl_1_bss_D0.unk20 != 0) {
            CharModelVoicePanSet(lbl_1_bss_914->pl[lbl_1_bss_D0.unk20 & 1].charNo, 0x40);
            CharModelFxFlagSet(lbl_1_bss_914->pl[lbl_1_bss_D0.unk20 & 1].charNo, 1);
            anim = &lbl_1_bss_914->anim[lbl_1_bss_D0.unk20 & 1];
            ANIM_SET(anim, 5, 0x40000001);
            anim = &lbl_1_bss_914->anim[(lbl_1_bss_D0.unk20 & 2) >> 1];
            ANIM_SET(anim, 6, 0x40000001);
        } else {
            anim = &lbl_1_bss_914->anim[0];
            ANIM_SET(anim, 6, 0x40000001);
            anim = &lbl_1_bss_914->anim[1];
            ANIM_SET(anim, 6, 0x40000001);
            CharModelVoicePanSet(lbl_1_bss_914->pl[0].charNo, 0x30);
            CharModelVoicePanSet(lbl_1_bss_914->pl[1].charNo, 0x50);
            CharLoseVoicePlay(lbl_1_bss_914->pl[0].charNo, lbl_1_bss_914->pl[1].charNo, -1, -1);
        }
        lbl_1_bss_914->flag178 = 1;
    }
    spd = 10.0f;
    if (lbl_1_bss_D0.unk20 == 0) {
        fn_1_18E8(&lbl_1_bss_914->models[32].rot.y, spd, 90.0f, 0.0f);
        fn_1_18E8(&lbl_1_bss_914->models[33].rot.y, spd, -90.0f, 0.0f);
    } else if ((lbl_1_bss_D0.unk20 & 1) != 0) {
        fn_1_18E8(&lbl_1_bss_914->models[33].rot.y, spd, -90.0f, -30.0f);
    } else {
        fn_1_18E8(&lbl_1_bss_914->models[32].rot.y, spd, 90.0f, 29.0f);
    }
    fn_1_5C48();
    return ret;
}

s32 fn_1_5514(void)
{
    s32 ret = 1;

    fn_1_5C48();
    return ret;
}

s32 fn_1_5544(void)
{
    s32 ret = 1;

    fn_1_4308();
    return ret;
}

void fn_1_5574(void)
{
    HU3DMODEL *modelP;
    M544Anim *anim;

    anim = &lbl_1_bss_914->anim[2];
    Hu3DModelObjMtxGet(MODEL(0x22), lbl_1_bss_C.name, lbl_1_bss_C.mtx);
    modelP = &Hu3DData[MODEL(lbl_1_bss_8D8[lbl_1_bss_C.idx].kind)];
    if (anim->motNo == 0) {
        modelP->rot.z = -50.0f;
        if (anim->motNo == anim->motPrev && anim->time == 1.0f) {
            Hu3DModelHookSet(MODEL(0x22), lbl_1_bss_C.name, MODEL(lbl_1_bss_8D8[lbl_1_bss_C.idx].kind));
            lbl_1_bss_C.sel = 0;
        }
    }
    if (anim->motNo == 1) {
        if (anim->motNo != anim->motPrev) {
            Hu3DModelHookObjReset(MODEL(0x22), lbl_1_bss_C.name);
        }
        lbl_1_bss_C.sel = 1;
    }
    if (lbl_1_bss_C.flag == 1) {
        lbl_1_bss_C.sel = 2;
    }
    switch (lbl_1_bss_C.sel) {
        case 0:
            PSMTXIdentity(modelP->mtx);
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.x = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.y = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.z = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.x = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.y = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.z = -50.0f;
            return;
        case 2:
            break;
        case 1:
            PSMTXIdentity(modelP->mtx);
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.x = lbl_1_bss_C.mtx[0][3];
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.y = lbl_1_bss_C.mtx[1][3];
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos.z = lbl_1_bss_C.mtx[2][3];
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.x = -7.5f * (1.0f + anim->time);
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.y = 0.0f;
            lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.z = 0.0f;
    }
}

void fn_1_5B0C(void)
{
    s16 i;

    for (i = 0; i < 0x23; i++) {
        Hu3DModelPosSet(MODEL(i), lbl_1_bss_914->models[i].pos.x, lbl_1_bss_914->models[i].pos.y, lbl_1_bss_914->models[i].pos.z);
        Hu3DModelRotSet(MODEL(i), lbl_1_bss_914->models[i].rot.x, lbl_1_bss_914->models[i].rot.y, lbl_1_bss_914->models[i].rot.z);
    }
}

void fn_1_5C48(void)
{
    s16 i;

    fn_1_5574();
    for (i = 0; i < 0x23; i++) {
        Hu3DModelPosSet(MODEL(i), lbl_1_bss_914->models[i].pos.x, lbl_1_bss_914->models[i].pos.y, lbl_1_bss_914->models[i].pos.z);
        Hu3DModelRotSet(MODEL(i), lbl_1_bss_914->models[i].rot.x, lbl_1_bss_914->models[i].rot.y, lbl_1_bss_914->models[i].rot.z);
    }
    fn_1_9C0(0);
    lbl_1_bss_4->rot.x = lbl_1_bss_8->rot.x;
    lbl_1_bss_4->rot.y = lbl_1_bss_8->rot.y;
    lbl_1_bss_4->dist = lbl_1_bss_8->zoom;
    lbl_1_bss_4->target.x = lbl_1_bss_8->target.x;
    lbl_1_bss_4->target.z = lbl_1_bss_8->target.y;
    fn_1_1168();
    fn_1_1570();
}

s32 fn_1_5E38(void)
{
    s32 ret;
    s16 i;

    ret = 1;
    for (i = 0; i < 2; i++) {
        switch (lbl_1_bss_80[i].mode) {
            case 0:
                break;
            case 1:
                ret = (s16) (ret * fn_1_5EFC(i));
                break;
            case 2:
                ret = (s16) (ret * fn_1_614C(i));
                break;
            case 3:
                ret = (s16) (ret * fn_1_6274(i));
                break;
        }
    }
    return ret;
}

s32 fn_1_5EFC(s16 arg0)
{
    M544Anim *anim;
    s32 ret;

    anim = &lbl_1_bss_914->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_80[arg0].step) {
        case 0:
            ANIM_SET(anim, 2, 0x40000001);
            lbl_1_bss_80[arg0].step++;
            break;
        case 1:
            if (anim->endFlag != 0) {
                if (lbl_1_bss_80[arg0].cnt >= 1) {
                    lbl_1_bss_80[arg0].step++;
                } else {
                    fn_1_8710(arg0, lbl_1_bss_80[arg0].cnt);
                    ANIM_SET(anim, 3, 0);
                    fn_1_4098(2, 0x7F, (arg0 * 32) + 0x30);
                }
                lbl_1_bss_80[arg0].cnt++;
            }
            break;
        case 2:
            if (lbl_1_bss_80[arg0].timer++ > 0x3C) {
                lbl_1_bss_80[arg0].timer = 0;
                lbl_1_bss_80[arg0].step++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_614C(s16 arg0)
{
    M544Anim *anim;
    s16 i;
    s32 ret;

    anim = &lbl_1_bss_914->anim[arg0];
    ret = 0;
    if (lbl_1_bss_80[arg0].unkA == 0) {
        for (i = 0x10; i <= 0x13; i++) {
            if ((Hu3DModelAttrGet(MODEL(i)) & 1) == 0) {
                fn_1_4098(3, 0x7F, (arg0 * 32) + 0x30);
                lbl_1_bss_80[arg0].unkA = 1;
            }
        }
    }
    if (lbl_1_bss_80[arg0].timer++ > 0x3C) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_6274(s16 arg0)
{
    M544Anim *anim;
    s32 ret;

    anim = &lbl_1_bss_914->anim[arg0];
    ret = 0;
    switch (lbl_1_bss_80[arg0].step) {
        case 0:
            ANIM_SET(anim, 2, 0x40000001);
            lbl_1_bss_80[arg0].step++;
            break;
        case 1:
            if (anim->endFlag != 0) {
                lbl_1_bss_80[arg0].step++;
            }
            break;
        case 2:
            if (lbl_1_bss_80[arg0].timer++ > 0x3C) {
                fn_1_35DC(arg0);
                lbl_1_bss_80[arg0].timer = 0;
                lbl_1_bss_80[arg0].step++;
            }
            break;
        case 3:
            if (lbl_1_bss_D0.ptclFlag == 0) {
                fn_1_35DC(arg0);
            }
            if (lbl_1_bss_80[arg0].timer++ > 0xB4 || lbl_1_bss_D0.ptclFlag != 0) {
                lbl_1_bss_80[arg0].timer = 0;
                lbl_1_bss_80[arg0].step++;
            }
            break;
        case 4:
            if (lbl_1_bss_80[arg0].timer++ > 0x3C) {
                fn_1_4098(4, 0x7F, (arg0 * 32) + 0x30);
                lbl_1_bss_80[arg0].timer = 0;
                lbl_1_bss_80[arg0].step++;
            }
            break;
        case 5:
            if (lbl_1_bss_80[0].mode == 3 && lbl_1_bss_80[1].mode == 3) {
                if (arg0 == 0) {
                    fn_1_95D8(1, 2);
                }
            } else if (arg0 != 0) {
                fn_1_95D8(-1, 1);
            } else {
                fn_1_95D8(1, -1);
            }
            lbl_1_bss_80[arg0].step++;
            break;
        case 6:
            if (lbl_1_bss_80[arg0].timer++ > 0x3C) {
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 lbl_1_data_3EC[4][5] = {
    { 0x46, 0x5A, 0x55, 0x46, 0x5A },
    { 0x32, 0x46, 0x5A, 0x50, 0x5F },
    { 0x23, 0x2D, 0x5F, 0x5A, 0x64 },
    { 0x1E, 0x23, 0x64, 0x64, 0x64 },
};

s32 fn_1_65EC(void)
{
    s32 ret;
    s16 i;
    s16 sel;

    ret = 0;
    for (i = 1; i >= 0; i--) {
        sel = 0;
        if (PL_S(s16, i, 8) == 0) {
            if ((PL_S(s32, i, 0x10) & 0x100) != 0) {
                sel += 0x80;
            }
            if ((PL_S(s32, i, 0x10) & 0x200) != 0) {
                sel += 0x81;
            }
            if ((PL_S(s32, i, 0x10) & 0x400) != 0) {
                sel += 0x82;
            }
            if ((PL_S(s32, i, 0x10) & 0x800) != 0) {
                sel += 0x83;
            }
            if ((PL_S(s32, i, 0x10) & 0x40) != 0) {
                sel += 0x84;
            }
            if ((PL_S(s32, i, 0x10) & 0x20) != 0) {
                sel += 0x85;
            }
        } else {
            sel = fn_1_9C84(i);
        }
        if (sel != 0) {
            ret = 1;
            if (lbl_1_bss_D0.unk28 != 0) {
                sel &= 0x7F;
                if (sel == lbl_1_bss_8D8[lbl_1_bss_C.idx].kind) {
                    if ((lbl_1_bss_D0.unk20 & 1) != 0) {
                        lbl_1_bss_D0.unk20 = 0;
                        sel = frandmod(2);
                        lbl_1_bss_D0.unk20 = sel | ((sel ^ 1) * 2);
                        lbl_1_bss_80[lbl_1_bss_D0.unk20 & 1].mode = 1;
                        lbl_1_bss_80[(lbl_1_bss_D0.unk20 & 2) >> 1].mode = 2;
                    } else {
                        lbl_1_bss_80[i].mode = 1;
                        lbl_1_bss_80[i ^ 1].mode = 2;
                        lbl_1_bss_D0.unk20 |= i;
                        lbl_1_bss_D0.unk20 |= (i ^ 1) * 2;
                    }
                } else if (sel != lbl_1_bss_8D8[lbl_1_bss_C.idx].kind) {
                    if (lbl_1_bss_80[i].mode == 0) {
                        lbl_1_bss_80[i].mode = 3;
                    }
                    if ((lbl_1_bss_D0.unk20 & 2) != 0) {
                        lbl_1_bss_D0.unk20 = 0;
                        sel = frandmod(2);
                        lbl_1_bss_D0.unk20 = sel | ((sel ^ 1) * 2);
                        lbl_1_bss_80[lbl_1_bss_D0.unk20 & 1].mode = 0;
                        lbl_1_bss_80[(lbl_1_bss_D0.unk20 & 2) >> 1].mode = 3;
                    } else {
                        lbl_1_bss_D0.unk20 |= i * 2;
                        lbl_1_bss_D0.unk20 |= i ^ 1;
                    }
                }
            } else if ((lbl_1_bss_D0.unk20 & 2) != 0) {
                lbl_1_bss_D0.unk20 = 0;
                sel = frandmod(2);
                lbl_1_bss_D0.unk20 = sel | ((sel ^ 1) * 2);
                lbl_1_bss_80[lbl_1_bss_D0.unk20 & 1].mode = 0;
                lbl_1_bss_80[(lbl_1_bss_D0.unk20 & 2) >> 1].mode = 3;
            } else {
                lbl_1_bss_80[i].mode = 3;
                lbl_1_bss_80[i ^ 1].mode = 0;
                lbl_1_bss_D0.unk20 |= i * 2;
                lbl_1_bss_D0.unk20 |= i ^ 1;
            }
        }
    }
    return ret;
}

s32 fn_1_6B64(void)
{
    M544Anim *anim;
    s32 ret;

    anim = &lbl_1_bss_914->anim[2];
    ret = 0;
    switch (lbl_1_bss_C.mode) {
        case 0:
            if (lbl_1_bss_C.timerC++ >= lbl_1_bss_8D8[lbl_1_bss_C.idx].delay) {
                if (lbl_1_bss_8D8[lbl_1_bss_C.idx].kind < 6) {
                    lbl_1_bss_D0.unk28 = 1;
                }
                anim->motNo = 1;
                anim->speed = 1.0f;
                anim->time = 0.0f;
                anim->attr = 0;
                anim->attrReset = 0x40000005;
                fn_1_4020(1);
                lbl_1_bss_C.timerC = 0;
                lbl_1_bss_C.timerE = 0;
                lbl_1_bss_C.mode++;
            }
            break;
        case 1:
            if (lbl_1_bss_D0.unk28 != 0) {
                if (lbl_1_bss_C.timerE++ >= 0x258) {
                    lbl_1_bss_80[0].mode = 0;
                    lbl_1_bss_80[1].mode = 0;
                    lbl_1_bss_D0.unk20 = 0;
                    lbl_1_bss_C.mode = 3;
                    ret = 1;
                }
                if (lbl_1_bss_C.timerE == 0x12C) {
                    fn_1_1A90(lbl_1_bss_D0.timer);
                }
            } else {
                if (lbl_1_bss_C.timerE++ >= lbl_1_bss_8D8[lbl_1_bss_C.idx].stay) {
                    anim->motNo = 1;
                    anim->speed = 1.0f;
                    anim->time = 11.0f;
                    anim->attr = 0x40000004;
                    anim->attrReset = 0;
                    lbl_1_bss_C.mode++;
                }
            }
            break;
        case 2:
            if (anim->time < 1.0f) {
                lbl_1_bss_C.idx++;
                fn_1_6E9C(lbl_1_bss_C.idx);
                anim->motNo = 0;
                anim->speed = 1.0f;
                anim->time = 0.0f;
                anim->attr = 0x40000001;
                anim->attrReset = 0x40000004;
                lbl_1_bss_C.mode = 0;
            }
            break;
        case 3:
            break;
    }
    return ret;
}

void fn_1_6E9C(s16 arg0)
{
    Hu3DModelAttrSet(MODEL(lbl_1_bss_8D8[arg0 - 1].kind), 1);
    Hu3DModelAttrReset(MODEL(lbl_1_bss_8D8[arg0].kind), 1);
}

s32 fn_1_6F38(s16 arg0, s16 arg1)
{
    s16 idx;
    s32 ret;

    ret = 0;
    idx = arg0 + 0xA;
    if (arg1 == 0) {
        switch (lbl_1_bss_80[arg0].unk6) {
            case 0:
                Hu3DModelObjPosGet(MODEL(arg0 + 0x20), lbl_1_bss_80[arg0].hook, &lbl_1_bss_914->models[idx].pos);
                lbl_1_bss_914->models[idx].rot.y = 90.0f - 180.0f * arg0;
                Hu3DModelHookObjReset(MODEL(arg0 + 0x20), lbl_1_bss_80[arg0].hook);
                lbl_1_bss_80[arg0].unk6++;
                break;
            case 1:
                lbl_1_bss_80[arg0].scale.x -= 0.05f;
                lbl_1_bss_80[arg0].scale.y -= 0.05f;
                lbl_1_bss_80[arg0].scale.z -= 0.05f;
                lbl_1_bss_914->models[idx].rot.x += 20.0f;
                Hu3DModelScaleSetV(MODEL(idx), &lbl_1_bss_80[arg0].scale);
                if (lbl_1_bss_80[arg0].scale.x <= 0.1f) {
                    Hu3DModelAttrSet(MODEL(idx), 1);
                    lbl_1_bss_80[arg0].unk6++;
                }
                break;
            case 2:
                ret = 1;
                break;
        }
    } else {
        Hu3DModelAttrSet(MODEL(idx), 1);
        ret = 1;
    }
    return ret;
}

s32 fn_1_7288(void)
{
    Vec pos;
    s32 ret;

    ret = 0;
    switch (lbl_1_bss_C.sub) {
        case 0:
            Hu3DModelObjPosGet(MODEL(0x22), lbl_1_bss_C.name, &pos);
            if (lbl_1_bss_914->anim[2].motNo == 0) {
                fn_1_2834(&pos, 1);
            } else {
                Hu3DModelHookObjReset(MODEL(0x22), lbl_1_bss_C.name);
                lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].pos = pos;
                lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.x = -90.0f;
                lbl_1_bss_914->models[lbl_1_bss_8D8[lbl_1_bss_C.idx].kind].rot.z = 0.0f;
                fn_1_2834(&pos, 0);
            }
            lbl_1_bss_C.sub++;
            break;
        case 1:
            Hu3DModelTPLvlSet(MODEL(lbl_1_bss_8D8[lbl_1_bss_C.idx].kind), lbl_1_bss_C.alpha);
            if ((lbl_1_bss_C.alpha -= 0.05f) <= 0.0f) {
                Hu3DModelAttrSet(MODEL(lbl_1_bss_8D8[lbl_1_bss_C.idx].kind), 1);
                lbl_1_bss_C.sub++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_753C(void)
{
    M544Anim *anim;
    s32 ret;
    s16 i;

    anim = &lbl_1_bss_914->anim[0];
    ret = 0;
    switch (lbl_1_bss_D0.sub) {
        case 0:
            anim->shiftState = 1;
            anim->shiftMot = 0;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 20.0f;
            anim->shiftAttr = 0x40000001;
            anim->attrReset = 0;
            anim++;
            anim->shiftState = 1;
            anim->shiftMot = 0;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 20.0f;
            anim->shiftAttr = 0x40000001;
            anim->attrReset = 0;
            anim++;
            anim->shiftState = 1;
            anim->shiftMot = 0;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 20.0f;
            anim->shiftAttr = 0x40000001;
            anim->attrReset = 0;
            lbl_1_bss_C.flag = 1;
            fn_1_7288();
            lbl_1_bss_D0.sub++;
            break;
        case 1:
            ret = fn_1_7288();
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_80[i].mode == 0 || lbl_1_bss_80[i].mode == 1) {
                    ret = (s16) (ret * fn_1_6F38(i, 0));
                }
            }
            if ((s16) ret != 0) {
                lbl_1_bss_D0.sub++;
            }
            break;
        case 2:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_7F30(void)
{
    f32 spd;
    s32 sum;
    s32 ret;

    ret = 0;
    sum = 0;
    switch (lbl_1_bss_D0.mode) {
        case 0:
            fn_1_3EF8();
            fn_1_B36C();
            lbl_1_bss_D0.mode++;
            break;
        case 1:
            if (lbl_1_bss_D0.unk6++ > 0xF0) {
                lbl_1_bss_D0.mode++;
            }
            break;
        case 2:
            spd = 60.0f;
            sum += fn_1_18E8(&lbl_1_bss_8->target.x, spd, -12.0f, -211.0f);
            sum += fn_1_18E8(&lbl_1_bss_8->target.y, spd, 208.0f, 218.0f);
            sum += fn_1_18E8(&lbl_1_bss_8->target.z, spd, -120.0f, 0.0f);
            sum += fn_1_18E8(&lbl_1_bss_8->rot.x, spd, -11.0f, -11.0f);
            sum += fn_1_18E8(&lbl_1_bss_8->rot.y, spd, 0.0f, -29.0f);
            sum += fn_1_18E8(&lbl_1_bss_8->zoom, spd, 141.0f, 310.0f);
            if ((s16) sum == 0) {
                lbl_1_bss_D0.mode++;
            }
            break;
        case 3:
            break;
    }
    return ret;
}

s16 fn_1_817C(void)
{
    M544Anim *anim;
    f32 spd;
    s16 ret;
    s32 sum;

    anim = &lbl_1_bss_914->anim[2];
    ret = 0;
    sum = 0;
    switch (lbl_1_bss_D0.mode) {
        case 0:
            if (lbl_1_bss_D0.unk6++ > 0x3C) {
                if (lbl_1_bss_D0.unk20 != 0) {
                    anim->shiftState = 1;
                    anim->shiftMot = (lbl_1_bss_D0.unk20 & 1) + 2;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 14.0f;
                    anim->shiftAttr = 0;
                    anim->attrReset = 0x40000001;
                    fn_1_4020(5);
                }
                lbl_1_bss_D0.unk6 = 0;
                lbl_1_bss_D0.mode++;
            }
            break;
        case 1:
            if (lbl_1_bss_D0.unk20 != 0) {
                if (anim->shiftState == 3) {
                    lbl_1_bss_D0.mode++;
                }
            } else {
                lbl_1_bss_D0.mode++;
            }
            break;
        case 2:
            if (lbl_1_bss_D0.unk20 != 0) {
                if (lbl_1_bss_D0.unk6++ >= 0x1E) {
                    lbl_1_bss_D0.mode++;
                }
            } else {
                lbl_1_bss_D0.mode++;
            }
            break;
        case 3:
            spd = 30.0f;
            if (lbl_1_bss_D0.unk20 == 0) {
                sum += fn_1_18E8(&lbl_1_bss_8->target.x, spd, -211.0f, 0.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->rot.y, spd, -29.0f, 0.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->zoom, spd, 310.0f, 560.0f);
            if ((s16) sum == 0) {
                    lbl_1_bss_D0.mode++;
                }
            } else if ((lbl_1_bss_D0.unk20 & 1) == 0) {
                sum += fn_1_18E8(&lbl_1_bss_8->target.x, spd, -211.0f, -217.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->target.z, spd, 0.0f, -120.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->rot.y, spd, -29.0f, 32.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->zoom, spd, 310.0f, 304.0f);
            if ((s16) sum == 0) {
                    lbl_1_bss_D0.mode++;
                }
            } else {
                sum += fn_1_18E8(&lbl_1_bss_8->target.x, spd, -211.0f, 229.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->target.z, spd, 0.0f, -115.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->rot.y, spd, -29.0f, -28.0f);
                sum += fn_1_18E8(&lbl_1_bss_8->zoom, spd, 310.0f, 314.0f);
            if ((s16) sum == 0) {
                    lbl_1_bss_D0.mode++;
                }
            }
            break;
        case 4:
            ret = 1;
            lbl_1_bss_D0.unk38++;
            break;
    }
    return ret;
}

void fn_1_86BC(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        memset(&lbl_1_bss_828[i], 0, 0x2C);
    }
}

void fn_1_8710(s32 arg0, s32 arg1)
{
    char *hook;

    if (arg1 < 4) {
        memset(&lbl_1_bss_828[arg1], 0, 0x2C);
        lbl_1_bss_828[arg1].unk20 = 1;
        lbl_1_bss_828[arg1].unk24 = arg0;
        lbl_1_bss_828[arg1].unk28 = 1.0f;
        hook = CharModelItemHookGet(lbl_1_bss_914->pl[arg0].charNo, 1, 0);
        Hu3DModelObjPosGet(MODEL(arg0 + 0x20), hook, &lbl_1_bss_828[arg1].posA);
        hook = CharModelItemHookGet(lbl_1_bss_914->pl[arg0 ^ 1].charNo, 1, 4);
        Hu3DModelObjPosGet(MODEL((arg0 ^ 1) + 0x20), hook, &lbl_1_bss_828[arg1].posB);
        if (lbl_1_bss_914->pl[arg0 ^ 1].charNo == 6) {
            lbl_1_bss_828[arg1].posB.y = 180.0f;
            if ((arg0 ^ 1) != 0) {
                lbl_1_bss_828[arg1].posB.x -= 30.0f;
            } else {
                lbl_1_bss_828[arg1].posB.x += 30.0f;
            }
        }
        lbl_1_bss_828[arg1].posB.y += 20.0f;
        if ((arg0 ^ 1) != 0) {
            lbl_1_bss_828[arg1].posB.x -= 50.0f;
            return;
        }
        lbl_1_bss_828[arg1].posB.x += 45.0f;
    }
}

void fn_1_89AC(OMOBJ *obj)
{
    M544Anim *anim;
    s32 i;
    s16 a1;
    s16 a2;
    s16 m1;
    s16 m2;
    s32 f1;
    s32 f2;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_828[i].unk20 != 0) {
            switch (lbl_1_bss_828[i].unk1C) {
                case 0:
                    fn_1_8E98(i, 0);
                    lbl_1_bss_828[i].unk1C++;
                    break;
                case 1:
                    anim = &lbl_1_bss_914->anim[lbl_1_bss_828[i].unk24 ^ 1];
                    lbl_1_bss_828[i].unk18++;
                    fn_1_91B4(i, lbl_1_bss_828[i].unk18);
                    if (lbl_1_bss_828[i].unk18 >= 0xA) {
                        fn_1_8E98(i, 1);
                        lbl_1_bss_828[i].unk1C++;
                        lbl_1_bss_828[i].unk18 = 0;
                        anim->shiftState = 1;
                        anim->shiftMot = 1;
                        anim->shiftSpeed = 0.0f;
                        anim->shiftLen = 10.0f;
                        anim->shiftAttr = 0;
                        anim->attrReset = 0;
                        lbl_1_bss_828[i].unk18 = 0;
                        a1 = lbl_1_bss_828[i].unk24 ^ 1;
                        f1 = 0;
                        m1 = a1 + 0xA;
                        Hu3DModelAttrSet(MODEL(m1), 1);
                        f1 = 1;
                        omVibrate(lbl_1_bss_914->pl[lbl_1_bss_828[i].unk24 ^ 1].plIdx, 0xC, 0xC, 0);
                    }
                    break;
                case 2:
                    anim = &lbl_1_bss_914->anim[lbl_1_bss_828[i].unk24 ^ 1];
                    if (lbl_1_bss_828[i].unk18++ == 0x2D) {
                        anim->shiftState = 1;
                        anim->shiftMot = 0;
                        anim->shiftSpeed = 0.0f;
                        anim->shiftLen = 10.0f;
                        anim->shiftAttr = 0x40000001;
                        anim->attrReset = 0;
                        lbl_1_bss_828[i].unk20 = 0;
                    }
                    fn_1_9364(i, 0);
                    break;
                case 3:
                    anim = &lbl_1_bss_914->anim[lbl_1_bss_828[i].unk24];
                    fn_1_8E98(i, 2);
                    anim->shiftState = 1;
                    anim->shiftMot = 1;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 10.0f;
                    anim->shiftAttr = 0;
                    anim->attrReset = 0;
                    a2 = lbl_1_bss_828[i].unk24;
                    f2 = 0;
                    m2 = a2 + 0xA;
                    Hu3DModelAttrSet(MODEL(m2), 1);
                    f2 = 1;
                    lbl_1_bss_828[i].unk18 = 0;
                    lbl_1_bss_828[i].unk1C++;
                    break;
                case 4:
                    anim = &lbl_1_bss_914->anim[lbl_1_bss_828[i].unk24];
                    if (lbl_1_bss_828[i].unk18++ == 0x2D) {
                        anim->shiftState = 1;
                        anim->shiftMot = 0;
                        anim->shiftSpeed = 0.0f;
                        anim->shiftLen = 10.0f;
                        anim->shiftAttr = 0x40000001;
                        anim->attrReset = 0;
                        lbl_1_bss_828[i].unk20 = 0;
                    }
                    fn_1_9364(i, 1);
                    break;
            }
        }
    }
}

void fn_1_8E98(s32 arg0, s32 arg1)
{
    M544Model *m;

    switch (arg1) {
        case 0:
            m = &lbl_1_bss_914->models[arg0 + 0xC];
            Hu3DMotionSpeedSet(m->modelId, 10.0f);
            Hu3DMotionTimeSet(m->modelId, 0.0f);
            Hu3DModelAttrReset(m->modelId, 1);
            m->pos.x = lbl_1_bss_828[arg0].posA.x;
            m->pos.y = lbl_1_bss_828[arg0].posA.y;
            m->pos.z = lbl_1_bss_828[arg0].posA.z;
            return;
        case 1:
            m = &lbl_1_bss_914->models[arg0 + 0xC];
            Hu3DModelAttrSet(m->modelId, 1);
            m = &lbl_1_bss_914->models[arg0 + 0x10];
            Hu3DModelAttrReset(m->modelId, 1);
            Hu3DMotionSpeedSet(m->modelId, 6.0f);
            Hu3DMotionTimeSet(m->modelId, 0.0f);
            m->pos.x = lbl_1_bss_828[arg0].posB.x;
            m->pos.y = lbl_1_bss_828[arg0].posB.y;
            m->pos.z = lbl_1_bss_828[arg0].posB.z;
            Hu3DModelPosSetV(m->modelId, &m->pos);
            if (lbl_1_bss_828[arg0].unk24 != 0) {
                m->rot.y = -45.0f;
            } else {
                m->rot.y = 90.0f;
            }
            Hu3DModelRotSetV(m->modelId, &m->rot);
            return;
        case 2:
            m = &lbl_1_bss_914->models[arg0 + 0x10];
            Hu3DModelAttrReset(m->modelId, 1);
            Hu3DMotionSpeedSet(m->modelId, 8.0f);
            Hu3DMotionTimeSet(m->modelId, 0.0f);
            m->pos.x = lbl_1_bss_828[arg0].posA.x;
            m->pos.y = lbl_1_bss_828[arg0].posA.y;
            m->pos.z = lbl_1_bss_828[arg0].posA.z;
            m->pos.y += 20.0f;
            Hu3DModelPosSetV(m->modelId, &m->pos);
            if (lbl_1_bss_828[arg0].unk24 != 0) {
                m->rot.y = 90.0f;
            } else {
                m->rot.y = -45.0f;
            }
            Hu3DModelRotSetV(m->modelId, &m->rot);
            break;
    }
}

void fn_1_91B4(s32 arg0, s32 arg1)
{
    M544Model *m;

    m = &lbl_1_bss_914->models[arg0 + 0xC];
    m->pos.x = lbl_1_bss_828[arg0].posA.x + (arg1 * (lbl_1_bss_828[arg0].posB.x - lbl_1_bss_828[arg0].posA.x)) / 10.0f;
    m->pos.y = lbl_1_bss_828[arg0].posA.y + (arg1 * (lbl_1_bss_828[arg0].posB.y - lbl_1_bss_828[arg0].posA.y)) / 10.0f;
    m->pos.z = lbl_1_bss_828[arg0].posA.z + (arg1 * (lbl_1_bss_828[arg0].posB.z - lbl_1_bss_828[arg0].posA.z)) / 10.0f;
}

s32 fn_1_9364(s32 arg0, s32 arg1)
{
    s32 ret = 1;
    HSFMATERIAL *mat;
    HU3DMODEL *model;
    HSFDATA *hsf;
    f32 alpha;
    s32 i;

    if (arg1 != 0) {
        model = &Hu3DData[MODEL(lbl_1_bss_828[arg0].unk24 + 0x20)];
    } else {
        model = &Hu3DData[MODEL((lbl_1_bss_828[arg0].unk24 ^ 1) + 0x20)];
    }
    hsf = model->hsf;
    mat = hsf->material;
    lbl_1_bss_828[arg0].unk28 *= 0.99;
    if (lbl_1_bss_828[arg0].unk28 < 0.05) {
        lbl_1_bss_828[arg0].unk28 = 0.0f;
    }
    alpha = lbl_1_bss_828[arg0].unk28;
    if (alpha > 0.865f) {
        for (i = 0; i < model->hsf->materialNum; i++, mat++) {
            mat->color[0] = mat->color[0] * alpha;
            mat->color[1] = mat->color[1] * alpha;
            mat->color[2] = mat->color[2] * alpha;
        }
    }
    if (lbl_1_bss_828[arg0].unk28 == 0.0f) {
        return 1;
    }
    return 0;
}

void fn_1_95D8(s32 arg0, s32 arg1)
{
    s32 idx[2];
    s32 unused;
    s32 i;
    char *hook;

    idx[0] = arg0;
    idx[1] = arg1;
    i = 0;
    unused = -1;
    for (; i < 2; i++) {
        if (idx[i] >= 0) {
            memset(&lbl_1_bss_828[idx[i]], 0, 0x2C);
            lbl_1_bss_828[idx[i]].unk20 = 1;
            lbl_1_bss_828[idx[i]].unk1C = 3;
            lbl_1_bss_828[idx[i]].unk24 = i;
            lbl_1_bss_828[idx[i]].unk28 = 1.0f;
            hook = CharModelItemHookGet(lbl_1_bss_914->pl[i].charNo, 1, 0);
            Hu3DModelObjPosGet(MODEL(i + 0x20), hook, &lbl_1_bss_828[idx[i]].posA);
            omVibrate(lbl_1_bss_914->pl[i].plIdx, 0xC, 0xC, 0);
        }
    }
}

void fn_1_9798(s16 arg0)
{
    s16 lvl;
    s16 i;
    s16 cnt;
    s16 rnd;
    s16 r;

    lvl = lbl_1_bss_914->pl[arg0].dif - 1;
    i = 0;
    cnt = 0;
    for (; i < 0xA; i++) {
        if (lbl_1_bss_8D8[i].kind < 6) {
            break;
        }
        cnt++;
    }
    rnd = frandmod(0x64);
    if (rnd > lbl_1_data_3EC[lvl][3] - cnt * 5 && lbl_1_bss_80[arg0].unk24 == 0 && cnt != 0) {
        lbl_1_bss_80[arg0].unk24 = 2;
    }
    rnd = frandmod(0x64);
    if (rnd > lbl_1_data_3EC[lvl][2] && lbl_1_bss_80[arg0].unk24 == 0) {
        lbl_1_bss_80[arg0].unk24 = 1;
    }
    rnd = frandmod(0x64);
    if (rnd > lbl_1_data_3EC[lvl][4] && lbl_1_bss_80[arg0].unk24 == 0) {
        lbl_1_bss_80[arg0].unk24 = 3;
    }
    switch (lbl_1_bss_80[arg0].unk24) {
        case 0:
        case 1:
            lbl_1_bss_80[arg0].unk22 = lbl_1_data_3EC[lvl][0] + frandmod(lbl_1_data_3EC[lvl][1] - lbl_1_data_3EC[lvl][0]);
            return;
        case 2:
            if (cnt != 0) {
                lbl_1_bss_80[arg0].unk26 = frandmod(cnt);
            } else {
                lbl_1_bss_80[arg0].unk26 = 0;
            }
            r = lbl_1_bss_8D8[lbl_1_bss_80[arg0].unk26].stay - 0x1D;
            if (r > 0) {
                lbl_1_bss_80[arg0].unk22 = frandmod(r) + 0x1E;
            } else {
                lbl_1_bss_80[arg0].unk22 = 0x1E;
            }
            if (lbl_1_data_3EC[lvl][1] < lbl_1_bss_80[arg0].unk22) {
                lbl_1_bss_80[arg0].unk22 = lbl_1_data_3EC[lvl][0] + frandmod(lbl_1_data_3EC[lvl][1] - lbl_1_data_3EC[lvl][0]);
                return;
            }
            break;
        case 3:
            if (cnt != 0) {
                lbl_1_bss_80[arg0].unk26 = frandmod(cnt);
            } else {
                lbl_1_bss_80[arg0].unk26 = 0;
            }
            r = lbl_1_bss_8D8[lbl_1_bss_80[arg0].unk26].delay - 0x1D;
            if (r > 0) {
                lbl_1_bss_80[arg0].unk22 = frandmod(r) + 0x1E;
                return;
            }
            lbl_1_bss_80[arg0].unk22 = 0x1E;
            break;
        default:
            break;
    }
}

s16 fn_1_9C84(s16 arg0)
{
    s16 ret;
    s16 j;
    s16 lvl;

    ret = 0;
    lvl = lbl_1_bss_914->pl[arg0].dif - 1;
    switch (lbl_1_bss_80[arg0].unk24) {
        case 0:
            if (lbl_1_bss_D0.unk28 != 0) {
                if (lbl_1_bss_80[arg0].unk22-- <= 0) {
                    ret = lbl_1_bss_8D8[lbl_1_bss_C.idx].kind | 0x80;
                }
            }
            break;
        case 1:
            if (lbl_1_bss_D0.unk28 != 0) {
                if (lbl_1_bss_80[arg0].unk22-- <= 0) {
                    for (j = 0; j <= 5; j++) {
                        if (j != lbl_1_bss_8D8[lbl_1_bss_C.idx].kind) {
                            break;
                        }
                    }
                    ret = j | 0x80;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_C.idx == lbl_1_bss_80[arg0].unk26 && lbl_1_bss_C.mode == 1) {
                if (lbl_1_bss_80[arg0].unk22-- <= 0) {
                    ret = 0x80;
                }
            }
            break;
        case 3:
            if (lbl_1_bss_C.idx == lbl_1_bss_80[arg0].unk26 && lbl_1_bss_C.mode == 0) {
                if (lbl_1_bss_80[arg0].unk22-- <= 0) {
                    ret = 0x80;
                }
            }
            break;
    }
    return ret;
}

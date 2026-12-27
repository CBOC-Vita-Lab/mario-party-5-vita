#include "REL/m554dll.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "game/charman.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
#include "game/memory.h"
#include <string.h>

// Raw byte access into the shared work block (lbl_1_bss_B1C, pointed to by lbl_1_bss_1360).

#define PI_DEG(x) (3.141592653589793 * (f64) (x) / 180.0)

// Stage-local views of the 0x3C byte effect records that live in the work block at +0x364
// (lbl_1_bss_B1C.fx, 10 records: 0-3 drift effects, 4-7 sparkles, 8-9 background scrollers).
typedef struct M554FxA {
    s32 state;          /* 0x00 */
    s32 cnt[4];         /* 0x04 */
    u8 pad14[0x2C - 0x14];
    f32 ang;            /* 0x2C */
    f32 radius;         /* 0x30 */
    f32 angSpeed;       /* 0x34 */
    f32 y;              /* 0x38 */
} M554FxA;              /* size 0x3C */

typedef struct M554FxC {
    s32 state;          /* 0x00 */
    s32 cnt;            /* 0x04 */
    u8 pad08[0x10 - 8];
    s32 flag;           /* 0x10 */
    u8 pad14[0x2C - 0x14];
    f32 ang;            /* 0x2C */
    f32 radius;         /* 0x30 */
    f32 angSpeed;       /* 0x34 */
    f32 radiusStep;     /* 0x38 */
} M554FxC;              /* size 0x3C */

typedef struct M554FxB {
    s32 state;          /* 0x00 */
    s32 cnt;            /* 0x04 */
    u8 pad08[0x3C - 8];
} M554FxB;              /* size 0x3C */

// Local prototypes.
void fn_1_6C20(M554Entry *dst, M554Entry *src);
void fn_1_6C44(s16 *dst, s16 *src);
void fn_1_6C68(void);
void fn_1_6E80(OMOBJ *obj);
void fn_1_733C(void);
void fn_1_7490(OMOBJ *obj);
void fn_1_7880(OMOBJ *obj);
void fn_1_78A8(void);
void fn_1_78F4(void);
void fn_1_7D74(void);
void fn_1_7F68(void);
void fn_1_7F80(void);
void fn_1_7F84(void);
void fn_1_7FCC(void);

// .data of this unit.
typedef struct M554StageCam {
    f32 x;
    f32 y;
    f32 z;
} M554StageCam;
static M554StageCam lbl_1_data_258[6] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static s32 lbl_1_data_2A0[2] = { 0x700015, 0 };
static void (*lbl_1_data_2A8[4])(void) = { NULL, fn_1_78F4, fn_1_7D74, fn_1_7FCC };

// .bss of this unit: pointer to the shared work block.
static M554Work *lbl_1_bss_1360;

void fn_1_62F0(M554Work *work, M554Obj *objs, s32 *dataNums) {
    s16 var_r31;
    s16 var_r30;
    s16 var_r29;

    lbl_1_bss_1360 = work;
    memset(lbl_1_bss_1360, 0, 0x814);
    lbl_1_bss_1360->objs = objs;
    lbl_1_bss_1360->dataNums = dataNums;
    var_r30 = 0;
    do {
        for (var_r31 = 0; var_r31 < 4; var_r31++) {
            if (var_r30 == (var_r29 = GwPlayerConf[var_r31].grp)) {
                lbl_1_bss_1360->rec[var_r30].player = var_r31;
                var_r30++;
                if (var_r30 >= 2) {
                    break;
                }
            }
        }
    } while (var_r30 < 2);
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        lbl_1_bss_1360->rec[var_r31].chr = GwPlayerConf[lbl_1_bss_1360->rec[var_r31].player].charNo;
        lbl_1_bss_1360->rec[var_r31].padNo = GwPlayerConf[lbl_1_bss_1360->rec[var_r31].player].padNo;
        var_r29 = GwPlayerConf[lbl_1_bss_1360->rec[var_r31].player].type;
        if (var_r29 != 0) {
            lbl_1_bss_1360->rec[var_r31].dif = GwPlayerConf[lbl_1_bss_1360->rec[var_r31].player].dif + 1;
        }
    }
}

void fn_1_653C(s16 arg0) {
    M554Obj *var_r31;
    HU3DMODELID var_r30;
    s32 var_r29;
    s16 var_r28;
    s16 var_r27;
    s32 var_r26;

    lbl_1_bss_1360->unkFC = arg0;
    for (var_r28 = 0; var_r28 < 2; var_r28++) {
        var_r27 = (s16) var_r28;
        var_r30 = lbl_1_bss_1360->objs[var_r27].mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1360->dataNums[var_r28], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(var_r30, 1U);
        Hu3DModelCameraSet(var_r30, 1U);
        Hu3DModelPosSetV(var_r30, (Vec *) &lbl_1_data_258[var_r28]);
        lbl_1_bss_1360->objs[var_r27].pos.x = lbl_1_data_258[var_r28].x;
        lbl_1_bss_1360->objs[var_r27].pos.y = lbl_1_data_258[var_r28].y;
        lbl_1_bss_1360->objs[var_r27].pos.z = lbl_1_data_258[var_r28].z;
        if (var_r28 != 0) {
            Hu3DModelRotSet(var_r30, 0.0f, -180.0f, 0.0f);
            lbl_1_bss_1360->objs[var_r27].rot.x = 0.0f;
            lbl_1_bss_1360->objs[var_r27].rot.y = -180.0f;
            lbl_1_bss_1360->objs[var_r27].rot.z = 0.0f;
            Hu3DMotionTimeSet(var_r30, 0.0f);
            Hu3DMotionSpeedSet(var_r30, 1.0f);
            Hu3DModelAttrSet(var_r30, 0x40000001U);
        } else {
            Hu3DModelRotSet(var_r30, 0.0f, 0.0f, 0.0f);
            lbl_1_bss_1360->objs[var_r27].rot.x = 0.0f;
            lbl_1_bss_1360->objs[var_r27].rot.y = 0.0f;
            lbl_1_bss_1360->objs[var_r27].rot.z = 0.0f;
        }
        Hu3DModelLayerSet(var_r30, 0);
        Hu3DModelAttrReset(var_r30, 1U);
    }
    for (var_r29 = 0; var_r29 < 2; var_r29++) {
        var_r31 = &lbl_1_bss_1360->objs[var_r29 + 0x54];
        var_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(*(s32 *) ((u8 *) lbl_1_bss_1360->dataNums + var_r29 * 4 + 0x3C), 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(var_r31->mdl, 1U);
        Hu3DMotionSpeedSet(var_r31->mdl, 0.5f);
        Hu3DModelCameraSet(var_r31->mdl, 1U);
        Hu3DMotionTimeSet(var_r31->mdl, 0.0f);
        if (var_r29 != 0) {
            Hu3DModelLayerSet(var_r31->mdl, 1);
        } else {
            Hu3DModelLayerSet(var_r31->mdl, 7);
        }
        var_r31 = &lbl_1_bss_1360->objs[(var_r29 * 2) + 0x56];
        var_r26 = 0;
        while (var_r26 < 2) {
            if (var_r26 == 0) {
                var_r30 = var_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(*(s32 *) ((u8 *) lbl_1_bss_1360->dataNums + var_r29 * 4 + 0x44), 0x10000000, HEAP_MODEL));
            } else {
                var_r31->mdl = Hu3DModelLink(var_r30);
            }
            Hu3DModelAttrSet(var_r31->mdl, 1U);
            Hu3DMotionSpeedSet(var_r31->mdl, 0.5f);
            Hu3DModelCameraSet(var_r31->mdl, 1U);
            Hu3DMotionTimeSet(var_r31->mdl, 0.0f);
            Hu3DModelAttrSet(var_r31->mdl, 0x40000001U);
            Hu3DModelLayerSet(var_r31->mdl, 1);
            var_r26++;
            var_r31++;
        }
    }
    for (var_r29 = 0; var_r29 < 4; var_r29++) {
        var_r31 = &lbl_1_bss_1360->objs[var_r29 + 0x50];
        if (var_r29 == 0) {
            var_r30 = var_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1360->dataNums[0xE], 0x10000000, HEAP_MODEL));
        } else {
            var_r31->mdl = Hu3DModelLink(var_r30);
        }
        Hu3DModelAttrSet(var_r31->mdl, 1U);
        Hu3DModelCameraSet(var_r31->mdl, 1U);
        Hu3DModelLayerSet(var_r31->mdl, 2);
        Hu3DMotionTimeSet(var_r31->mdl, 50.0f);
        Hu3DMotionSpeedSet(var_r31->mdl, 0.5f);
    }
    var_r31 = lbl_1_bss_1360->objs + 0x5A;
    var_r26 = 0;
    while (var_r26 < 2) {
        if (var_r26 == 0) {
            var_r30 = var_r31->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_1360->dataNums[0x13], 0x10000000, HEAP_MODEL));
            // ORIGINAL BUG: indexes the table with the stale loop counter var_r29 (== 4) instead of var_r26
            ((s16 *) lbl_1_data_2A8)[var_r29] = Hu3DJointMotion(var_r31->mdl, HuDataSelHeapReadNum(lbl_1_data_2A0[0], 0x10000000, HEAP_MODEL));
        } else {
            var_r31->mdl = Hu3DModelLink(var_r30);
        }
        Hu3DModelScaleSet(var_r31->mdl, 1.0f, 1.0f, 1.0f);
        Hu3DMotionSet(var_r31->mdl, ((s16 *) lbl_1_data_2A8)[var_r29]);
        Hu3DMotionSpeedSet(var_r31->mdl, 1.0f);
        Hu3DModelAttrSet(var_r31->mdl, 0x40000001U);
        Hu3DModelCameraSet(var_r31->mdl, 1U);
        Hu3DModelLayerSet(var_r31->mdl, 1);
        Hu3DModelAttrSet(var_r31->mdl, 1U);
        var_r26++;
        var_r31++;
    }
}

void fn_1_6C20(M554Entry *dst, M554Entry *src) {
    lbl_1_bss_1360->unk40[0] = dst;
    lbl_1_bss_1360->unk40[1] = src;
}

void fn_1_6C44(s16 *dst, s16 *src) {
    lbl_1_bss_1360->unk48[0] = dst;
    lbl_1_bss_1360->unk48[1] = src;
}

void fn_1_6C68(void) {
    s32 var_r31;

    var_r31 = 0;
    while (var_r31 < 2) {
        (*(M554Obj *) ((u8 *) lbl_1_bss_1360->objs + var_r31 * 0x1C + 0x888)).mdl = CharModelCreate(lbl_1_bss_1360->rec[var_r31].chr, 1);
        lbl_1_bss_1360->objs[var_r31 + 0x4E].pos.x = 0.0f;
        lbl_1_bss_1360->objs[var_r31 + 0x4E].pos.y = 0.0f;
        lbl_1_bss_1360->objs[var_r31 + 0x4E].pos.z = 100.0f - (f32) (var_r31 * 0xC8);
        lbl_1_bss_1360->objs[var_r31 + 0x4E].rot.x = 0.0f;
        lbl_1_bss_1360->objs[var_r31 + 0x4E].rot.y = -90.0f;
        lbl_1_bss_1360->objs[var_r31 + 0x4E].rot.z = 0.0f;
        Hu3DModelAttrSet((*(M554Obj *) ((u8 *) lbl_1_bss_1360->objs + var_r31 * 0x1C + 0x888)).mdl, 0x40000001U);
        Hu3DModelCameraSet((*(M554Obj *) ((u8 *) lbl_1_bss_1360->objs + var_r31 * 0x1C + 0x888)).mdl, 1U);
        Hu3DModelLayerSet((*(M554Obj *) ((u8 *) lbl_1_bss_1360->objs + var_r31 * 0x1C + 0x888)).mdl, 0);
        var_r31 += 1;
    }
}

void fn_1_6E80(OMOBJ *obj) {
    s32 var_r31;
    s32 var_r30;
    s32 var_r29;
    s32 var_r28;
    s32 var_r27;

    var_r31 = 0;
    while (var_r31 < 2) {
        if (lbl_1_bss_1360->rec[var_r31].dif != 0) {
            memset(&lbl_1_bss_1360->rec[var_r31].btn, 0, 0x14);
        } else {
            lbl_1_bss_1360->rec[var_r31].btn = HuPadBtn[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].btnDown = HuPadBtnDown[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].btnRep = HuPadBtnRep[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].stkX = (s8) HuPadStkX[lbl_1_bss_1360->rec[var_r31].padNo];
            if (lbl_1_bss_1360->rec[var_r31].stkX >= 0) {
                var_r30 = lbl_1_bss_1360->rec[var_r31].stkX;
            } else {
                var_r30 = -lbl_1_bss_1360->rec[var_r31].stkX;
            }
            if (var_r30 < 0xA) {
                var_r29 = 0;
            } else {
                var_r29 = lbl_1_bss_1360->rec[var_r31].stkX;
            }
            lbl_1_bss_1360->rec[var_r31].stkX = var_r29;
            lbl_1_bss_1360->rec[var_r31].stkY = (s8) HuPadStkY[lbl_1_bss_1360->rec[var_r31].padNo];
            if (lbl_1_bss_1360->rec[var_r31].stkY >= 0) {
                var_r28 = lbl_1_bss_1360->rec[var_r31].stkY;
            } else {
                var_r28 = -lbl_1_bss_1360->rec[var_r31].stkY;
            }
            if (var_r28 < 0xA) {
                var_r27 = 0;
            } else {
                var_r27 = lbl_1_bss_1360->rec[var_r31].stkY;
            }
            lbl_1_bss_1360->rec[var_r31].stkY = var_r27;
            lbl_1_bss_1360->rec[var_r31].subStkX = (s8) HuPadSubStkX[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].subStkY = (s8) HuPadSubStkY[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].trigL = HuPadTrigL[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].trigR = HuPadTrigR[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].dStk = HuPadDStk[lbl_1_bss_1360->rec[var_r31].padNo];
            lbl_1_bss_1360->rec[var_r31].dStkRep = HuPadDStkRep[lbl_1_bss_1360->rec[var_r31].padNo];
        }
        var_r31 += 1;
    }
}

void fn_1_733C(void) {
    s16 var_r31;
    s16 var_r30;

    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        for (var_r30 = 0; var_r30 < 5; var_r30++) {
            lbl_1_bss_1360->unk48[var_r31][var_r30] = CharMotionCreate(lbl_1_bss_1360->rec[var_r31].chr, ((s32 *) lbl_1_bss_1360->unk40[var_r31])[var_r30]);
        }
    }
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        lbl_1_bss_1360->plr[var_r31].motCur = -1;
        lbl_1_bss_1360->plr[var_r31].speed = 1.0f;
        lbl_1_bss_1360->plr[var_r31].speedCur = 1.0f;
    }
}

void fn_1_7490(OMOBJ *obj) {
    s16 var_r29;
    s16 var_r30;
    M554Plr *var_r31;

    for (var_r29 = 0; var_r29 < 2; var_r29++) {
        var_r31 = &lbl_1_bss_1360->plr[var_r29];
        var_r30 = var_r29 + 0x4E;
        if (var_r31->mot != var_r31->motCur) {
            Hu3DMotionSet(lbl_1_bss_1360->objs[var_r30].mdl, lbl_1_bss_1360->unk48[var_r29][var_r31->mot]);
            var_r31->motCur = var_r31->mot;
            var_r31->maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1360->objs[var_r30].mdl);
        }
        if (var_r31->speed != var_r31->speedCur) {
            Hu3DMotionSpeedSet(lbl_1_bss_1360->objs[var_r30].mdl, var_r31->speed);
            var_r31->speedCur = var_r31->speed;
        }
        if (var_r31->attrSet != var_r31->attrCur) {
            Hu3DModelAttrSet(lbl_1_bss_1360->objs[var_r30].mdl, var_r31->attrSet);
            var_r31->attrCur = var_r31->attrSet;
        }
        if (var_r31->attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_1360->objs[var_r30].mdl, var_r31->attrReset);
            var_r31->attrReset = ~var_r31->attrReset;
            var_r31->attrCur = var_r31->attrSet = var_r31->attrSet & var_r31->attrReset;
            var_r31->attrReset = 0;
        }
        if (var_r31->time != var_r31->timeCur) {
            Hu3DMotionTimeSet(lbl_1_bss_1360->objs[var_r30].mdl, var_r31->time);
        }
        switch (var_r31->shiftMode) {
        case 0:
            break;
        case 1:
            Hu3DMotionShiftSet(lbl_1_bss_1360->objs[var_r30].mdl, lbl_1_bss_1360->unk48[var_r29][var_r31->shiftMot], var_r31->shiftStart, var_r31->shiftLen, var_r31->shiftFlags);
            var_r31->shiftMax = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_1360->objs[var_r30].mdl);
            var_r31->shiftMode = 2;
            break;
        case 2:
            var_r31->shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_1360->objs[var_r30].mdl);
            if ((var_r31->shiftFlags & 0x40000001) == 0) {
                if (var_r31->shiftTime >= (var_r31->shiftLen - 1.0f)) {
                    var_r31->shiftMode = 3;
                }
            }
            break;
        case 3:
            var_r31->maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1360->objs[var_r30].mdl);
            var_r31->timeCur = var_r31->time;
            var_r31->shiftMode = 0;
            var_r31->mot = var_r31->motCur = var_r31->shiftMot;
            break;
        }
        var_r31->time = Hu3DMotionTimeGet(lbl_1_bss_1360->objs[var_r30].mdl);
        var_r31->timeCur = var_r31->time;
        var_r31->endFlag = Hu3DMotionEndCheck(lbl_1_bss_1360->objs[var_r30].mdl);
        if ((var_r31->endFlag != 0) && (var_r31->chainF != 0)) {
            var_r31->endFlag = 0;
            var_r31->chainF = 0;
            var_r31->mot = var_r31->chainMot;
            var_r31->time = var_r31->chainTime;
            var_r31->attrSet = var_r31->chainAttrSet;
            var_r31->attrReset = var_r31->chainAttrReset;
        }
    }
}

void fn_1_7880(OMOBJ *obj) {
    fn_1_78F4();
    fn_1_7D74();
    fn_1_7FCC();
}

void fn_1_78A8(void) {
    s32 var_r30;
    M554FxA *var_r31;

    var_r31 = (M554FxA *) ((u8 *) lbl_1_bss_1360 + 0x364);
    for (var_r30 = 0; var_r30 < 4; var_r30++, var_r31++) {
        var_r31->cnt[3] = 1;
    }
}

void fn_1_78F4(void) {
    f32 sp18[5] = { 800.0f, 400.0f, 500.0f, 350.0f, 250.0f };
    f32 sp8[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    s32 var_r29;
    s32 var_r28;
    M554Obj *temp_r30;
    M554FxA *temp_r31;

    for (var_r29 = 0; var_r29 < 4; var_r29++) {
        temp_r31 = (M554FxA *) &lbl_1_bss_1360->fx[var_r29];
        temp_r30 = lbl_1_bss_1360->objs + (var_r29 + 0x50);
        if (temp_r31->state == 0) {
            temp_r31->state = 1;
            temp_r31->cnt[0] = 0;
            temp_r31->cnt[1] = 0;
            temp_r31->cnt[2] = 0;
            temp_r31->ang = (f32) (((var_r29 * 0x23) + 0x82) - (rand8() % 20));
            temp_r31->radius = (f32) (0x9C4 + var_r29 * 0x190 + var_r29 * 5);
            temp_r31->angSpeed = (f32) (0.125 + (0.0165 * (f64) var_r29));
            temp_r31->y = sp18[var_r29];
            Hu3DModelScaleSet(temp_r30->mdl, sp8[var_r29], sp8[var_r29], 1.0f);
            temp_r30->pos.x = (f32) ((f64) temp_r31->radius * sin(PI_DEG(temp_r31->ang)));
            temp_r30->pos.z = (f32) ((f64) temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
            temp_r30->pos.y = 100.0f + temp_r31->y;
            Hu3DModelAttrReset(temp_r30->mdl, 1U);
            Hu3DMotionTimeSet(temp_r30->mdl, 50.0f);
            Hu3DMotionSpeedSet(temp_r30->mdl, 0.5f);
            Hu3DModelPosSetV(temp_r30->mdl, &temp_r30->pos);
        }
        for (var_r28 = 0; var_r28 < 3; var_r28++) {
            temp_r31->cnt[var_r28] += 1;
            switch (var_r28) {
            case 0:
                temp_r31->ang += temp_r31->angSpeed;
                if (temp_r31->ang >= 240.0f) {
                    temp_r31->ang = 100.0f;
                }
                break;
            case 1:
                if (temp_r31->cnt[var_r28] >= 0x64) {
                    temp_r31->cnt[var_r28] = 0;
                    Hu3DMotionTimeSet(temp_r30->mdl, 50.0f);
                }
                break;
            case 2:
                if (temp_r31->cnt[var_r28 + 1] != 0) {
                    temp_r31->radius += 20.0f;
                }
                break;
            }
        }
        temp_r30->pos.x = (f32) ((f64) temp_r31->radius * sin(PI_DEG(temp_r31->ang)));
        temp_r30->pos.z = (f32) ((f64) temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
        temp_r30->pos.y = 100.0f + temp_r31->y;
        temp_r30->rot.y = 180.0f + temp_r31->ang;
    }
}

void fn_1_7D74(void) {
    s32 sp8[4] = { 0x56, 0x58, 0x57, 0x59 };
    s32 var_r29;
    M554FxB *temp_r30;
    M554Obj *temp_r31;

    for (var_r29 = 0; var_r29 < 4; var_r29++) {
        temp_r30 = (M554FxB *) &lbl_1_bss_1360->fx[var_r29 + 4];
        temp_r31 = lbl_1_bss_1360->objs + sp8[var_r29];
        if (temp_r30->state == 0) {
            temp_r30->state = 1;
            temp_r30->cnt = 0;
            temp_r31->pos.x = 0.0f;
            temp_r31->pos.y = 0.0f;
            temp_r31->pos.z = 0.0f;
            temp_r31->rot.y = (f32) ((var_r29 * 0x1E) - 0xF);
            Hu3DModelAttrReset(temp_r31->mdl, 1U);
            Hu3DMotionTimeSet(temp_r31->mdl, (f32) (var_r29 * 0x19));
            Hu3DMotionSpeedSet(temp_r31->mdl, 0.5f);
            Hu3DModelPosSetV(temp_r31->mdl, &temp_r31->pos);
            Hu3DModelRotSetV(temp_r31->mdl, &temp_r31->rot);
            Hu3DModelAttrSet(temp_r31->mdl, 0x40000001U);
        }
        temp_r30->cnt++;
        temp_r31->rot.y -= 0.01;
    }
    temp_r31 = lbl_1_bss_1360->objs;
    temp_r31->rot.y -= 0.005f;
}

void fn_1_7F68(void) {
    lbl_1_bss_1360->fx[9].cnt = -1;
}

void fn_1_7F80(void) {

}

void fn_1_7F84(void) {
    s32 var_r31;

    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        *(s32 *) ((u8 *) lbl_1_bss_1360 + (var_r31 + 8) * 0x3C + 0x374) = -1;
    }
}

void fn_1_7FCC(void) {
    s32 sp8[2] = { 0x5A, 0x5B };
    s32 var_r29;
    M554FxC *temp_r31;
    M554Obj *temp_r30;

    for (var_r29 = 0; var_r29 < 2; var_r29++) {
        temp_r31 = (M554FxC *) &lbl_1_bss_1360->fx[var_r29 + 8];
        temp_r30 = lbl_1_bss_1360->objs + sp8[var_r29];
        switch (temp_r31->state) {
        case 0:
            temp_r31->state = 1;
            temp_r31->cnt = 0;
            temp_r31->flag = 0;
            Hu3DModelAttrReset(temp_r30->mdl, 1U);
            Hu3DMotionTimeSet(temp_r30->mdl, 0.0f);
            Hu3DMotionSpeedSet(temp_r30->mdl, 1.0f);
            Hu3DModelAttrSet(temp_r30->mdl, 0x40000001U);
            temp_r31->ang = 70.0f - (0.3f * (f32) (rand8() % 10));
            temp_r30->pos.y = 1352.0f;
            if (var_r29 == 0) {
                temp_r31->cnt = 0x23A;
                temp_r31->ang = 80.0f;
            } else {
                temp_r31->cnt = 0xC8;
                temp_r31->ang = -(0.3f * (f32) (rand8() % 10));
            }
            temp_r31->angSpeed = 1.1 + (0.1 * (f64) (rand8() % 40));
            temp_r31->radius = 1770.0f;
            temp_r31->radiusStep = temp_r31->radius - 270.0f;
            temp_r30->pos.x = temp_r31->radius * sin(PI_DEG(temp_r31->ang));
            temp_r30->pos.z = -600.0 + (temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
            break;
        case 1:
            if (temp_r31->cnt++ > 0x258) {
                if (temp_r31->flag == 0) {
                    temp_r31->state++;
                }
                temp_r31->cnt = 0x30;
            }
            temp_r30->pos.y = 1352.0f;
            temp_r30->pos.x = temp_r31->radius * sin(PI_DEG(temp_r31->ang));
            temp_r30->pos.z = -600.0 + (temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
            break;
        case 2:
            temp_r31->cnt--;
            temp_r30->pos.y -= 24.0f;
            temp_r31->radius -= temp_r31->radiusStep / 48.0f;
            temp_r31->ang -= temp_r31->angSpeed;
            temp_r30->pos.x = temp_r31->radius * sin(PI_DEG(temp_r31->ang));
            temp_r30->pos.z = -600.0 + (temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
            temp_r30->rot.y -= 15.0f;
            if (temp_r31->cnt == 0) {
                temp_r31->state++;
                HuAudFXPlay(0x891);
            }
            break;
        case 3:
            temp_r31->cnt++;
            if (temp_r30->pos.y >= 520.0f) {
                temp_r30->pos.y += 23.0f;
                temp_r31->ang -= 10.0;
                temp_r31->radius += 15.2f;
            } else {
                temp_r30->pos.y += 3.5;
                temp_r31->ang -= 6.0;
                temp_r31->radius += 1.3f;
            }
            temp_r30->pos.x = temp_r31->radius * sin(PI_DEG(temp_r31->ang));
            temp_r30->pos.z = -600.0 + (temp_r31->radius * cos(PI_DEG(temp_r31->ang)));
            temp_r30->rot.y -= 25.0f;
            if (temp_r31->cnt >= 0x96) {
                temp_r31->cnt = rand8() - 0x190;
                if (temp_r31->flag == 0) {
                    temp_r31->state = 1;
                } else {
                    temp_r31->state = 4;
                }
                if (var_r29 != 0) {
                    temp_r31->ang = 0.5 * (f64) (rand8() % 40);
                } else {
                    temp_r31->ang = 55.0 + (0.5 * (f64) (rand8() % 35));
                }
                temp_r31->angSpeed = 1.1 + (0.1 * (f64) (rand8() % 40));
                temp_r31->radius = 1570.0f;
                temp_r31->radius += (f32) ((rand8() % 9) * 0x32);
                temp_r31->radiusStep = temp_r31->radius - 270.0f;
            }
            break;
        }
    }
}

#include "REL/m530Dll.h"
#include "math.h"

#include "datadir_enum.h"

void fn_1_45A0(void);
void fn_1_4980(s32 no);
s32 fn_1_4A18(void);
void fn_1_4A80(M530Fruit *fruit, f32 time);
void fn_1_4AF4(M530Fruit *fruit, f32 start, f32 end);
void fn_1_4BAC(M530Fruit *fruit, s16 action);
void fn_1_51E8(M530Fruit *fruit);
void fn_1_525C(M530Fruit *fruit);
void fn_1_52B0(M530Fruit *fruit);
void fn_1_531C(M530Fruit *fruit);
void fn_1_5360(OMOBJ *obj);
void fn_1_57A4(OMOBJ *obj);
void fn_1_5BD4(OMOBJ *obj);
void fn_1_5E50(OMOBJ *obj);
void fn_1_5FE8(OMOBJ *obj);
void fn_1_61A8(OMOBJ *obj);
void fn_1_6280(OMOBJ *obj);
void fn_1_6358(M530Fruit *fruit);
void fn_1_6400(OMOBJ *obj);
s32 fn_1_645C(Vec *pos, f32 radius);
s32 fn_1_6518(Vec *pos, f32 radius);
s32 fn_1_65D4(Vec *pos, f32 radius);
s32 fn_1_66D8(s32 idx);
void fn_1_6740(void);
void fn_1_6868(void);
void fn_1_694C(s32 idx);
void fn_1_6980(s32 idx);
void fn_1_69B4(void);
s32 fn_1_6A44(Vec *pos);
s32 fn_1_6B80(Vec *pos, s16 dif);
s32 fn_1_6C50(s32 dif, s32 exclude);

char *lbl_1_data_258[21] = {
    "itemhook_f1",
    "itemhook_f2",
    "itemhook_f3",
    "itemhook_f4",
    "itemhook_f5",
    "itemhook_f6",
    "itemhook_f7",
    "itemhook_f8",
    "itemhook_f9",
    "itemhook_f10",
    "itemhook_f11",
    "itemhook_f12",
    "itemhook_f13",
    "itemhook_f14",
    "itemhook_f15",
    "itemhook_f16",
    "itemhook_f17",
    "itemhook_f18",
    "itemhook_f19",
    "itemhook_f20",
    "itemhook_f21",
};

s32 lbl_1_bss_C0;
s32 lbl_1_bss_C4[2];
s32 lbl_1_bss_CC;

void fn_1_45A0(void)
{
    s32 i;
    s32 j;
    s32 idx;
    OMOBJ *obj;

    for (i = 0; i < 21; i++) {
        obj = omAddObjEx(lbl_1_bss_B8, 0x3000, 0, 0, -1, fn_1_5360);
        obj->work[0] = i;
        lbl_1_bss_DC[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580001, 0x10000000, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_DC[i].mdlId, 2);
        Hu3DModelObjPosGet(lbl_1_bss_44[0], lbl_1_data_258[i], &lbl_1_bss_DC[i].pos);
        Hu3DModelHookSet(lbl_1_bss_44[0], lbl_1_data_258[i], lbl_1_bss_DC[i].mdlId);
        Hu3D3Dto2D(&lbl_1_bss_DC[i].pos, lbl_1_data_6C.no, &lbl_1_bss_DC[i].pos2d);
        lbl_1_bss_DC[i].basePos = lbl_1_bss_DC[i].pos;
        lbl_1_bss_DC[i].no = i;
        lbl_1_bss_DC[i].rot.x = lbl_1_bss_DC[i].rot.y = lbl_1_bss_DC[i].rot.z = 0.0f;
        Hu3DModelAttrSet(lbl_1_bss_DC[i].mdlId, 1);
        lbl_1_bss_DC[i].effId = -1;
        lbl_1_bss_DC[i].shadowId = -1;
    }
    fn_1_4980(5);
    fn_1_4980(6);
    for (i = 0; i < 4;) {
        idx = frandmod(21);
        if (idx >= 2 && lbl_1_bss_DC[idx].state == 0) {
            fn_1_4980(idx);
            i++;
        }
    }
    fn_1_439C(&lbl_1_bss_DC[0].basePos, &lbl_1_bss_DC[1].basePos, &lbl_1_bss_DC[20].basePos, &lbl_1_bss_D0);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_C4[i] = frandmod(1020) + 180;
    }
    for (i = 0; i < 1; i++) {
        for (j = i + 1; j < 2; j++) {
            if (lbl_1_bss_C4[i] < lbl_1_bss_C4[j]) {
                idx = lbl_1_bss_C4[i];
                lbl_1_bss_C4[i] = lbl_1_bss_C4[j];
                lbl_1_bss_C4[j] = idx;
            }
        }
    }
    lbl_1_bss_CC = 0;
    lbl_1_bss_C0 = 0;
}

void fn_1_4980(s32 no)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[no];
    fruit->type = 0;
    fruit->state = 2;
    fruit->sub = 4;
    fruit->timer2 = 0;
    fruit->timer = frandmod(80);
    Hu3DModelAttrSet(fruit->mdlId, 0x40000002);
    Hu3DMotionTimeSet(fruit->mdlId, 40.0f);
    Hu3DModelAttrReset(fruit->mdlId, 1);
}

s32 fn_1_4A18(void)
{
    s32 i;
    s32 count;
    s32 state;

    i = 0;
    count = 0;
    for (; i < 21; i++) {
        state = lbl_1_bss_DC[i].state;
        if (state >= 2 && state <= 4) {
            count++;
        }
    }
    return count;
}

void fn_1_4A80(M530Fruit *fruit, f32 time)
{
    Hu3DMotionTimeSet(fruit->mdlId, time + (100.0f * fruit->type));
}

void fn_1_4AF4(M530Fruit *fruit, f32 start, f32 end)
{
    Hu3DMotionStartEndSet(fruit->mdlId, start + (100.0f * fruit->type), end + (100.0f * fruit->type));
}

void fn_1_4BAC(M530Fruit *fruit, s16 action)
{
    Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
    Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
    Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
    switch (action) {
        case 0:
            fn_1_4AF4(fruit, 0.0f, 19.0f);
            fn_1_4A80(fruit, 0.0f);
            Hu3DModelAttrReset(fruit->mdlId, 1);
            break;
        case 1:
            if ((s32)frandmod(2) == 0) {
                Hu3DMotionStartEndSet(fruit->mdlId, 60.0f + (100.0f * fruit->type), 80.0f + (100.0f * fruit->type));
                Hu3DMotionTimeSet(fruit->mdlId, 60.0f + (100.0f * fruit->type));
            } else {
                Hu3DModelAttrSet(fruit->mdlId, 0x40000004);
                Hu3DMotionStartEndSet(fruit->mdlId, 60.0f + (100.0f * fruit->type), 80.0f + (100.0f * fruit->type));
                Hu3DMotionTimeSet(fruit->mdlId, 80.0f + (100.0f * fruit->type));
            }
            break;
        case 2:
            Hu3DMotionStartEndSet(fruit->mdlId, 81.0f + (100.0f * fruit->type), 99.0f + (100.0f * fruit->type));
            Hu3DMotionTimeSet(fruit->mdlId, 81.0f + (100.0f * fruit->type));
            break;
        case 3:
            Hu3DMotionStartEndSet(fruit->mdlId, 20.0f + (100.0f * fruit->type), 39.0f + (100.0f * fruit->type));
            Hu3DMotionTimeSet(fruit->mdlId, 20.0f + (100.0f * fruit->type));
            break;
        case 4:
            Hu3DMotionStartEndSet(fruit->mdlId, 40.0f + (100.0f * fruit->type), 59.0f + (100.0f * fruit->type));
            Hu3DMotionTimeSet(fruit->mdlId, 40.0f + (100.0f * fruit->type));
            break;
    }
}

void fn_1_51E8(M530Fruit *fruit)
{
    if (fruit->type == 1) {
        fruit->effId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580005, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(fruit->effId, 0x40000001);
        Hu3DModelHookSet(fruit->mdlId, "itemhook_ef", fruit->effId);
    }
}

void fn_1_525C(M530Fruit *fruit)
{
    if (fruit->effId != -1) {
        Hu3DModelHookObjReset(fruit->mdlId, "itemhook_ef");
        Hu3DModelKill(fruit->effId);
        fruit->effId = -1;
    }
}

void fn_1_52B0(M530Fruit *fruit)
{
    if (fruit->shadowId == -1) {
        fruit->shadowId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580002, 0x10000000, HEAP_MODEL));
        Hu3DModelPosSet(fruit->shadowId, fruit->basePos.x, 0.0f, fruit->basePos.z);
    }
}

void fn_1_531C(M530Fruit *fruit)
{
    if (fruit->shadowId != -1) {
        Hu3DModelKill(fruit->shadowId);
        fruit->shadowId = -1;
    }
}

void fn_1_5360(OMOBJ *obj)
{
    M530Fruit *fruit;
    s32 no;

    no = obj->work[0];
    fruit = &lbl_1_bss_DC[obj->work[0]];
    if (fruit->state == 0) {
        return;
    }
    if (fruit->state == 2) {
        fn_1_57A4(obj);
    }
    switch (fruit->state) {
        case 1:
            fn_1_5BD4(obj);
            break;
        case 3:
            if (fruit->sub == 4) {
                fruit->state = 4;
            } else {
                fruit->state = 5;
            }
            fruit->timer2 = 0;
            break;
        case 4:
            if (fruit->timer2++ == 0) {
                Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
                Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
                Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
                if ((s32)frandmod(2) == 0) {
                    Hu3DMotionStartEndSet(fruit->mdlId, 60.0f + (100.0f * fruit->type), 80.0f + (100.0f * fruit->type));
                    Hu3DMotionTimeSet(fruit->mdlId, 60.0f + (100.0f * fruit->type));
                } else {
                    Hu3DModelAttrSet(fruit->mdlId, 0x40000004);
                    Hu3DMotionStartEndSet(fruit->mdlId, 60.0f + (100.0f * fruit->type), 80.0f + (100.0f * fruit->type));
                    Hu3DMotionTimeSet(fruit->mdlId, 80.0f + (100.0f * fruit->type));
                }
                if (fruit->shadowId == -1) {
                    fruit->shadowId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580002, 0x10000000, HEAP_MODEL));
                    Hu3DModelPosSet(fruit->shadowId, fruit->basePos.x, 0.0f, fruit->basePos.z);
                }
            } else if (Hu3DMotionEndCheck(fruit->mdlId) != 0) {
                fruit->timer2 = 0;
                fruit->state = 5;
                Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
                Hu3DModelAttrSet(fruit->mdlId, 0x40000002);
            }
            break;
        case 5:
            fn_1_5E50(obj);
            break;
        case 6:
            fn_1_5FE8(obj);
            break;
        case 7:
            if (fruit->timer2++ >= 120) {
                fruit->state = 8;
                fruit->timer2 = 0;
            }
            break;
        case 8:
            fruit->timer2++;
            if ((fruit->timer2 % 2) != 0) {
                Hu3DModelAttrSet(fruit->mdlId, 1);
            } else {
                Hu3DModelAttrReset(fruit->mdlId, 1);
            }
            if (fruit->timer2 >= 20) {
                fruit->state = 9;
                fruit->timer2 = 0;
            }
            break;
        case 9:
            fn_1_61A8(obj);
            break;
        case 10:
            fn_1_6280(obj);
            break;
    }
}

void fn_1_57A4(OMOBJ *obj)
{
    M530Fruit *fruit;
    s32 no;

    no = obj->work[0];
    fruit = &lbl_1_bss_DC[obj->work[0]];
    if (MgSeqModeGet() >= 5) {
        switch (fruit->sub) {
            case 1:
                fruit->timer++;
                if (Hu3DMotionEndCheck(fruit->mdlId) != 0) {
                    fruit->timer = 0;
                    fruit->sub = 2;
                }
                break;
            case 2:
                if (fruit->timer++ >= 10) {
                    Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
                    Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
                    Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
                    Hu3DMotionStartEndSet(fruit->mdlId, 20.0f + (100.0f * fruit->type), 39.0f + (100.0f * fruit->type));
                    Hu3DMotionTimeSet(fruit->mdlId, 20.0f + (100.0f * fruit->type));
                    fruit->timer = 0;
                    fruit->sub = 3;
                }
                break;
            case 3:
                if (Hu3DMotionEndCheck(fruit->mdlId) != 0) {
                    fruit->timer = 0;
                    fruit->sub = 4;
                    if (fruit->type == 1) {
                        fruit->effId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580005, 0x10000000, HEAP_MODEL));
                        Hu3DModelAttrSet(fruit->effId, 0x40000001);
                        Hu3DModelHookSet(fruit->mdlId, "itemhook_ef", fruit->effId);
                    }
                }
                break;
            case 4:
                if (MgSeqModeGet() != 8) {
                    if (fruit->timer++ >= 160) {
                        Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
                        Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
                        Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
                        Hu3DMotionStartEndSet(fruit->mdlId, 40.0f + (100.0f * fruit->type), 59.0f + (100.0f * fruit->type));
                        Hu3DMotionTimeSet(fruit->mdlId, 40.0f + (100.0f * fruit->type));
                        fruit->timer = 0;
                        fruit->sub = 5;
                        if (fruit->effId != -1) {
                            Hu3DModelHookObjReset(fruit->mdlId, "itemhook_ef");
                            Hu3DModelKill(fruit->effId);
                            fruit->effId = -1;
                            return;
                        }
                    }
                }
                break;
            case 5:
                if (Hu3DMotionEndCheck(fruit->mdlId) != 0) {
                    fruit->timer = 0;
                    fruit->sub = 6;
                    return;
                }
                break;
            case 6:
                if (fruit->timer++ >= 120) {
                    fruit->state = 3;
                    fruit->timer = 0;
                }
                break;
        }
    }
}

void fn_1_5BD4(OMOBJ *obj)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[obj->work[0]];
    fruit->state = 2;
    fruit->sub = 1;
    fruit->timer2 = 0;
    fruit->timer = 0;
    fruit->basePos = fruit->pos;
    fruit->effId = -1;
    fruit->shadowId = -1;
    fruit->type = 0;
#ifdef TARGET_PC /* two golden ones; the third place the original looked at was the counter itself (2) */
    if (MgSeqTimerValueGet() < (u32)((lbl_1_bss_CC < 2) ? lbl_1_bss_C4[lbl_1_bss_CC] : (lbl_1_bss_CC == 2) ? 2 : 0)) {
#else
    if (MgSeqTimerValueGet() < (u32)lbl_1_bss_C4[lbl_1_bss_CC]) {
#endif
        lbl_1_bss_CC++;
        fruit->type = 1;
    }
    if (MgSeqModeGet() == 8) {
        fruit->type = 1;
    }
    Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
    Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
    Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
    fn_1_4AF4(fruit, 0.0f, 19.0f);
    fn_1_4A80(fruit, 0.0f);
    Hu3DModelAttrReset(fruit->mdlId, 1);
    Hu3DMotionCalc(fruit->mdlId);
    Hu3DModelPosSet(fruit->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(lbl_1_bss_44[0], lbl_1_data_258[fruit->no], fruit->mdlId);
}

void fn_1_5E50(OMOBJ *obj)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[obj->work[0]];
    if (fruit->timer2++ == 0) {
        Hu3DModelHookObjReset(lbl_1_bss_44[0], lbl_1_data_258[fruit->no]);
        fruit->basePos = fruit->pos;
        fruit->rot.y = 0.0f;
        Hu3DModelPosSetV(fruit->mdlId, &fruit->basePos);
        if (fruit->shadowId == -1) {
            fruit->shadowId = Hu3DModelCreate(HuDataSelHeapReadNum(0x580002, 0x10000000, HEAP_MODEL));
            Hu3DModelPosSet(fruit->shadowId, fruit->basePos.x, 0.0f, fruit->basePos.z);
        }
        fn_1_1B78(&fruit->basePos, 0x79C);
        return;
    }
    fruit->rot.y += 0.4f;
    fruit->basePos.y -= fruit->rot.y;
    if (fruit->basePos.y <= 25.0f) {
        fruit->basePos.y = 25.0f;
        fruit->timer2 = 0;
        if (fruit->sub == 4) {
            fruit->state = 6;
        } else {
            fruit->state = 7;
            fn_1_6358(fruit);
        }
    }
    Hu3DModelPosSetV(fruit->mdlId, &fruit->basePos);
}

void fn_1_5FE8(OMOBJ *obj)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[obj->work[0]];
    if (fruit->timer2++ == 0) {
        Hu3DModelAttrReset(fruit->mdlId, 0x40000001);
        Hu3DModelAttrReset(fruit->mdlId, 0x40000002);
        Hu3DModelAttrReset(fruit->mdlId, 0x40000004);
        Hu3DMotionStartEndSet(fruit->mdlId, 81.0f + (100.0f * fruit->type), 99.0f + (100.0f * fruit->type));
        Hu3DMotionTimeSet(fruit->mdlId, 81.0f + (100.0f * fruit->type));
        if (fruit->effId != -1) {
            Hu3DModelHookObjReset(fruit->mdlId, "itemhook_ef");
            Hu3DModelKill(fruit->effId);
            fruit->effId = -1;
        }
    } else if (Hu3DMotionEndCheck(fruit->mdlId) != 0) {
        fruit->state = 9;
        fruit->timer2 = 0;
    }
}

void fn_1_61A8(OMOBJ *obj)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[obj->work[0]];
    Hu3DModelHookObjReset(lbl_1_bss_44[0], lbl_1_data_258[fruit->no]);
    Hu3DModelAttrSet(fruit->mdlId, 1);
    if (fruit->effId != -1) {
        Hu3DModelHookObjReset(fruit->mdlId, "itemhook_ef");
        Hu3DModelKill(fruit->effId);
        fruit->effId = -1;
    }
    if (fruit->shadowId != -1) {
        Hu3DModelKill(fruit->shadowId);
        fruit->shadowId = -1;
    }
    fruit->state = 0;
    fruit->sub = 0;
    fruit->timer2 = 0;
}

void fn_1_6280(OMOBJ *obj)
{
    M530Fruit *fruit;

    fruit = &lbl_1_bss_DC[obj->work[0]];
    if ((fruit->timer2 % 2) != 0) {
        Hu3DModelAttrSet(fruit->mdlId, 1);
    } else {
        Hu3DModelAttrReset(fruit->mdlId, 1);
    }
    fruit->timer2++;
    if ((f32)fruit->timer2 >= 20.0f) {
        fruit->state = 9;
        fruit->timer2 = 0;
    }
}

void fn_1_6358(M530Fruit *fruit)
{
    OMOBJ *obj;
    s16 mdl;

    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x580006, 0x10000000, HEAP_MODEL));
    obj = omAddObjEx(lbl_1_bss_B8, 0x3000, 1, 0, -1, fn_1_6400);
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 3);
    omSetTra(obj, fruit->basePos.x, fruit->basePos.y, fruit->basePos.z);
}

void fn_1_6400(OMOBJ *obj)
{
    if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_B8, obj);
    }
}

s32 fn_1_645C(Vec *pos, f32 radius)
{
    Vec diff;
    s32 i;

    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].state >= 2 && lbl_1_bss_DC[i].state <= 7) {
            PSVECSubtract(pos, &lbl_1_bss_DC[i].basePos, &diff);
            if (PSVECMag(&diff) <= radius) {
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_6518(Vec *pos, f32 radius)
{
    Vec diff;
    s32 i;

    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].state >= 2 && lbl_1_bss_DC[i].state < 7) {
            PSVECSubtract(pos, &lbl_1_bss_DC[i].basePos, &diff);
            if (PSVECMag(&diff) <= radius) {
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_65D4(Vec *pos, f32 radius)
{
    Vec diff;
    s32 i;

    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].state >= 2 && lbl_1_bss_DC[i].state <= 7 && !((lbl_1_bss_DC[i].basePos.y - pos->y) > 120.0f)) {
            PSVECSubtract(pos, &lbl_1_bss_DC[i].basePos, &diff);
            diff.y = 0.0f;
            if (PSVECMag(&diff) <= radius) {
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_66D8(s32 idx)
{
    if (lbl_1_bss_DC[idx].state != 2) {
        return 0;
    }
    if (lbl_1_bss_DC[idx].sub < 4) {
        return 0;
    }
    lbl_1_bss_DC[idx].state = 3;
    return 1;
}

void fn_1_6740(void)
{
    s32 list[21];
    s32 i;
    s32 count;
    s32 idx;

    if (lbl_1_bss_C0++ >= 10) {
        i = 0;
        count = 0;
        for (; i < 21; i++) {
            if (lbl_1_bss_DC[i].state == 0) {
                list[count++] = i;
            }
        }
        if (count != 0) {
            if (fn_1_4A18() < 7) {
                idx = list[frandmod(count)];
                lbl_1_bss_DC[idx].state = 1;
                lbl_1_bss_C0 = 0;
            }
        }
    }
}

void fn_1_6868(void)
{
    s32 list[21];
    s32 i;
    s32 count;
    s32 idx;

    if (lbl_1_bss_C0++ >= 4) {
        i = 0;
        count = 0;
        for (; i < 21; i++) {
            if (lbl_1_bss_DC[i].state == 0) {
                list[count++] = i;
            }
        }
        if (count != 0) {
            idx = list[frandmod(count)];
            lbl_1_bss_DC[idx].state = 1;
            lbl_1_bss_C0 = 0;
        }
    }
}

void fn_1_694C(s32 idx)
{
    lbl_1_bss_DC[idx].timer2 = 0;
    lbl_1_bss_DC[idx].state = 9;
}

void fn_1_6980(s32 idx)
{
    lbl_1_bss_DC[idx].timer2 = 0;
    lbl_1_bss_DC[idx].state = 8;
}

void fn_1_69B4(void)
{
    s32 i;

    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].state != 0 && lbl_1_bss_DC[i].state != 9) {
            lbl_1_bss_DC[i].timer2 = 0;
            lbl_1_bss_DC[i].state = 10;
        }
    }
}

s32 fn_1_6A44(Vec *pos)
{
    Vec best;
    Vec diff;
    f32 bestDist;
    f32 dist;
    s32 bestIdx;
    s32 i;

    bestDist = 99999.0f;
    bestIdx = -1;
    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].sub != 0 && lbl_1_bss_DC[i].sub < 5) {
            PSVECSubtract(&lbl_1_bss_DC[i].basePos, pos, &diff);
            dist = PSVECMag(&diff);
            if (lbl_1_bss_DC[i].type == 1) {
                dist = 0.0f;
            }
            if (dist < bestDist) {
                bestIdx = i;
                bestDist = dist;
                best = lbl_1_bss_DC[i].basePos;
            }
        }
    }
    return bestIdx;
}

s32 fn_1_6B80(Vec *pos, s16 dif)
{
    s32 list[21];
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].sub != 0 && lbl_1_bss_DC[i].sub < 5 && lbl_1_bss_DC[i].state == 2) {
            list[count++] = i;
        }
    }
    if (count == 0) {
        return -1;
    }
    return list[frandmod(count)];
}

s32 fn_1_6C50(s32 dif, s32 exclude)
{
    s32 list[21];
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 21; i++) {
        if (lbl_1_bss_DC[i].state >= 4 && lbl_1_bss_DC[i].state <= 5 && lbl_1_bss_DC[i].sub >= 4) {
            if (dif <= 1) {
                if (lbl_1_bss_DC[i].state == 4) {
                } else {
                    goto add;
                }
            } else if (lbl_1_bss_DC[i].sub == 4) {
            add:
                if (i != exclude) {
                    list[count++] = i;
                }
            }
        }
    }
    if (count == 0) {
        return -1;
    }
    return list[frandmod(count)];
}

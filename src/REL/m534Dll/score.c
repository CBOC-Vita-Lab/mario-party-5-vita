// The original score.c did not pull in math.h (no sqrtf pool constants in its .rodata),
// so block it here and declare the libm functions that are used.
#define _MATH_H
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "string.h"

double sin(double);
double cos(double);

// Work of one score display (OMOBJ.data holds two of them, 0x40 bytes each)
typedef struct M534Score_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 time;
    /* 0x08 */ f32 radius;
    /* 0x0C */ f32 angle;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec rot;
    /* 0x34 */ s32 score;
    /* 0x38 */ s16 animId[3];
    /* 0x3E */ s16 unk3E;
} M534Score;

// TODO(shared header): m534Dll stage.c / m534.c
s32 fn_1_179C(void);
s32 fn_1_17C8(void);
s32 fn_1_49FC(void);

void fn_1_6BDC(OMOBJMAN *objman);
void fn_1_6C74(void);
void fn_1_6C78(OMOBJ *obj);
void fn_1_6CBC(OMOBJ *obj);
void fn_1_6CF4(OMOBJ *obj);
void fn_1_6DEC(OMOBJ *obj);
void fn_1_6EE0(OMOBJ *obj);
void fn_1_6FE8(OMOBJ *obj);
void fn_1_74B0(s32 no, s32 add);
s32 fn_1_74E8(s32 no);

s32 lbl_1_data_350[2] = { 0x5C0010, 0x5C0011 };
char lbl_1_data_358[3][8] = { "pos01", "pos02", "pos03" };
Vec lbl_1_data_370[2] = { { -800.0f, 800.0f, -600.0f }, { 800.0f, 800.0f, -600.0f } };
Vec lbl_1_data_388[2] = { { -250.0f, 280.0f, -100.0f }, { 250.0f, 280.0f, -100.0f } };
Vec lbl_1_data_3A0[2] = { { -360.0f, 340.0f, -270.0f }, { 360.0f, 340.0f, -270.0f } };

OMOBJ *lbl_1_bss_58;

void fn_1_6BDC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 0x32, 4, 0, -1, fn_1_6C78);
    lbl_1_bss_58 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, 0x80, 0x10000000);
    obj->data = work;
    memset(work, 0, 0x80);
    obj->stat |= 0x100;
}

void fn_1_6C74(void) { }

void fn_1_6C78(OMOBJ *obj)
{
    fn_1_6CF4(obj);
    fn_1_6EE0(obj);
    obj->objFunc = fn_1_6CBC;
}

void fn_1_6CBC(OMOBJ *obj)
{
    fn_1_6DEC(obj);
    fn_1_6FE8(obj);
}

void fn_1_6CF4(OMOBJ *obj)
{
    M534Score *work;
    M534Score *score;
    void *data;
    HU3DMODELID mdlId;
    s32 i;
    s32 j;

    work = obj->data;
    data = HuDataSelHeapReadNum(0x960032, 0x10000000, HEAP_MODEL);
    for (i = 0; i < 2; i++) {
        score = &work[i];
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_350[i], 0x10000000, HEAP_MODEL));
        obj->mdlId[i] = mdlId;
        Hu3DModelLayerSet(mdlId, 0);
        for (j = 0; j < 3; j++) {
            score->animId[j] = Hu3DAnimCreate(data, mdlId, lbl_1_data_358[j]);
            Hu3DAnimAttrSet(score->animId[j], 1);
        }
    }
}

void fn_1_6DEC(OMOBJ *obj)
{
    M534Score *work;
    M534Score *score;
    s32 i;
    s32 value;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        score = &work[i];
        value = score->score;
        if (value > 999) {
            value = 999;
        }
        Hu3DAnimBankSet(score->animId[0], (u16)(value / 100));
        value %= 100;
        Hu3DAnimBankSet(score->animId[1], (u16)(value / 10));
        Hu3DAnimBankSet(score->animId[2], (u16)(value % 10));
    }
}

void fn_1_6EE0(OMOBJ *obj)
{
    M534Score *work;
    s32 i;
    HU3DMODELID mdlId;
    HU3DMODELID baseId;
    HU3DMOTID motId;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            baseId = Hu3DModelCreate(HuDataSelHeapReadNum(0x5C000E, 0x10000000, HEAP_MODEL));
            mdlId = baseId;
            motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(0x5C000F, 0x10000000, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(baseId);
        }
        obj->mdlId[i + 2] = mdlId;
        Hu3DMotionSet(mdlId, motId);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelHookSet(mdlId, "itemhook_sao", obj->mdlId[i]);
        Hu3DModelAttrSet(mdlId, 1);
    }
}

void fn_1_6FE8(OMOBJ *obj)
{
    M534Score *work;
    M534Score *score;
    HU3DMODELID mdlId;
    f32 t;
    Vec pos;
    s32 i;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        score = &work[i];
        mdlId = obj->mdlId[i + 2];
        switch (score->state) {
            case 0:
                score->radius = 20.0f;
                score->angle = 90.0f * i;
                score->pos = lbl_1_data_370[i];
                score->state++;
                break;
            case 1:
                if (fn_1_179C() != 0 && fn_1_17C8() != 0) {
                    Hu3DModelAttrReset(mdlId, 1);
                    score->time = 0.0f;
                    score->state++;
                }
                break;
            case 2:
                score->time += 0.02;
                if (score->time > 1.0) {
                    score->time = 1.0f;
                }
                t = sin(1.5707963267948966 * score->time);
                score->pos.x = lbl_1_data_370[i].x + (t * (lbl_1_data_388[i].x - lbl_1_data_370[i].x));
                score->pos.y = lbl_1_data_370[i].y + (t * (lbl_1_data_388[i].y - lbl_1_data_370[i].y));
                score->pos.z = lbl_1_data_370[i].z + (t * (lbl_1_data_388[i].z - lbl_1_data_370[i].z));
                if (fn_1_49FC() != 0) {
                    score->time = 0.0f;
                    score->state++;
                }
                break;
            case 3:
                score->time += 0.02;
                if (score->time > 1.0) {
                    score->time = 1.0f;
                }
                t = score->time;
                score->pos.x = lbl_1_data_388[i].x + (t * (lbl_1_data_3A0[i].x - lbl_1_data_388[i].x));
                score->pos.y = lbl_1_data_388[i].y + (t * (lbl_1_data_3A0[i].y - lbl_1_data_388[i].y));
                score->pos.z = lbl_1_data_388[i].z + (t * (lbl_1_data_3A0[i].z - lbl_1_data_388[i].z));
                break;
        }
        score->angle += 1.0;
        PSVECAdd(&score->pos, &score->vel, &score->pos);
        pos.x = score->pos.x + (score->radius * sin((3.141592653589793 * score->angle) / 180.0));
        pos.y = score->pos.y + (score->radius * cos((3.141592653589793 * score->angle) / 180.0));
        pos.z = score->pos.z;
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSetV(mdlId, &score->rot);
    }
}

void fn_1_74B0(s32 no, s32 add)
{
    M534Score *work;

    work = lbl_1_bss_58->data;
    work[no].score += add;
}

s32 fn_1_74E8(s32 no)
{
    M534Score *work;

    work = lbl_1_bss_58->data;
    return work[no].score;
}

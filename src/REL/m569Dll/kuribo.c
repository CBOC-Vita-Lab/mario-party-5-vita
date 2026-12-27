#include "REL/m569Dll.h"
#include "math.h"

s32 lbl_1_bss_100;
s32 lbl_1_bss_104;
M569Cheer *lbl_1_bss_108[0x12];

const s32 lbl_1_rodata_F8[3] = { 0x7C0006, 0x7C0007, 0x7C0008 };

HuVecF lbl_1_data_238 = { 150.0f, 100.0f, -800.0f };
HuVecF lbl_1_data_244 = { 400.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_250[0x11] = {
    { -400.0f, -100.0f, 150.0f },
    { -300.0f, -100.0f, 150.0f },
    { -200.0f, -100.0f, 150.0f },
    { -100.0f, -100.0f, 150.0f },
    { 0.0f, -100.0f, 150.0f },
    { 100.0f, -100.0f, 150.0f },
    { 200.0f, -100.0f, 150.0f },
    { 300.0f, -100.0f, 150.0f },
    { 400.0f, -100.0f, 150.0f },
    { -350.0f, -100.0f, 200.0f },
    { -250.0f, -100.0f, 200.0f },
    { -150.0f, -100.0f, 200.0f },
    { -50.0f, -100.0f, 200.0f },
    { 50.0f, -100.0f, 200.0f },
    { 150.0f, -100.0f, 200.0f },
    { 250.0f, -100.0f, 200.0f },
    { 350.0f, -100.0f, 200.0f },
};

M569Kuribo *fn_1_582C(void)
{
    OMOBJ *obj;
    M569Kuribo *work;
    s16 mdl;
    s32 i;
    s16 mot;

    obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 1, 3, -1, fn_1_5D5C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x40, 0x10000000);
    work = obj->data;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0005, 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    for (i = 0; i < 3; i++) {
        mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_F8[i], 0x10000000, HEAP_MODEL));
        obj->mtnId[i] = mot;
    }
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DMotionSet(mdl, obj->mtnId[1]);
    Hu3DMotionSpeedSet(obj->mdlId[0], 3.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0005, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    for (i = 0; i < 3; i++) {
        work->motId2[i] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_rodata_F8[i], 0x10000000, HEAP_MODEL));
    }
    Hu3DModelAttrSet(mdl, 0x800000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelScaleSet(mdl, 1.0f, -1.0f, 1.0f);
    Hu3DMotionSet(mdl, work->motId2[1]);
    Hu3DMotionSpeedSet(obj->mdlId[1], 3.0f);
    work->motState = 1;
    work->mode = 0;
    work->pos = lbl_1_data_238;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->prevTime = 0.0f;
    return work;
}

void fn_1_5A9C(OMOBJ *obj, s32 state)
{
    M569Kuribo *work = obj->data;
    float blend = 0.0f;
    float speed = 10.0f;
    u32 attr = 0x40000001;

    if (work->motState != state) {
        work->motState = state;
        Hu3DModelAttrReset(obj->mdlId[0], 0x40000003);
        Hu3DModelAttrReset(obj->mdlId[1], 0x40000003);
        switch (state) {
            case 0:
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                Hu3DMotionSpeedSet(obj->mdlId[1], 1.0f);
                break;
            case 1:
                Hu3DMotionSpeedSet(obj->mdlId[0], 3.0f);
                Hu3DMotionSpeedSet(obj->mdlId[1], 3.0f);
                break;
            case 2:
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                Hu3DMotionSpeedSet(obj->mdlId[1], 1.0f);
                attr = 0;
                break;
        }
        Hu3DModelAttrSet(obj->mdlId[0], attr);
        Hu3DMotionSet(obj->mdlId[0], obj->mtnId[state]);
        Hu3DModelAttrSet(obj->mdlId[1], attr);
        Hu3DMotionSet(obj->mdlId[1], obj->mtnId[state]);
    }
}

void fn_1_5C54(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;
    float time;

    time = Hu3DMotionTimeGet(obj->mdlId[0]);
    switch (work->motState) {
        case 1:
            if (time < work->prevTime) {
                fn_1_109C(&work->pos, 0x2CE);
            }
            if (work->prevTime < 20.0f) {
                if (20.0f <= time) {
                    fn_1_109C(&work->pos, 0x2CE);
                }
            }
            break;
        case 2:
            if (work->prevTime < 10.0f) {
                if (10.0f <= time) {
                    fn_1_109C(&work->pos, 0x2DE);
                }
            }
            break;
    }
    work->prevTime = time;
}

void fn_1_5D5C(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;
    HuVecF target = { 0.0f, 100.0f, -800.0f };

    fn_1_5C54(obj);
    if (lbl_1_bss_100 == 0) {
        if (fn_1_3378(&work->pos, &target, &work->rot, 4.0f) != 0) {
            lbl_1_bss_100 = 1;
            obj->work[0] = 0;
            Hu3DModelAttrReset(obj->mdlId[0], 0x40000001);
        }
    } else {
        if (obj->work[0]++ == 5) {
            obj->work[0] = 0;
            obj->objFunc = fn_1_5F48;
        }
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_5F48(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;

    fn_1_5C54(obj);
    work->rot.y = fn_1_349C(work->rot.y, 0.0f, 10.0f);
    if (work->rot.y == 0.0f) {
        lbl_1_bss_14 = 1;
        Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
        obj->objFunc = fn_1_60F0;
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_60F0(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;
    HuVecF targets[3] = {
        { 0.0f, 100.0f, -670.0f },
        { 0.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, 0.0f },
    };
    s32 arrived;

    fn_1_5C54(obj);
    if (obj->work[2] != 0) {
        obj->work[2]--;
        return;
    }
    if (obj->work[0] == 1) {
        if (obj->work[1] == 0) {
            if (work->pos.y < 70.0f) {
                obj->work[1] = 1;
                obj->work[2] = 5;
            }
        } else if (obj->work[1] == 1 && work->pos.y < 35.0f) {
            obj->work[1] = 2;
            obj->work[2] = 5;
        }
    }
    arrived = fn_1_3378(&work->pos, &targets[obj->work[0]], &work->rot, 10.0f);
    if (arrived != 0) {
        obj->work[0]++;
        if (obj->work[0] == 3) {
            Hu3DModelAttrReset(obj->mdlId[0], 0x40000001);
            obj->work[0] = 0;
            obj->work[1] = 0;
            obj->work[2] = 0;
            obj->objFunc = fn_1_6418;
        }
        if (obj->work[0] == 1) {
            Hu3DMotionSpeedSet(obj->mdlId[0], 3.0f);
            Hu3DMotionSpeedSet(obj->mdlId[1], 3.0f);
            Hu3DModelAttrReset(obj->mdlId[1], 1);
        }
    }
    Hu3DModelPosSet(obj->mdlId[1], work->pos.x, 0.0f, work->pos.z);
    Hu3DModelRotSetV(obj->mdlId[1], &work->rot);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_6418(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;
    float angle;

    fn_1_5C54(obj);
    switch (obj->work[0]) {
        case 0:
            fn_1_5A9C(obj, 2);
            fn_1_735C();
            lbl_1_bss_14 = 2;
            obj->work[0] = 1;
            obj->work[1] = 0;
            break;
        case 1:
            obj->work[1]++;
            if (obj->work[1] == 0x19) {
                CharEffectDustCreate(1, 1.0f, &work->pos);
            }
            if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
                obj->work[0] = 2;
                obj->work[1] = 0;
            }
            break;
        case 2:
            if (obj->work[1]++ == 0x1E) {
                fn_1_5A9C(obj, 1);
                obj->work[0] = 3;
                obj->work[1] = 0;
            }
            break;
        case 3:
            obj->work[1]++;
            if (fn_1_3378(&work->pos, &lbl_1_data_244, &work->rot, 7.0f) != 0) {
                obj->work[1] = 0;
                obj->work[0] = 4;
            }
            break;
        case 4:
            angle = 180.0 * (atan2(lbl_1_bss_34.pos.x - work->pos.x, lbl_1_bss_34.pos.z - work->pos.z) / 3.141592653589793);
            if (angle < 0.0f) {
                angle += 360.0f;
            }
            work->rot.y = fn_1_349C(work->rot.y, angle, 10.0f);
            if (fabs(work->rot.y - angle) <= 0.1f) {
                work->rot.y = angle;
                obj->work[0] = 0;
                fn_1_5A9C(obj, 0);
                work->mode = 1;
                obj->objFunc = fn_1_6A48;
            }
            break;
    }
    Hu3DModelPosSetV(obj->mdlId[1], &work->pos);
    Hu3DModelRotSetV(obj->mdlId[1], &work->rot);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_6A48(OMOBJ *obj)
{
    M569Kuribo *work = obj->data;

    fn_1_5C54(obj);
    switch (work->mode) {
        case 1:
            break;
        case 2:
            fn_1_5A9C(obj, 2);
            work->mode = 3;
            obj->work[0] = 0;
            return;
        case 3:
            obj->work[0]++;
            if (obj->work[0] == 0x19) {
                CharEffectDustCreate(1, 1.0f, &work->pos);
            }
            if (Hu3DMotionEndCheck(obj->mdlId[0]) != 0) {
                fn_1_5A9C(obj, 0);
                work->mode = 1;
            }
    }
}

void fn_1_6D9C(s32 *state)
{
    if (*state == 1) {
        *state = 2;
    }
}

void fn_1_6DB4(void)
{
    OMOBJ *obj;
    s16 mdl;
    s32 i;
    s16 mot;
    s32 rnd;

    for (i = 0; i < 0x11; i++) {
        obj = omAddObjEx(lbl_1_bss_D4, 0x2000, 1, 1, -1, fn_1_702C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x40, 0x10000000);
        lbl_1_bss_108[i] = obj->data;
        if (i == 4) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C0009, 0x10000000, HEAP_MODEL));
        } else if (i == 3) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C000B, 0x10000000, HEAP_MODEL));
        } else {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x7C000D, 0x10000000, HEAP_MODEL));
        }
        obj->mdlId[0] = mdl;
        mot = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x7C000E, 0x10000000, HEAP_MODEL));
        obj->mtnId[0] = mot;
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DMotionSet(mdl, obj->mtnId[0]);
        rnd = frandmod(Hu3DMotionMaxTimeGet(mdl));
        Hu3DMotionTimeSet(mdl, rnd);
        lbl_1_bss_108[i]->basePos = lbl_1_data_250[i];
        lbl_1_bss_108[i]->offX = 0.0f;
        lbl_1_bss_108[i]->offY = 0.0f;
        lbl_1_bss_108[i]->offZ = 0.0f;
        lbl_1_bss_108[i]->state = 0;
        lbl_1_bss_108[i]->timer = 0;
    }
}

void fn_1_702C(OMOBJ *obj)
{
    M569Cheer *work = obj->data;

    switch (work->state) {
        case 1:
            work->timer += 8;
            if (work->axis != 0) {
                work->offX = 5.0 * sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0);
            } else {
                work->offY = 5.0 * sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0);
            }
            if (obj->work[0]++ == 0x5A) {
                HuAudFXStop(lbl_1_bss_104);
                obj->work[0] = 0;
                work->state = 0;
            }
            break;
        case 2:
            work->timer += 8;
            if (work->axis != 0) {
                work->offX = 5.0 * sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0);
            } else {
                work->offY = 5.0 * sin((3.141592653589793 * (float)(work->timer % 180)) / 180.0);
            }
            break;
    }
    omSetRot(obj, 0.0f, 180.0f, 0.0f);
    omSetTra(obj, work->basePos.x + work->offX, work->basePos.y + work->offY, work->basePos.z);
}

void fn_1_735C(void)
{
    s32 i;

    for (i = 0; i < 0x11; i++) {
        if (lbl_1_bss_108[i]->state == 0) {
            lbl_1_bss_108[i]->state = 1;
            lbl_1_bss_108[i]->timer += frandmod(0x5A) * 8;
            lbl_1_bss_108[i]->axis = frandmod(2);
        }
    }
}

void fn_1_741C(void)
{
    s32 i;

    for (i = 0; i < 0x11; i++) {
        if (lbl_1_bss_108[i]->state == 0) {
            lbl_1_bss_108[i]->state = 2;
            lbl_1_bss_108[i]->axis = frandmod(2);
        }
    }
}

void fn_1_74B0(void)
{
    lbl_1_bss_104 = HuAudFXPlay(0x39D);
}

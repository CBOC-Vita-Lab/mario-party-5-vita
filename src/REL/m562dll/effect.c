#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m562dll/effect.h"

void fn_1_2CEF4(M562ColList *list, M562ColArray *arr, u16 axis, u16 arg3, u16 arg4);
void fn_1_2D234(u16 axis, M562SweepList *sweep, M562ColArray *arr);
void fn_1_2D3F0(M562SweepList *sweep);
void fn_1_2D434(M562SweepEvent *events, s16 lo, s16 hi);
u16 fn_1_2D8FC(M562SweepEvent *events, s16 lo, s16 hi);
void fn_1_2DC08(s16 arg0, Vec *pos, s16 type);
s16 fn_1_2E600(s16 arg0, float arg2, float arg3, float arg4, float arg5, M562EffectParam *arg1);
void fn_1_2E8A4(void);
void fn_1_2EB08(void);
void fn_1_2DB24(void);
void fn_1_2DB74(void);
void fn_1_2ED2C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);

M562EffectParam lbl_1_data_FF8 = {
    0,
    { 0xA0, 0xA0, 0xA0, 0xFF },
    { 0x00, 0x00, 0x00, 0xFF },
    { 0.0f, 2.0f, 1.0f },
    { 0.95f, 0.99f, 0.95f },
    0.0f,
    0.0f,
    1.0f,
    -4.0f,
    0.0f,
};

s16 lbl_1_bss_79F8[16];
M562EffectParam *lbl_1_bss_7A18;

void fn_1_2CD6C(M562ColList *list, s16 max)
{
    memset(list, 0, sizeof(M562ColList));
    list->arr.count = 0;
    list->max = max;
    list->arr.data = HuMemDirectMallocNum(HEAP_HEAP, max * sizeof(M562ColObj), HU_MEMNUM_OVL);
    memset(list->arr.data, 0, max * sizeof(M562ColObj));
}

void fn_1_2CDE8(M562ColList *list)
{
    if (list->arr.data != 0) {
        HuMemDirectFree(list->arr.data);
        list->arr.count = 0;
    }
    memset(list, 0, sizeof(M562ColList));
}

void fn_1_2CE3C(M562ColList *list, M562ColCallback callback)
{
    list->callback = callback;
}

void fn_1_2CE44(M562ColList *list)
{
    fn_1_2CEF4(list, &list->arr, 2, 1, 0);
    list->arr.count = 0;
}

void fn_1_2CE8C(M562ColList *list, s16 id, s32 flag, Vec *pos, float radius, s32 user)
{
    M562ColObj *obj;

    if (list->arr.count < list->max) {
        obj = &list->arr.data[list->arr.count];
        obj->id = id;
        obj->user = user;
        obj->pos = *pos;
        obj->radius = radius;
        obj->flag = flag;
        list->arr.count++;
    }
}

void fn_1_2CEF4(M562ColList *list, M562ColArray *arr, u16 axis, u16 arg3, u16 arg4)
{
    M562SweepList sweep;
    M562ColArray tmp;
    s16 unused;
    s32 i;
    s32 j;
    s32 changed;
    M562ColObj *a;
    M562ColObj *b;
    Vec diff;
    float dist;
    M562SweepEvent *ev;
    u16 depth;
    u16 cntA;
    u16 cntB;
    u16 nextAxis;
    u16 nextArg3;
    M562ColCallback cb;

    if (arr->count < 10 || axis == 3) {
        if (list->callback != 0) {
            for (i = 0; i < arr->count; i++) {
                for (j = i + 1; j < arr->count; j++) {
                    a = &arr->data[i];
                    b = &arr->data[j];
                    VECSubtract(&a->pos, &b->pos, &diff);
                    dist = VECMag(&diff);
                    if (dist <= a->radius + b->radius) {
                        cb = list->callback;
                        cb(a, b);
                    }
                }
            }
        }
    }
    else {
        fn_1_2D234(axis, &sweep, arr);
        fn_1_2D3F0(&sweep);
        tmp.count = 0;
        tmp.data = HuMemDirectMallocNum(HEAP_HEAP, arr->count * sizeof(M562ColObj), HU_MEMNUM_OVL);
        memset(tmp.data, 0, arr->count * sizeof(M562ColObj));
        depth = 0;
        cntA = 0;
        cntB = 0;
        nextAxis = arg3;
        nextArg3 = arg4;
        unused = 3;
        changed = 0;
        for (i = 0; i < sweep.count; i++) {
            ev = &sweep.data[i];
            if (ev->type == 0) {
                depth++;
                if (tmp.count < arr->count) {
                    tmp.data[tmp.count] = *ev->obj;
                    tmp.count++;
                }
                if (ev->obj->flag != 0) {
                    cntB++;
                }
                else {
                    cntA++;
                }
            }
            else {
                depth--;
                if (cntA == 0) {
                    tmp.count--;
                }
                if (ev->obj->flag != 0) {
                    cntB--;
                }
                else {
                    cntA--;
                }
                if (depth == 0) {
                    if (i < sweep.count - 1) {
                        changed = 1;
                    }
                    if (changed != 0) {
                        if (axis == 2) {
                            nextAxis = 1;
                            nextArg3 = 0;
                        }
                        else if (axis == 1) {
                            nextAxis = 2;
                            nextArg3 = 0;
                        }
                        else if (axis == 0) {
                            nextAxis = 2;
                            nextArg3 = 1;
                        }
                    }
                    if (tmp.count != 0) {
                        fn_1_2CEF4(list, &tmp, nextAxis, nextArg3, 3);
                    }
                    tmp.count = 0;
                }
            }
        }
        if (tmp.data != 0) {
            HuMemDirectFree(tmp.data);
            tmp.count = 0;
        }
        if (sweep.data != 0) {
            HuMemDirectFree(sweep.data);
            sweep.count = 0;
        }
    }
}

void fn_1_2D234(u16 axis, M562SweepList *sweep, M562ColArray *arr)
{
    float value;
    float radius;
    u16 i;
    M562ColObj *obj;

    sweep->count = arr->count * 2;
    sweep->data = HuMemDirectMallocNum(HEAP_HEAP, sweep->count * sizeof(M562SweepEvent), HU_MEMNUM_OVL);
    memset(sweep->data, 0, sweep->count * sizeof(M562SweepEvent));
    for (i = 0; i < arr->count; i++) {
        obj = &arr->data[i];
        radius = obj->radius;
        value = (axis == 0) ? obj->pos.x : ((axis == 1) ? obj->pos.y : obj->pos.z);
        sweep->data[i * 2].type = 0;
        sweep->data[i * 2].value = value - radius;
        sweep->data[i * 2].obj = obj;
        sweep->data[i * 2 + 1].type = 1;
        sweep->data[i * 2 + 1].value = value + radius;
        sweep->data[i * 2 + 1].obj = obj;
    }
}


void fn_1_2D3F0(M562SweepList *sweep)
{
    fn_1_2D434(sweep->data, 0, (s16)sweep->count - 1);
}

void fn_1_2D434(M562SweepEvent *events, s16 lo, s16 hi)
{
    s16 p;

    if (lo < hi) {
        p = fn_1_2D8FC(events, lo, hi);
        fn_1_2D434(events, lo, p - 1);
        fn_1_2D434(events, p + 1, hi);
    }
}

u16 fn_1_2D8FC(M562SweepEvent *events, s16 lo, s16 hi)
{
    s16 i;
    s16 j;
    u16 type;
    M562ColObj *obj;
    float value;
    float pivot;

    i = lo - 1;
    j = hi;
    pivot = events[hi].value;
    while (1) {
        do {
            i++;
        } while (events[i].value < pivot);
        while (i < --j && pivot < events[j].value) {
        }
        if (i >= j) {
            break;
        }
        type = events[i].type;
        value = events[i].value;
        obj = events[i].obj;
        events[i].type = events[j].type;
        events[i].value = events[j].value;
        events[i].obj = events[j].obj;
        events[j].type = type;
        events[j].value = value;
        events[j].obj = obj;
    }
    type = events[i].type;
    value = events[i].value;
    obj = events[i].obj;
    events[i].type = events[hi].type;
    events[i].value = events[hi].value;
    events[i].obj = events[hi].obj;
    events[hi].type = type;
    events[hi].value = value;
    events[hi].obj = obj;
    return i;
}

void fn_1_2DB24(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_79F8[i] = -1;
    }
    lbl_1_bss_7A18 = NULL;
}

void fn_1_2DB74(void)
{
    s32 i;

    if (lbl_1_bss_7A18 != 0) {
        HuMemDirectFree(lbl_1_bss_7A18);
        lbl_1_bss_7A18 = NULL;
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_79F8[i] = -1;
    }
    lbl_1_bss_7A18 = NULL;
}

void fn_1_2DC08(s16 arg0, Vec *pos, s16 type)
{
    s16 i;
    float scale;

    scale = 1.5f;
    if (type == 2) {
        for (i = 0; i < 16; i++) {
            lbl_1_data_FF8.vel.x = scale * (28.0 * HuSin(270.0f + (22.5f * i)));
            lbl_1_data_FF8.vel.y = 3.0f;
            lbl_1_data_FF8.vel.z = scale * (28.0 * HuCos(270.0f + (22.5f * i)));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 240.0f, &lbl_1_data_FF8);
        }
        for (i = 0; i < 16; i++) {
            lbl_1_data_FF8.vel.x = scale * (22.0 * HuSin(270.0 + (22.5 + (22.5f * i))));
            lbl_1_data_FF8.vel.y = 3.0f;
            lbl_1_data_FF8.vel.z = scale * (22.0 * HuCos(270.0 + (22.5 + (22.5f * i))));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 240.0f, &lbl_1_data_FF8);
        }
    }
    else if (type == 0) {
        for (i = 0; i < 8; i++) {
            lbl_1_data_FF8.vel.x = scale * (8.0 * HuSin(270.0f + (45.0f * i)));
            lbl_1_data_FF8.vel.y = 2.0f;
            lbl_1_data_FF8.vel.z = scale * (8.0 * HuCos(270.0f + (45.0f * i)));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 100.0f, &lbl_1_data_FF8);
        }
        for (i = 0; i < 8; i++) {
            lbl_1_data_FF8.vel.x = scale * (6.0 * HuSin(270.0 + (22.5 + (45.0f * i))));
            lbl_1_data_FF8.vel.y = 2.0f;
            lbl_1_data_FF8.vel.z = scale * (6.0 * HuCos(270.0 + (22.5 + (45.0f * i))));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 100.0f, &lbl_1_data_FF8);
        }
    }
    else if (type == 1) {
        lbl_1_data_FF8.colorStart.a = 0x80;
        for (i = 0; i < 8; i++) {
            lbl_1_data_FF8.vel.x = scale * (3.5 * HuSin(270.0f + (45.0f * i)));
            lbl_1_data_FF8.vel.y = 1.0f;
            lbl_1_data_FF8.vel.z = scale * (3.5 * HuCos(270.0f + (45.0f * i)));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 50.0f, &lbl_1_data_FF8);
        }
        for (i = 0; i < 5; i++) {
            lbl_1_data_FF8.vel.x = scale * (1.5 * HuSin(270.0 + (22.5 + (72.0f * i))));
            lbl_1_data_FF8.vel.y = 1.0f;
            lbl_1_data_FF8.vel.z = scale * (1.5 * HuCos(270.0 + (22.5 + (72.0f * i))));
            fn_1_2E600(arg0, pos->x, pos->y * scale, pos->z, 30.0f, &lbl_1_data_FF8);
        }
        lbl_1_data_FF8.colorStart.a = 0xFF;
    }
}

s16 fn_1_2E600(s16 arg0, float arg2, float arg3, float arg4, float arg5, M562EffectParam *arg1)
{
    s16 cameraNo;
    s16 index;
    s16 cameraBit;
    s16 result;
    HU3DMODEL *modelP;
    M562EffectParam *paramP;
    s16 modelId;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    fn_1_2E8A4();
    result = -1;
    cameraNo = 0;
    cameraBit = 1;
    for (; cameraNo < 16; cameraNo++, cameraBit = (s16)(cameraBit << 1)) {
        if (((cameraBit & arg0) != 0) && (Hu3DCamera[cameraNo].fov != -1.0f)) {
            modelId = lbl_1_bss_79F8[cameraNo];
            if (modelId == -1) {
                return -1;
            }
            modelP = &Hu3DData[modelId];
            particleP = modelP->hookData;
            paramP = particleP->work;
            particleDataP = &particleP->data[particleP->emitCnt];
            index = particleP->emitCnt;
            for (; index < particleP->maxCnt; index++, particleDataP++) {
                if (!particleDataP->scale) {
                    break;
                }
            }
            if (index >= particleP->maxCnt) {
                particleDataP = particleP->data;
                for (index = 0; index < particleP->maxCnt; index++, particleDataP++) {
                    if (!particleDataP->scale) {
                        break;
                    }
                }
            }
            if (index != particleP->maxCnt) {
                paramP[index] = *arg1;
                particleDataP->cameraBit = arg0;
                particleDataP->pos.x = arg2;
                particleDataP->pos.y = arg3;
                particleDataP->pos.z = arg4;
                particleDataP->vel = arg1->vel;
                particleDataP->color = arg1->colorStart;
                particleDataP->scaleBase = arg5;
                particleDataP->scale = arg5;
                particleDataP->time = 0;
                particleDataP->parManId = -1;
                particleP->emitCnt = index;
                result = index;
            }
        }
    }
    return result;
}

void fn_1_2E8A4(void)
{
    s16 cameraNo;
    s16 i;
    void *data;
    ANIMDATA *anim;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = NULL;
    for (cameraNo = 0; cameraNo < 16; cameraNo++) {
        if (Hu3DCamera[cameraNo].fov != -1.0f) {
            if (lbl_1_bss_79F8[cameraNo] != -1) {
                particleP = Hu3DData[lbl_1_bss_79F8[cameraNo]].hookData;
                if (particleP->anim != 0) {
                    anim = particleP->anim;
                }
            }
            else {
                if (!anim) {
                    data = HuDataSelHeapReadNum(0x750070, HU_MEMNUM_OVL, HEAP_MODEL);
                    anim = HuSprAnimRead(data);
                }
                lbl_1_bss_79F8[cameraNo] = Hu3DParticleCreate(anim, 0x96);
                Hu3DModelLayerSet(lbl_1_bss_79F8[cameraNo], 4);
                Hu3DParticleHookSet(lbl_1_bss_79F8[cameraNo], fn_1_2ED2C);
                Hu3DModelCameraSet(lbl_1_bss_79F8[cameraNo], 1 << cameraNo);
                if (!lbl_1_bss_7A18) {
                    lbl_1_bss_7A18 = HuMemDirectMallocNum(HEAP_HEAP, 0x20D0, HU_MEMNUM_OVL);
                }
                Hu3DParticleBlendModeSet(lbl_1_bss_79F8[cameraNo], 0);
                particleP = Hu3DData[lbl_1_bss_79F8[cameraNo]].hookData;
                particleP->emitCnt = 0;
                particleP->work = lbl_1_bss_7A18;
                particleP->count = 1;
                for (particleDataP = particleP->data, i = 0; i < particleP->maxCnt; i++, particleDataP++) {
                    particleDataP->scale = 0.0f;
                }
            }
        }
    }
}

void fn_1_2EB08(void)
{
    s16 cameraNo;
    void *data;
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = NULL;
    for (cameraNo = 0; cameraNo < 16; cameraNo++) {
        if ((Hu3DCamera[cameraNo].fov != -1.0f) && (lbl_1_bss_79F8[cameraNo] == -1)) {
            if (!anim) {
                data = HuDataSelHeapReadNum(0x750070, HU_MEMNUM_OVL, HEAP_MODEL);
                anim = HuSprAnimRead(data);
            }
            lbl_1_bss_79F8[cameraNo] = Hu3DParticleCreate(anim, 0x96);
            Hu3DModelLayerSet(lbl_1_bss_79F8[cameraNo], 4);
            Hu3DParticleHookSet(lbl_1_bss_79F8[cameraNo], fn_1_2ED2C);
            Hu3DModelCameraSet(lbl_1_bss_79F8[cameraNo], 1 << cameraNo);
            if (!lbl_1_bss_7A18) {
                lbl_1_bss_7A18 = HuMemDirectMallocNum(HEAP_HEAP, 0x20D0, HU_MEMNUM_OVL);
            }
            Hu3DParticleBlendModeSet(lbl_1_bss_79F8[cameraNo], 0);
            particleP = Hu3DData[lbl_1_bss_79F8[cameraNo]].hookData;
            particleP->emitCnt = 0;
            particleP->work = lbl_1_bss_7A18;
            particleP->count = 1;
            for (particleDataP = particleP->data, i = 0; i < particleP->maxCnt; i++, particleDataP++) {
                particleDataP->scale = 0.0f;
            }
        }
    }
}

void fn_1_2ED2C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *particleDataP;
    M562EffectParam *paramP;
    s16 i;
    s16 color;
    double scale;

    paramP = particleP->work;
    if (particleP->count == 0) {
        for (particleDataP = particleP->data, i = 0; i < particleP->maxCnt; i++, particleDataP++) {
            particleDataP->scale = 0.0f;
        }
    }
    for (particleDataP = particleP->data, i = 0; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->scale) {
            particleDataP->vel.x *= paramP[i].speedDecay.x;
            particleDataP->vel.y *= paramP[i].speedDecay.y;
            particleDataP->vel.z *= paramP[i].speedDecay.z;
            VECAdd(&particleDataP->vel, &particleDataP->pos, &particleDataP->pos);
            particleDataP->vel.y += paramP[i].accelY;

            color = particleDataP->color.r + (paramP[i].colorStep * (paramP[i].colorEnd.r - paramP[i].colorStart.r));
            if (color < 0) {
                color = 0;
            }
            else if (color > 255) {
                color = 255;
            }
            particleDataP->color.r = color;

            color = particleDataP->color.g + (paramP[i].colorStep * (paramP[i].colorEnd.g - paramP[i].colorStart.g));
            if (color < 0) {
                color = 0;
            }
            else if (color > 255) {
                color = 255;
            }
            particleDataP->color.g = color;

            color = particleDataP->color.b + (paramP[i].colorStep * (paramP[i].colorEnd.b - paramP[i].colorStart.b));
            if (color < 0) {
                color = 0;
            }
            else if (color > 255) {
                color = 255;
            }
            particleDataP->color.b = color;

            color = particleDataP->color.a + paramP[i].alphaStep;
            if (color < 1) {
                particleDataP->scale = 0.0f;
            }
            particleDataP->color.a = color;

            if (particleDataP->scale) {
                if (paramP[i].flags & 1) {
                    if ((particleDataP->time + i) & 1) {
                        scale = 1.0;
                    }
                    else {
                        scale = 0.5;
                    }
                    particleDataP->scale = particleDataP->scaleBase * scale;
                }
                else {
                    particleDataP->scale = particleDataP->scaleBase;
                }
                particleDataP->scaleBase += paramP[i].scaleDecay;
                if (particleDataP->scaleBase <= 0.01f) {
                    particleDataP->scale = 0.0f;
                }
            }
            particleDataP->time++;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

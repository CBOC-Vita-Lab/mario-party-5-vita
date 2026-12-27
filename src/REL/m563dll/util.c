#include "REL/m563dll.h"

#include "game/data.h"
#include "game/frand.h"
#include "game/memory.h"

// TODO(shared header): game/audio.h, game/hu3d.h and game/hsfex.h pull in math.h, whose inline
// sqrtf() would add rodata constants this unit does not have; declare what is needed here instead.
extern double sin(double x);
extern double fmod(double x, double y);
extern void Hu3D3Dto2D(Vec *src, s16 cameraBit, Vec *dst);
extern void Hu3DCameraPosSetV(int cameraBit, Vec *pos, Vec *up, Vec *target);
extern void Hu3DModelObjMtxGet(s16 modelId, const char *objName, Mtx mtx);
extern s16 Hu3DModelCreate(void *data);
extern s16 Hu3DModelLink(s16 modelId);
extern void HuAudSeqFadeOut(int musNo, s32 speed);

s32 fn_1_767C(float *x, float *y, float *z, s32 quad, s32 *idx);
void fn_1_7818(float *x, float *y, float *z, s32 quad);
s32 fn_1_79A8(s32 quad, s32 idx);
void fn_1_79C8(s32 quad, s32 idx, s32 val);
void fn_1_79E8(void);
void fn_1_7A4C(void);
void fn_1_7A70(u16 key, s16 val);
s16 fn_1_7AF8(s16 key);
void fn_1_7B9C(void);
s16 fn_1_7BF4(u32 dataNum);
void fn_1_7D08(float t, Vec *a, Vec *b, Vec *out);
void fn_1_7E64(Vec *pos, Vec *up, Vec *target);
s32 fn_1_7EF0(float t, Vec *up);
s32 fn_1_8224(float t, Vec *up);
float fn_1_8608(float a, float b, float t);
void fn_1_870C(s32 speed);
void fn_1_8778(s16 mdl, char *name, Vec *out);
s32 fn_1_87D0(s32 min, s32 max);
s32 fn_1_880C(Vec *a, Vec *b, float ra, float rb);
s32 fn_1_886C(Vec *pos, s32 min, s32 max);
s32 fn_1_8930(Vec *pos, s32 min, s32 max);

Vec lbl_1_data_358[2][30] = {
    {
        { -656.37f, 275.0f, -374.58f },
        { -611.32f, 275.0f, -269.54f },
        { -580.76f, 275.0f, -449.21f },
        { -410.12f, 275.0f, -438.82f },
        { -405.87f, 275.0f, -318.71f },
        { -299.85f, 275.0f, -423.99f },
        { -191.97f, 275.0f, -428.29f },
        { -496.53f, 275.0f, -378.35f },
        { -640.12f, 275.0f, -178.55f },
        { -505.99f, 275.0f, -267.83f },
        { -521.6f, 275.0f, -149.12f },
        { -599.5f, 275.0f, -59.4f },
        { -71.51f, 275.0f, -443.27f },
        { -115.31f, 225.0f, -247.72f },
        { -48.84f, 225.0f, -324.95f },
        { -2.1e+02f, 225.0f, -290.93f },
        { -272.56f, 175.0f, -158.9f },
        { -326.64f, 175.0f, -243.11f },
        { -329.66f, 125.0f, -50.17f },
        { -423.81f, 125.0f, -83.33f },
        { -215.25f, 75.0f, 18.77f },
        { -43.95f, 75.0f, -89.69f },
        { -159.76f, 75.0f, -99.5f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -645.03f, 225.0f, 124.54f },
        { -552.23f, 225.0f, 67.48f },
        { -553.21f, 175.0f, 333.57f },
        { -645.57f, 175.0f, 267.78f },
        { -37.07f, 158.09f, 289.81f },
        { -153.2f, 157.7f, 310.96f },
        { -262.04f, 156.17f, 271.3f },
        { -611.53f, 125.0f, 479.41f },
        { -510.2f, 125.0f, 467.18f },
        { -634.24f, 125.0f, 591.55f },
        { -632.27f, 125.0f, 705.62f },
        { -492.9f, 125.0f, 687.64f },
        { -495.52f, 125.0f, 577.2f },
        { -367.34f, 125.0f, 675.43f },
        { -375.27f, 125.0f, 540.36f },
        { -407.87f, 125.0f, 428.11f },
        { -439.37f, 125.0f, 295.02f },
        { -330.24f, 125.0f, 339.34f },
        { -9e+01f, 75.0f, 688.37f },
        { -206.75f, 75.0f, 701.42f },
        { -100.24f, 75.0f, 576.49f },
        { -217.41f, 75.0f, 592.6f },
        { -206.53f, 75.0f, 479.42f },
        { -431.31f, 75.0f, 99.33f },
        { -315.66f, 75.0f, 91.26f },
        { -148.88f, 75.0f, 105.1f },
        { -45.2f, 75.0f, 51.37f },
        { -84.73f, 75.0f, 456.83f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};

M563Node lbl_1_bss_7AC;
struct {
    Vec v;
    s32 pad;
} lbl_1_bss_79C;
Vec lbl_1_bss_790;
Vec lbl_1_bss_784;
Vec lbl_1_bss_778;
Vec lbl_1_bss_748[4];
Vec lbl_1_bss_718[4];
Vec lbl_1_bss_6E8[4];
Vec lbl_1_bss_6B8[4];
s32 lbl_1_bss_6AC[3];
s32 lbl_1_bss_6A8;
struct {
    M563ModelCache c[32];
    s32 pad;
} lbl_1_bss_5A4;
struct {
    s32 v[4][30];
    s32 pad;
} lbl_1_bss_3C0;

void fn_1_7A4C(void)
{
    lbl_1_bss_7AC.prev = 0;
    lbl_1_bss_7AC.next = 0;
}

void fn_1_7A70(u16 key, s16 val)
{
    M563Node *node;
    M563Node *list;
    M563Node *next;

    node = HuMemDirectMallocNum(HEAP_HEAP, 0xC, 0x10000000);
    node->key = key;
    node->val = val;
    list = &lbl_1_bss_7AC;
    next = list->next;
    list->next = node;
    if (NULL != next) {
        next->prev = node;
    }
    node->prev = list;
    node->next = next;
}

s16 fn_1_7AF8(s16 key)
{
    M563Node *node;
    M563Node *prev;
    M563Node *next;
    s16 val;

    node = lbl_1_bss_7AC.next;
    while (NULL != node) {
        if (key == node->key) {
            val = node->val;
            prev = node->prev;
            next = node->next;
            prev->next = next;
            if (NULL != next) {
                next->prev = prev;
            }
            HuMemDirectFree(node);
            return val;
        }
        node = node->next;
    }
    return -1;
}

void fn_1_7B9C(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_5A4.c[i].dataNum = 0;
        lbl_1_bss_5A4.c[i].mdlId = -1;
    }
}

s16 fn_1_7BF4(u32 dataNum)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_5A4.c[i].dataNum) {
            return Hu3DModelLink(lbl_1_bss_5A4.c[i].mdlId);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_5A4.c[i].dataNum == 0) {
            lbl_1_bss_5A4.c[i].dataNum = dataNum;
            lbl_1_bss_5A4.c[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
            return lbl_1_bss_5A4.c[i].mdlId;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
}

void fn_1_7D08(float t, Vec *a, Vec *b, Vec *out)
{
    float s;

    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(3.141592653589793 * (90.0f * t) / 180.0) * sin(3.141592653589793 * (90.0f * t) / 180.0);
    out->x = a->x + (s * (b->x - a->x));
    out->y = a->y + (s * (b->y - a->y));
    out->z = a->z + (s * (b->z - a->z));
}

void fn_1_7E64(Vec *pos, Vec *up, Vec *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_79C.v = *pos;
    lbl_1_bss_784 = *target;
}

s32 fn_1_7EF0(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float s1;
    float s2;
    float t1;
    float t2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    s1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
    pos.x = lbl_1_bss_79C.v.x + (s1 * (lbl_1_bss_790.x - lbl_1_bss_79C.v.x));
    pos.y = lbl_1_bss_79C.v.y + (s1 * (lbl_1_bss_790.y - lbl_1_bss_79C.v.y));
    pos.z = lbl_1_bss_79C.v.z + (s1 * (lbl_1_bss_790.z - lbl_1_bss_79C.v.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
    target.x = lbl_1_bss_784.x + (s2 * (lbl_1_bss_778.x - lbl_1_bss_784.x));
    target.y = lbl_1_bss_784.y + (s2 * (lbl_1_bss_778.y - lbl_1_bss_784.y));
    target.z = lbl_1_bss_784.z + (s2 * (lbl_1_bss_778.z - lbl_1_bss_784.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_6A8 = 1;
    return 0;
}

s32 fn_1_8224(float t, Vec *up)
{
    Vec pos;
    Vec target;
    float s1;
    float s2;
    float t1;
    float t2;
    int i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
            t1 = 1.0f;
        }
        s1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
        pos.x = lbl_1_bss_748[i].x + (s1 * (lbl_1_bss_718[i].x - lbl_1_bss_748[i].x));
        pos.y = lbl_1_bss_748[i].y + (s1 * (lbl_1_bss_718[i].y - lbl_1_bss_748[i].y));
        pos.z = lbl_1_bss_748[i].z + (s1 * (lbl_1_bss_718[i].z - lbl_1_bss_748[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        s2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
        target.x = lbl_1_bss_6E8[i].x + (s2 * (lbl_1_bss_6B8[i].x - lbl_1_bss_6E8[i].x));
        target.y = lbl_1_bss_6E8[i].y + (s2 * (lbl_1_bss_6B8[i].y - lbl_1_bss_6E8[i].y));
        target.z = lbl_1_bss_6E8[i].z + (s2 * (lbl_1_bss_6B8[i].z - lbl_1_bss_6E8[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_6A8 = 1;
    return 0;
}

float fn_1_8608(float a, float b, float t)
{
    float delta;
    float result;

    delta = fmod(b - a, 360.0);
    if (0.0f > delta) {
        delta += 360.0f;
    }
    if (180.0f < delta) {
        delta -= 360.0f;
    }
    result = fmod(a + (delta * t), 360.0);
    if (0.0f > result) {
        result += 360.0f;
    }
    return result;
}

void fn_1_870C(s32 speed)
{
    if (lbl_1_bss_6AC[0] >= 0) {
        if (speed < 0) {
            speed = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_6AC[0], speed);
    }
    lbl_1_bss_6AC[0] = -1;
}

void fn_1_8778(s16 mdl, char *name, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdl, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

s32 fn_1_87D0(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_880C(Vec *a, Vec *b, float ra, float rb)
{
    if (((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z)) < ((ra + rb) * (ra + rb))) {
        return 1;
    }
    return 0;
}

s32 fn_1_886C(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.x / 576.0f) * (float)(max - min));
    return ret;
}

s32 fn_1_8930(Vec *pos, s32 min, s32 max)
{
    Vec scr;
    s32 ret;

    Hu3D3Dto2D(pos, 1, &scr);
    ret = (float)min + ((scr.y / 480.0f) * (float)(max - min));
    return ret;
}

s32 fn_1_767C(float *x, float *y, float *z, s32 quad, s32 *idx)
{
    float sign;
    s32 col;
    u32 n;
    s32 isBonus;

    switch (quad) {
        case 0:
            col = 0;
            sign = 1.0f;
            break;
        case 1:
            col = 0;
            sign = -1.0f;
            break;
        case 2:
            col = 1;
            sign = 1.0f;
            break;
        case 3:
            col = 1;
            sign = -1.0f;
            break;
    }
    n = frandmod(29);
    *x = sign * lbl_1_data_358[col][n].x;
    if (lbl_1_data_358[col][n].y == 75.0f) {
        *y = 0.0f;
        isBonus = 1;
    } else {
        *y = lbl_1_data_358[col][n].y - 75.0f;
        isBonus = 0;
    }
    *z = lbl_1_data_358[col][n].z;
    *idx = n;
    return isBonus;
}

void fn_1_7818(float *x, float *y, float *z, s32 quad)
{
    float sign;
    s32 col;
    u32 n;
    s32 isBonus;

    switch (quad) {
        case 0:
            col = 0;
            sign = 1.0f;
            break;
        case 1:
            col = 0;
            sign = -1.0f;
            break;
        case 2:
            col = 1;
            sign = 1.0f;
            break;
        case 3:
            col = 1;
            sign = -1.0f;
            break;
    }
    n = frandmod(29);
    *x = sign * lbl_1_data_358[col][n].x;
    if (lbl_1_data_358[col][n].y == 75.0f) {
        *y = 0.0f;
        isBonus = 1;
    } else {
        *y = lbl_1_data_358[col][n].y - 75.0f;
        isBonus = 0;
    }
    *z = lbl_1_data_358[col][n].z;
}

s32 fn_1_79A8(s32 quad, s32 idx)
{
    return lbl_1_bss_3C0.v[quad][idx];
}

void fn_1_79C8(s32 quad, s32 idx, s32 val)
{
    lbl_1_bss_3C0.v[quad][idx] = val;
}

void fn_1_79E8(void)
{
    int j;
    int i;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 30; j++) {
            lbl_1_bss_3C0.v[i][j] = 0;
        }
    }
}


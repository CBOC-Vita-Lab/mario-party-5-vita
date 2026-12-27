// The original pillar.c did not pull in math.h (no sqrtf pool constants in its .rodata),
// so block it here and declare the two libm functions that are used.
#define _MATH_H
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"

#include "REL/m533dll.h"

#include "datadir_enum.h"

double sin(double);
double fmod(double, double);

void fn_1_6528(void);
void fn_1_6590(OMOBJ *obj);
void fn_1_6770(OMOBJ *obj, s32 camBit);
void fn_1_6984(OMOBJ *obj, Vec *pos, s32 type, f32 scale, u16 camBit);
void fn_1_6B18(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_6F54(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_7390(void);
void fn_1_73B4(u16 arg0, s16 arg1);
s16 fn_1_743C(s16 arg0);
void fn_1_74E0(void);
s16 fn_1_7538(u32 dataNum);
void fn_1_764C(f32 t, Vec *a, Vec *b, Vec *out);
void fn_1_77A8(Vec *pos, Vec *target, Vec *up);
s32 fn_1_7834(f32 t, Vec *target);
s32 fn_1_7B68(f32 t, Vec *target);
f32 fn_1_7F4C(f32 a, f32 b, f32 t);
void fn_1_8050(s32 time);
void fn_1_80BC(s16 mdlId, char *objName, Vec *out);
s32 fn_1_8114(s32 min, s32 max);
s32 fn_1_8150(Vec *a, Vec *b, f32 ra, f32 rb);
s32 fn_1_81B0(Vec *pos, s32 min, s32 max);
s32 fn_1_8274(Vec *pos, s32 min, s32 max);

Vec lbl_1_data_670[13] = {
    { -800.0f, -700.0f, 600.0f },
    { 1100.0f, -700.0f, 420.0f },
    { 2000.0f, -600.0f, -700.0f },
    { 2900.0f, -700.0f, 220.0f },
    { 3900.0f, -600.0f, 350.0f },
    { 5600.0f, -700.0f, -750.0f },
    { 6800.0f, -500.0f, 220.0f },
    { 7600.0f, -700.0f, -700.0f },
    { 8600.0f, -700.0f, 700.0f },
    { 10300.0f, -700.0f, -700.0f },
    { 12400.0f, -700.0f, -700.0f },
    { 14000.0f, -700.0f, 350.0f },
    { 0.0f, 0.0f, 0.0f },
};

M533Node lbl_1_bss_4E0;
s32 lbl_1_bss_4DC; // unreferenced (tail of the 0x10-byte symbol)
Vec lbl_1_bss_4D0;
Vec lbl_1_bss_4C4;
Vec lbl_1_bss_4B8;
Vec lbl_1_bss_4AC;
Vec lbl_1_bss_47C[4];
Vec lbl_1_bss_44C[4];
Vec lbl_1_bss_41C[4];
Vec lbl_1_bss_3EC[4];
s32 lbl_1_bss_3E4[2]; // unreferenced (tail of the 0xC-byte symbol)
s32 lbl_1_bss_3E0;
s32 lbl_1_bss_3DC;
s32 lbl_1_bss_3D8; // unreferenced (tail of the 0x104-byte symbol)
M533ModelCache lbl_1_bss_2D8[32];
s32 lbl_1_bss_2D4;
s32 lbl_1_bss_2D0; // unreferenced (tail of the 8-byte symbol)
void *lbl_1_bss_2CC;
ANIMDATA *lbl_1_bss_2C8;

// Library block (originally at the end of the text): placed first so the constant pool order matches.
#pragma dont_inline on
void fn_1_7390(void)
{
    lbl_1_bss_4E0.prev = NULL;
    lbl_1_bss_4E0.next = NULL;
}

void fn_1_73B4(u16 arg0, s16 arg1)
{
    M533Node *node;
    M533Node *head;
    M533Node *next;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M533Node), HU_MEMNUM_OVL);
    node->id = arg0;
    node->val = arg1;
    head = &lbl_1_bss_4E0;
    next = head->next;
    head->next = node;
    if (NULL != next) {
        next->prev = node;
    }
    node->prev = head;
    node->next = next;
}

s16 fn_1_743C(s16 arg0)
{
    M533Node *node;
    M533Node *prev;
    M533Node *next;
    s16 val;

    node = lbl_1_bss_4E0.next;
    while (NULL != node) {
        if (arg0 == node->id) {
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

void fn_1_74E0(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_2D8[i].dataNum = 0;
        lbl_1_bss_2D8[i].mdlId = -1;
    }
}

s16 fn_1_7538(u32 dataNum)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (dataNum == lbl_1_bss_2D8[i].dataNum) {
            return Hu3DModelLink(lbl_1_bss_2D8[i].mdlId);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_2D8[i].dataNum == 0) {
            lbl_1_bss_2D8[i].dataNum = dataNum;
            lbl_1_bss_2D8[i].mdlId = Hu3DModelCreateData(dataNum);
            return lbl_1_bss_2D8[i].mdlId;
        }
    }
    return Hu3DModelCreateData(dataNum);
}

void fn_1_764C(f32 t, Vec *a, Vec *b, Vec *out)
{
    f32 ease;

    if (1.0f < t) {
        t = 1.0f;
    }
    ease = sin(3.141592653589793 * (90.0f * t) / 180.0) * sin(3.141592653589793 * (90.0f * t) / 180.0);
    out->x = a->x + ease * (b->x - a->x);
    out->y = a->y + ease * (b->y - a->y);
    out->z = a->z + ease * (b->z - a->z);
}

void fn_1_77A8(Vec *pos, Vec *target, Vec *up)
{
    Hu3DCameraPosSetV(1, pos, target, up);
    lbl_1_bss_4D0 = *pos;
    lbl_1_bss_4B8 = *up;
}

s32 fn_1_7834(f32 t, Vec *target)
{
    Vec pos;
    Vec up;
    f32 ease1;
    f32 ease2;
    f32 t1;
    f32 t2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    ease1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
    pos.x = lbl_1_bss_4D0.x + ease1 * (lbl_1_bss_4C4.x - lbl_1_bss_4D0.x);
    pos.y = lbl_1_bss_4D0.y + ease1 * (lbl_1_bss_4C4.y - lbl_1_bss_4D0.y);
    pos.z = lbl_1_bss_4D0.z + ease1 * (lbl_1_bss_4C4.z - lbl_1_bss_4D0.z);
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    ease2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
    up.x = lbl_1_bss_4B8.x + ease2 * (lbl_1_bss_4AC.x - lbl_1_bss_4B8.x);
    up.y = lbl_1_bss_4B8.y + ease2 * (lbl_1_bss_4AC.y - lbl_1_bss_4B8.y);
    up.z = lbl_1_bss_4B8.z + ease2 * (lbl_1_bss_4AC.z - lbl_1_bss_4B8.z);
    Hu3DCameraPosSetV(1, &pos, target, &up);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_3DC = 1;
    return 0;
}

s32 fn_1_7B68(f32 t, Vec *target)
{
    Vec pos;
    Vec up;
    f32 ease1;
    f32 ease2;
    f32 t1;
    f32 t2;
    s32 i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
            t1 = 1.0f;
        }
        ease1 = sin(3.141592653589793 * (90.0f * t1) / 180.0) * sin(3.141592653589793 * (90.0f * t1) / 180.0);
        pos.x = lbl_1_bss_47C[i].x + ease1 * (lbl_1_bss_44C[i].x - lbl_1_bss_47C[i].x);
        pos.y = lbl_1_bss_47C[i].y + ease1 * (lbl_1_bss_44C[i].y - lbl_1_bss_47C[i].y);
        pos.z = lbl_1_bss_47C[i].z + ease1 * (lbl_1_bss_44C[i].z - lbl_1_bss_47C[i].z);
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        ease2 = sin(3.141592653589793 * (90.0f * t2) / 180.0) * sin(3.141592653589793 * (90.0f * t2) / 180.0);
        up.x = lbl_1_bss_41C[i].x + ease2 * (lbl_1_bss_3EC[i].x - lbl_1_bss_41C[i].x);
        up.y = lbl_1_bss_41C[i].y + ease2 * (lbl_1_bss_3EC[i].y - lbl_1_bss_41C[i].y);
        up.z = lbl_1_bss_41C[i].z + ease2 * (lbl_1_bss_3EC[i].z - lbl_1_bss_41C[i].z);
        Hu3DCameraPosSetV(1 << i, &pos, target, &up);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_3DC = 1;
    return 0;
}

f32 fn_1_7F4C(f32 a, f32 b, f32 t)
{
    f32 diff;
    f32 result;

    diff = fmod(b - a, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    result = fmod(a + diff * t, 360.0);
    if (0.0f > result) {
        result += 360.0f;
    }
    return result;
}

void fn_1_8050(s32 time)
{
    if (lbl_1_bss_3E0 >= 0) {
        if (time < 0) {
            time = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_3E0, time);
    }
    lbl_1_bss_3E0 = -1;
}

void fn_1_80BC(s16 mdlId, char *objName, Vec *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdlId, objName, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

s32 fn_1_8114(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

s32 fn_1_8150(Vec *a, Vec *b, f32 ra, f32 rb)
{
    if ((b->x - a->x) * (b->x - a->x) + (b->z - a->z) * (b->z - a->z) < (ra + rb) * (ra + rb)) {
        return 1;
    }
    return 0;
}

s32 fn_1_81B0(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 result;

    Hu3D3Dto2D(pos, 1, &screen);
    result = min + (screen.x / 576.0f) * (max - min);
    return result;
}

s32 fn_1_8274(Vec *pos, s32 min, s32 max)
{
    Vec screen;
    s32 result;

    Hu3D3Dto2D(pos, 1, &screen);
    result = min + (screen.y / 480.0f) * (max - min);
    return result;
}
#pragma dont_inline reset

void fn_1_6528(void)
{
    lbl_1_bss_2CC = HuDataSelHeapReadNum(DATANUM(DATA_m533, 0xF), HU_MEMNUM_OVL, HEAP_MODEL);
    lbl_1_bss_2C8 = HuSprAnimRead(lbl_1_bss_2CC);
    lbl_1_bss_2D4 = 0;
}

void fn_1_6590(OMOBJ *obj)
{
    Vec pos;
    f32 scale;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (lbl_1_data_670[lbl_1_bss_2D4].x == 0.0f && lbl_1_data_670[lbl_1_bss_2D4].y == 0.0f && lbl_1_data_670[lbl_1_bss_2D4].z == 0.0f) {
            OSReport("******* No entry PillarPoint *********\n");
            return;
        }
        pos.x = lbl_1_data_670[lbl_1_bss_2D4].x;
        pos.y = 300.0f + lbl_1_data_670[lbl_1_bss_2D4].y;
        pos.z = lbl_1_data_670[lbl_1_bss_2D4].z;
        if (pos.z < 0.0f) {
            scale = 15.0f;
        } else {
            scale = 25.0f;
        }
        fn_1_6984(obj, &pos, 0, scale, 3);
        lbl_1_bss_2D4++;
    }
}

void fn_1_6770(OMOBJ *obj, s32 camBit)
{
    Vec pos;

    pos.x = 11400.0f;
    pos.y = -400.0f;
    pos.z = -600.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
    pos.x = 11500.0f;
    pos.y = -400.0f;
    pos.z = -600.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
    pos.x = 11600.0f;
    pos.y = -400.0f;
    pos.z = -600.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
    pos.x = 11400.0f;
    pos.y = -400.0f;
    pos.z = 1000.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
    pos.x = 11500.0f;
    pos.y = -400.0f;
    pos.z = 1000.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
    pos.x = 11600.0f;
    pos.y = -400.0f;
    pos.z = 1000.0f;
    fn_1_6984(obj, &pos, 1, 50.0f, camBit);
}

void fn_1_6984(OMOBJ *obj, Vec *pos, s32 type, f32 scale, u16 camBit)
{
    if (type == 0) {
        *obj->mdlId = Hu3DParticleCreate(lbl_1_bss_2C8, 50);
    } else {
        *obj->mdlId = Hu3DParticleCreate(lbl_1_bss_2C8, 100);
    }
    Hu3DModelCameraSet(*obj->mdlId, camBit);
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelPosSet(*obj->mdlId, pos->x, pos->y, pos->z);
    Hu3DModelLayerSet(*obj->mdlId, 5);
    if (type == 0) {
        Hu3DParticleHookSet(*obj->mdlId, fn_1_6B18);
    } else {
        Hu3DParticleHookSet(*obj->mdlId, fn_1_6F54);
    }
    Hu3DParticleBlendModeSet(*obj->mdlId, 0);
    Hu3DParticleColSet(*obj->mdlId, 0xFF, 0xFF, 0xFF);
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(*obj->mdlId, 1);
}

void fn_1_6B18(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 j;

    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->color.a = 0;
            data->scale = 0.0f;
        }
        particleP->dataCnt = 0;
    }
    if (particleP->dataCnt == 0) {
        for (i = 0; i < 2; i++) {
            data = particleP->data;
            for (j = 0; j < particleP->maxCnt; j++, data++) {
                if (data->color.a == 0) {
                    break;
                }
            }
            if (j != particleP->maxCnt) {
                data->vel.x = -50.0f + 0.3921569f * (f32)(frand() & 0xFF);
                data->vel.y = 0.058823533f * (f32)(frand() & 0xFF);
                data->accel.x = 0.3529412f * (f32)(frand() & 0xFF);
                data->accel.y = 5.0f + 0.098039225f * (f32)(frand() & 0xFF);
                data->accel.z = 8.0f + (f32)(frand() % 10);
                data->pos.z = -5.0f + 0.043137256f * (f32)(frand() & 0xFF);
                data->pos.y = -5.0f + (f32)(frand() % 31);
                data->scale = 35.0f + data->vel.y;
                data->color.a = 0xFF;
                data->vel.y = 5.0 + 0.2 * data->vel.y;
                particleP->dataCnt = (frand() % 10) + 10;
            }
        }
    } else {
        particleP->dataCnt--;
    }
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->color.a != 0) {
            data->pos.x = data->vel.x + data->accel.z * sin(3.141592653589793 * data->accel.x / 180.0);
            data->accel.x += data->accel.y;
            if (data->accel.x >= 360.0f) {
                data->accel.x -= 360.0f;
            }
            data->pos.y += data->vel.y;
            data->color.a--;
        }
    }
}

void fn_1_6F54(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 j;

    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->color.a = 0;
            data->scale = 0.0f;
        }
        particleP->dataCnt = 0;
    }
    if (particleP->dataCnt == 0) {
        for (i = 0; i < 5; i++) {
            data = particleP->data;
            for (j = 0; j < particleP->maxCnt; j++, data++) {
                if (data->color.a == 0) {
                    break;
                }
            }
            if (j != particleP->maxCnt) {
                data->vel.x = -50.0f + 0.3921569f * (f32)(frand() & 0xFF);
                data->vel.y = 0.058823533f * (f32)(frand() & 0xFF);
                data->accel.x = 0.3529412f * (f32)(frand() & 0xFF);
                data->accel.y = 10.0f + 0.098039225f * (f32)(frand() & 0xFF);
                data->accel.z = 8.0f + (f32)(frand() % 10);
                data->pos.z = -5.0f + 0.043137256f * (f32)(frand() & 0xFF);
                data->pos.y = -5.0f + (f32)(frand() % 31);
                data->scale = 45.0f + data->vel.y;
                data->color.a = 0xFF;
                data->vel.y = 15.0 + 0.2 * data->vel.y;
                particleP->dataCnt = (frand() % 10) + 10;
            }
        }
    } else {
        particleP->dataCnt--;
    }
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->color.a != 0) {
            data->pos.x = data->vel.x + data->accel.z * sin(3.141592653589793 * data->accel.x / 180.0);
            data->accel.x += data->accel.y;
            if (data->accel.x >= 360.0f) {
                data->accel.x -= 360.0f;
            }
            data->pos.y += data->vel.y;
            data->color.a--;
        }
    }
}

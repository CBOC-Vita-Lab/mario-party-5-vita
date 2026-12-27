#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"

s16 lbl_1_bss_50;
s16 lbl_1_bss_52;

void fn_1_6314(OMOBJMAN *objman);
void fn_1_6338(void);
void fn_1_633C(void);
void fn_1_6458(HuVecF *pos);
void fn_1_64EC(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_681C(void);
void fn_1_6938(HuVecF *pos, HuVecF *accel);
void fn_1_69E4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);

void fn_1_6314(OMOBJMAN *objman)
{
    fn_1_633C();
    fn_1_681C();
}

void fn_1_6338(void) { }

// NONMATCHING: register allocation (id/data swapped in r30/r31)
void fn_1_633C(void)
{
    ANIMDATA *anim;
    s32 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *data;
    s16 id;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x5C000C, 0x10000000, HEAP_MODEL));
    id = Hu3DParticleCreate(anim, 0x80);
    lbl_1_bss_52 = id;
    particleP = Hu3DData[id].hookData;
    Hu3DParticleColSet(id, 0xDA, 0xCB, 0x9E);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_64EC);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_6458(HuVecF *pos)
{
    s32 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *data;

    particleP = Hu3DData[lbl_1_bss_52].hookData;
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            return;
        }
    }
}

void fn_1_64EC(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->accel.x = 0.8 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
                data->accel.y = 0.1 + (0.2 * (1.52587890625e-05 * (f32)(s32)(u16)frand()));
                data->accel.z = 0.8 * (3.0517578125e-05 * (f32)((u16)frand() - 0x8000));
                data->scale = 10.0 + (40.0 * (1.52587890625e-05 * (f32)(s32)(u16)frand()));
                data->zRot = 0.0f;
                data->color.a = 0xB4;
            case 1:
                data->scale += 8.0f;
                data->zRot += 0.008726646192371845;
                data->color.a -= 2;
                if (data->pos.y < -200.0 || data->scale <= 0.0f || data->color.a > 0xF0) {
                    data->time = -1;
                    data->scale = 0.0f;
                }
                else {
                    data->pos.x += data->accel.x;
                    data->pos.y += data->accel.y;
                    data->pos.z += data->accel.z;
                    data->accel.x *= 0.9;
                    data->accel.y -= 0.05;
                    data->accel.z *= 0.9;
                }
                break;
        }
    }
}

// NONMATCHING: register allocation (id/data swapped in r30/r31)
void fn_1_681C(void)
{
    ANIMDATA *anim;
    s32 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *data;
    s16 id;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x5C000D, 0x10000000, HEAP_MODEL));
    id = Hu3DParticleCreate(anim, 0x200);
    lbl_1_bss_50 = id;
    particleP = Hu3DData[id].hookData;
    Hu3DParticleColSet(id, 0xDA, 0xCB, 0x9E);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_69E4);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_6938(HuVecF *pos, HuVecF *accel)
{
    s32 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *data;

    particleP = Hu3DData[lbl_1_bss_50].hookData;
    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *accel;
            return;
        }
    }
}

void fn_1_69E4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 5.0 + (5.0 * (1.52587890625e-05 * (f32)(s32)(u16)frand()));
                data->zRot = 0.0f;
                data->color.a = 0x32;
            case 1:
                data->scale += 0.1;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a > 0xF0) {
                    data->time = -1;
                    data->scale = 0.0f;
                }
                else {
                    data->pos.x += data->accel.x;
                    data->pos.y += data->accel.y;
                    data->pos.z += data->accel.z;
                    data->accel.x *= 0.88;
                    data->accel.y -= 0.15;
                    data->accel.z *= 0.88;
                }
                break;
        }
    }
}

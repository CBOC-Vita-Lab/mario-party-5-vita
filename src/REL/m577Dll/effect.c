#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "REL/m577Dll.h"



void fn_1_B730(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);

void fn_1_B5D4(M577EffectWork *work, u16 camera, HuVecF *pos)
{
    ANIMDATA *anim;
    s16 id;
    HU3DPARTICLEDATA *data;
    s32 i;
    s32 maxCnt;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x84001F, 0x10000000, HEAP_MODEL));
    id = Hu3DParticleCreate(anim, 0x1F);
    Hu3DModelLayerSet(id, 4);
    Hu3DParticleHookSet(id, fn_1_B730);
    Hu3DModelCameraSet(id, camera);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleColSet(id, 0xFF, 0xFF, 0xFF);
    Hu3DParticleScaleSet(id, 0.0f);
    work->modelId = id;
    work->anim = anim;
    work->particleP = Hu3DData[id].hookData;
    work->particleP->emitCnt = 0;
    work->particleP->work = work;
    data = work->particleP->data;
    maxCnt = work->particleP->maxCnt;
    for (i = 0; i < maxCnt; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
    work->pos = pos;
}

void fn_1_B71C() { }

void fn_1_B720(M577EffectWork *work, s32 emitCnt)
{
    work->particleP->emitCnt = emitCnt;
}

void fn_1_B730(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;
    float t;
    float a;
    s8 tmp;
    s32 maxCnt;
    M577EffectWork *work;

    if (particleP->emitCnt != 0) {
        data = particleP->data;
        maxCnt = particleP->maxCnt;
        for (i = 0; i < maxCnt; i++, data++) {
            if (data->parManId == 0) {
                work = particleP->work;
                data->parManId = 1;
                data->pos = *work->pos;
                data->pos.x += 100.0f * (((float)(s32)frandmod(10001) / 10000.0f) - 0.5f);
                data->pos.y += 30.0f;
                data->pos.z -= 3.0f;
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->color.a = 0xFF;
                break;
            }
        }
    }
    data = particleP->data;
    maxCnt = particleP->maxCnt;
    for (i = 0; i < maxCnt; i++, data++) {
        if (data->parManId != 0) {
            data->time++;
            t = (float)data->time / 30.0f;
            data->scale = 150.0f * t;
            data->pos.z += 6.0f;
            a = 255.0f * (1.0f - t);
            tmp = (s8)a;
            data->color.a = a;
            if (data->time == 30) {
                data->scale = 0.0f;
                data->time = 0;
                data->parManId = 0;
            }
        }
    }
}

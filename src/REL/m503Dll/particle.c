#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m503Dll.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
extern void PortGXVertexBytes(const void *src, u32 n);
static u32 beF32(float v)
{
    u32 w;
    memcpy(&w, &v, 4);
    return __builtin_bswap32(w);
}
static int puffIdle(const HU3DMODEL *modelP);
#endif

#define RAND16() ((s32)(frand() & 0xFFFF))

// hookData of the puff drawing model (0x1A0 bytes)
typedef struct M503PuffWork_s {
    M503_PUFF *puff[0x28]; //0x00
    float sinTbl[0x20]; //0xA0
    float cosTbl[0x20]; //0x120
} M503_PUFF_WORK;

void fn_1_C59C(void);
void fn_1_C6A4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_C9FC(void);
void fn_1_CB48(HU3DMODEL *modelP, Mtx *mtx);

static s16 lbl_1_bss_C0;
static s16 lbl_1_bss_C2;

void fn_1_C574(HUPROCESS *process)
{
    fn_1_C59C();
    fn_1_C9FC();
}

void fn_1_C598(void)
{
}

void fn_1_C59C(void)
{
    s32 i;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    ANIMDATA *anim;
    HU3DMODELID mdlId;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3D0027, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 0x80);
    lbl_1_bss_C2 = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_C6A4);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_C6A4); // writes its own particles only
#endif
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_C6A4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->accel.x = 0.8 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->accel.y = 5.0 + (0.5 * (1.52587890625e-05 * (float)RAND16()));
                data->accel.z = 0.8 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->scale = 200.0 + (40.0 * (1.52587890625e-05 * (float)RAND16()));
                data->zRot = 360.0 * (1.52587890625e-05 * (float)RAND16());
                data->color.a = 0xB4;
            case 1:
                data->scale += 10.0f;
                data->color.a -= 2;
                if (data->pos.y < -14000.0 || data->scale <= 0.0f || data->color.a > 0xF0) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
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

void fn_1_C9FC(void)
{
    HU3DMODEL *model;
    M503_PUFF_WORK *work;
    float angle;
    s32 i;

    lbl_1_bss_C0 = Hu3DHookFuncCreate(fn_1_CB48);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_CB48); // draws only
    Hu3DHookIdleSet((const void *)fn_1_CB48, puffIdle);
#endif
    Hu3DModelLayerSet(lbl_1_bss_C0, 6);
    model = &Hu3DData[lbl_1_bss_C0];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_PUFF_WORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M503_PUFF_WORK));
    for (i = 0, angle = 0.0f; i < 0x20; i++, angle += 11.0f) {
        work->sinTbl[i] = HuSin(angle);
        work->cosTbl[i] = HuCos(angle);
    }
}

#ifdef TARGET_PC
static int puffIdle(const HU3DMODEL *modelP)
{
    const M503_PUFF_WORK *work = modelP->hookData;
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (work->puff[i] != NULL && work->puff[i]->active != 0) {
            return 0;
        }
    }
    return 1;
}
#endif

void fn_1_CB48(HU3DMODEL *modelP, Mtx *mtx)
{
    M503_PUFF_WORK *work;
    M503_PUFF *puff;
    float *sinTbl;
    float *cosTbl;
    float size;
    HuVecF pos;
    Mtx m;
    s32 i;
    s32 k;

    work = modelP->hookData;
    sinTbl = work->sinTbl;
    cosTbl = work->cosTbl;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 0x28; i++) {
        puff = work->puff[i];
        if (puff != NULL && puff->active != 0) {
            size = puff->size;
            PSVECAdd(puff->pos, puff->offset, &pos);
            PSMTXIdentity(m);
            PSMTXTrans(m, pos.x, pos.y, pos.z);
            PSMTXConcat(*mtx, m, m);
            GXLoadPosMtxImm(m, 0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 0x22);
#ifdef TARGET_PC
            { // the same bytes as the calls below, in one go
                u32 v[0x22][4];
                v[0][0] = v[0][1] = v[0][2] = 0;
                v[0][3] = __builtin_bswap32(0x000000A0);
                for (k = 0; k < 0x21; k++) {
                    v[k + 1][0] = beF32(size * sinTbl[k & 0x1F]);
                    v[k + 1][1] = 0;
                    v[k + 1][2] = beF32(size * cosTbl[k & 0x1F]);
                    v[k + 1][3] = __builtin_bswap32(0x00000010);
                }
                PortGXVertexBytes(v, sizeof(v));
                continue;
            }
#endif
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x000000A0);
            for (k = 0; k < 0x20; k++) {
                GXPosition3f32(size * sinTbl[k], 0.0f, size * cosTbl[k]);
                GXColor1u32(0x00000010);
            }
            GXPosition3f32(sinTbl[0] * size, 0.0f, cosTbl[0] * size);
            GXColor1u32(0x00000010);
        }
    }
}

void fn_1_CE1C(HuVecF *pos)
{
    HU3DPARTICLE *particle = Hu3DData[lbl_1_bss_C2].hookData;
    HU3DPARTICLEDATA *data = particle->data;
    s32 i;

    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            return;
        }
    }
}

void fn_1_CEB0(HuVecF *pos)
{
    HU3DPARTICLE *particle = Hu3DData[lbl_1_bss_C2].hookData;
    HU3DPARTICLEDATA *data = particle->data;
    s32 i;

    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 1;
            data->pos = *pos;
            data->accel.x = 0.6 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
            data->accel.y = 2.0 + (0.5 * (1.52587890625e-05 * (float)RAND16()));
            data->accel.z = 0.6 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
            data->scale = 300.0 + (40.0 * (1.52587890625e-05 * (float)RAND16()));
            data->zRot = 360.0 * (1.52587890625e-05 * (float)RAND16());
            data->color.a = 0xA0;
            return;
        }
    }
}

void fn_1_D134(M503_PUFF *puff)
{
    HU3DMODEL *model = &Hu3DData[lbl_1_bss_C0];
    M503_PUFF_WORK *work = model->hookData;
    M503_PUFF **slot = work->puff;
    s32 i;

    for (i = 0; i < 0x28; i++, slot++) {
        if (*slot == NULL) {
            *slot = puff;
            return;
        }
    }
}

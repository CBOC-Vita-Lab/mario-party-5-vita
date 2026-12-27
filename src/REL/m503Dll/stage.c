#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "math.h"
#include "humath.h"
#ifdef TARGET_PC
#include "port/skip_draw.h"
#endif

#ifdef TARGET_PC
// ENDIAN: GXColor as the packed 0xRRGGBBAA word GXColor1u32 expects
#define M503_COLOR_U32(c) ((((u32)(c).r) << 24) | (((u32)(c).g) << 16) | (((u32)(c).b) << 8) | ((u32)(c).a))
#endif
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
static int waterIdle(const HU3DMODEL *modelP)
{
    return 0; // always there; as it only draws, undrawn steps leave it out
}
#endif

#define RAND16() ((s32)(frand() & 0xFFFF))

#define M503_WATER_GRID 40

typedef struct M503StageCollider_s {
    HuVecF pos; //0x00
    float radius; //0x0C
    s32 inside; //0x10
} M503_STAGE_COLLIDER;

typedef struct M503StageWork_s {
    M503_ACTOR actor[5]; //0x00
} M503_STAGE_WORK;

typedef struct M503WaterVtx_s {
    float y; //0x00
    float baseY; //0x04
    float add; //0x08
    GXColor color; //0x0C
} M503_WATER_VTX;

// hookData of the water surface drawing model (0x66B4 bytes)
typedef struct M503WaterWork_s {
    ANIMDATA *anim; //0x00
    HuVecF pos; //0x04
    float cosTbl[13][13]; //0x10
    M503_WATER_VTX vtx[M503_WATER_GRID][M503_WATER_GRID]; //0x2B4
} M503_WATER_WORK;

void fn_1_A790(OMOBJ *obj);
void fn_1_A928(OMOBJ *obj);
void fn_1_AA0C(OMOBJ *obj);
void fn_1_AD34(OMOBJ *obj);
void fn_1_AE8C(OMOBJ *obj);
void fn_1_AF20(s32 type, s32 flag);
void fn_1_B278(HU3DMODEL *model, float amp);
void fn_1_B888(OMOBJ *obj);
void fn_1_B9D0(s16 mdlId);
void fn_1_BA9C(HU3DMODEL *modelP, Mtx *mtx);

static M503_STAGE_COLLIDER lbl_1_data_520[5] = {
    { { -470.0f, 0.0f, -425.0f }, 250.0f, 0 },
    { { 470.0f, 0.0f, -425.0f }, 250.0f, 0 },
    { { 470.0f, 0.0f, 500.0f }, 300.0f, 0 },
    { { -470.0f, 0.0f, 500.0f }, 300.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, 450.0f, 1 },
};

static HuVecF lbl_1_data_584[7] = {
    { 3047.0f, -13048.0f, -6562.0f },
    { 3277.0f, -13048.0f, -6402.0f },
    { 3578.0f, -13048.0f, -6650.0f },
    { 3748.0f, -13048.0f, -6505.0f },
    { 4066.0f, -13048.0f, -6593.0f },
    { 2849.0f, -13048.0f, -6445.0f },
    { 2660.0f, -13048.0f, -6633.0f },
};

static HuVecF lbl_1_data_5D8[7] = {
    { -3731.0f, -13048.0f, -6562.0f },
    { -3465.0f, -13048.0f, -6402.0f },
    { -3130.0f, -13048.0f, -6650.0f },
    { -2923.0f, -13048.0f, -6505.0f },
    { -2651.0f, -13048.0f, -6593.0f },
    { -3946.0f, -13048.0f, -6445.0f },
    { -4129.0f, -13048.0f, -6633.0f },
};

static s8 lbl_1_data_62C[16] = { 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 4, 0, 1, 0, 1 };

static OMOBJ *lbl_1_bss_B8;

void fn_1_A6FC(HUPROCESS *volatile process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x14, 0xB, 0, -1, fn_1_A790);
    lbl_1_bss_B8 = obj;
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_STAGE_WORK), HU_MEMNUM_OVL);
    obj->data = data;
    memset(data, 0, sizeof(M503_STAGE_WORK));
    obj->work[0] = 0;
}

void fn_1_A78C(void)
{
}

void fn_1_A790(OMOBJ *obj)
{
    M503_STAGE_WORK *work = obj->data;
    M503_ACTOR *actor;
    M503_STAGE_COLLIDER *collider;
    s16 mdl;
    s32 i;

    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3D0000, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3D0001, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelLayerSet(mdl, 5);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3D0002, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    Hu3DModelLayerSet(mdl, 4);
    fn_1_AA0C(obj);
    mdl = Hu3DHookFuncCreate(fn_1_BA9C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_BA9C); // draws only
    Hu3DHookIdleSet((const void *)fn_1_BA9C, waterIdle);
#endif
    obj->mdlId[10] = mdl;
    Hu3DModelLayerSet(mdl, 1);
    fn_1_B9D0(mdl);
    actor = work->actor;
    collider = lbl_1_data_520;
    for (i = 0; i < 5; i++, actor++, collider++) {
        actor->flags = 1;
        actor->unk4 = 2;
        actor->unk8 = i;
        actor->disabled = 0;
        actor->cbArg = obj;
        actor->callback = NULL;
        actor->pos = &collider->pos;
        actor->radius = collider->radius;
        actor->inside = collider->inside;
        fn_1_DFA8(actor);
    }
    obj->objFunc = fn_1_A928;
}

void fn_1_A928(OMOBJ *obj)
{
    s16 mdl;

    fn_1_AD34(obj);
    fn_1_AE8C(obj);
    fn_1_B888(obj);
    mdl = obj->mdlId[0];
    if (Hu3DMotionEndCheck(mdl)) {
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DMotionStartEndSet(mdl, 241.0f, Hu3DMotionMaxTimeGet(mdl));
    }
    mdl = obj->mdlId[1];
    if (Hu3DMotionEndCheck(mdl)) {
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DMotionStartEndSet(mdl, 241.0f, Hu3DMotionMaxTimeGet(mdl));
    }
    obj->work[0]++;
}

void fn_1_AA0C(OMOBJ *obj)
{
    s32 i;
    s16 mdl;
    s16 firstMdl;
    HuVecF dir;
    HuVecF rot;
    float maxTime;

    for (i = 0; i < 7; i++) {
        if (i == 0) {
            firstMdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x3D0003, HU_MEMNUM_OVL, HEAP_MODEL));
            mdl = firstMdl;
        } else {
            mdl = Hu3DModelLink(firstMdl);
        }
        obj->mdlId[i + 3] = mdl;
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelLayerSet(mdl, 2);
        dir.x = lbl_1_data_5D8[i].x - lbl_1_data_584[i].x;
        dir.y = lbl_1_data_5D8[i].y - lbl_1_data_584[i].y;
        dir.z = lbl_1_data_5D8[i].z - lbl_1_data_584[i].z;
        rot.x = 57.29578f * atan2(-dir.y, HuMagXZVecF(&dir));
        rot.y = 90.0 + (57.29578f * atan2(dir.x, dir.z));
        rot.z = 0.0f;
        Hu3DModelRotSetV(mdl, &rot);
        maxTime = Hu3DMotionMaxTimeGet(mdl);
        Hu3DMotionTimeSet(mdl, 1.52587890625e-05 * (float)RAND16() * maxTime);
    }
}

void fn_1_AD34(OMOBJ *obj)
{
    s32 time = obj->work[0];
    HuVecF *from;
    HuVecF *to;
    HuVecF pos;
    float t;
    s16 mdl;
    s32 i;

    if (time <= 400) {
        if (time == 400) {
            for (i = 0; i < 7; i++) {
                mdl = obj->mdlId[i + 3];
                Hu3DModelAttrSet(mdl, 1);
            }
            return;
        }
        t = (float)time / 400.0f;
        from = lbl_1_data_584;
        to = lbl_1_data_5D8;
        for (i = 0; i < 7; i++, from++, to++) {
            mdl = obj->mdlId[i + 3];
            pos.x = from->x + (t * (to->x - from->x));
            pos.y = from->y + (t * (to->y - from->y));
            pos.z = from->z + (t * (to->z - from->z));
            Hu3DModelPosSetV(mdl, &pos);
        }
    }
}

void fn_1_AE8C(OMOBJ *obj)
{
    s32 i;

    if (obj->work[0] < 2) {
        for (i = 0; i < 16; i++) {
            fn_1_AF20(lbl_1_data_62C[i & 0xF], 0);
        }
    }
    fn_1_AF20(lbl_1_data_62C[obj->work[0] & 0xF], 1);
}

void fn_1_AF20(s32 type, s32 flag)
{
    HuVecF pos;
    float v;

    switch (type) {
        case 0:
            pos.x = -2010.0000000000002 + (3410.0 * (1.52587890625e-05 * (float)RAND16()));
            pos.z = -7800.0f;
            break;
        case 1:
            v = 1131.0 * (1.52587890625e-05 * (float)RAND16());
            pos.x = 4213.0 + v;
            if (v != 0.0f) {
                v = 100.0 * (2.0 * (v / 1131.0));
            }
            pos.z = -7990.000000000001 + v;
            break;
        case 2:
            pos.x = 1630.0f;
            pos.z = -7500.0 + (50.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)));
            break;
        case 3:
            pos.x = -3105.0 + (50.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)));
            pos.z = -7160.0f;
            break;
        case 4:
            pos.x = -4530.0f;
            pos.z = -7045.0 + (50.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)));
            break;
    }
    if (flag == 0) {
        pos.y = -13800.0f;
        fn_1_CEB0(&pos);
        return;
    }
    pos.y = -14000.0f;
    fn_1_CE1C(&pos);
}

void fn_1_B278(HU3DMODEL *model, float amp)
{
    M503_WATER_WORK *work = model->hookData;
    M503_WATER_VTX *vtx;
    float h;
    float maxDist;
    float fx;
    float fz;
    float ratio;
    s32 x;
    s32 y;

    maxDist = sqrtf(720000.0);
    for (y = 0; y < M503_WATER_GRID; y++) {
        for (x = 0; x < M503_WATER_GRID; x++) {
            vtx = &work->vtx[y][x];
            fx = -585.0 + (30.0 * x);
            fz = -585.0 + (30.0 * y);
            ratio = HuMagPoint2D(fx, fz) / maxDist;
            if (ratio > 1.0) {
                ratio = 1.0f;
            }
            h = amp * -cos(1.5707963267948966 * ratio);
            vtx->y = vtx->baseY = h;
            vtx->add = 0.0f;
            *(u32 *)&vtx->color = -1; // ENDIAN: all bytes 0xFF
        }
    }
    maxDist = 200.0f;
    for (y = 0; y < 13; y++) {
        for (x = 0; x < 13; x++) {
            fx = -185.0 + (30.0 * x);
            fz = -185.0 + (30.0 * y);
            ratio = HuMagPoint2D(fx, fz) / maxDist;
            if (ratio > 1.0) {
                ratio = 1.0f;
            }
            h = cos(1.5707963267948966 * ratio);
            work->cosTbl[y][x] = h;
        }
    }
}

void fn_1_B888(OMOBJ *obj)
{
    s16 mdl;
    M503_WATER_WORK *work;
    HU3DMODEL *model;
    M503_WATER_VTX *vtx;
    GXColor *color;
    float base;
    float add;
    s32 c;
    s32 x;
    s32 y;

    mdl = obj->mdlId[10];
    model = &Hu3DData[mdl];
    work = model->hookData;
    for (y = 0; y < M503_WATER_GRID; y++) {
        for (x = 0; x < M503_WATER_GRID; x++) {
            vtx = &work->vtx[y][x];
            color = &vtx->color;
            base = vtx->baseY;
            add = vtx->add;
#ifdef TARGET_PC
            if (add == 0.0f) { // most of the grid: the same result as below without the division
                if (vtx->y != base) {
                    vtx->y = vtx->y + (0.1 * (base - vtx->y));
                }
                color->r = color->g = color->b = color->a = 0xFF;
                continue;
            }
#endif
            vtx->y = vtx->y + (0.1 * ((base + add) - vtx->y));
            vtx->add = 0.0f;
            c = (s32)(add / 0.3) + 0xFF;
            if (c > 0xFF) {
                c = 0xFF;
            }
            if (c < 0xC8) {
                c = 0xC8;
            }
            color->r = c;
            color->g = c;
            color->b = c;
            color->a = 0xFF;
        }
    }
}

void fn_1_B9D0(s16 volatile mdlId)
{
    HU3DMODEL *model;
    M503_WATER_WORK *work;

    model = &Hu3DData[mdlId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_WATER_WORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M503_WATER_WORK));
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3D0026, HU_MEMNUM_OVL, HEAP_MODEL));
    work->pos.x = 0.0f;
    work->pos.y = 0.0f;
    work->pos.z = 0.0f;
    fn_1_B278(model, 100.0f);
}

void fn_1_BA9C(HU3DMODEL *modelP, Mtx *mtx)
{
    M503_WATER_WORK *work;
    M503_WATER_VTX *vtx;
    Mtx m;
    float fx;
    float fz;
    float u;
    float v;
    s32 x;
    s32 y;

    work = modelP->hookData;
    HuSprTexLoad(work->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    PSMTXIdentity(m);
    PSMTXTrans(m, work->pos.x, work->pos.y, work->pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
#ifdef TARGET_PC
    /* port: a strip for each row instead of 39 single quads: the same triangles (same diagonal), half the vertices, 39 primitives instead
     * of 1521.  MP5_MG_CUTS=0: as the game does it */
    static int cuts = -1;
    if (cuts < 0) {
        cuts = PortCfgInt("MP5_MG_CUTS", 1);
    }
    if (cuts) {
        u32 row[M503_WATER_GRID * 2][6]; // a row's bytes as the calls GXPosition3f32, GXColor1u32, GXTexCoord2f32 write them
        for (x = 0; x < M503_WATER_GRID; x++) {
            row[x * 2][0] = row[x * 2 + 1][0] = beF32(-585.0f + (30.0f * x));
            row[x * 2][4] = row[x * 2 + 1][4] = beF32(0.02564102564102564f * x);
        }
        for (y = 0; y < M503_WATER_GRID - 1; y++) {
            const float zf = -585.0f + (30.0f * y);
            const u32 z0 = beF32(zf), z1 = beF32(zf + 30.0f);
            const u32 v0 = beF32(0.02564102564102564f * y), v1 = beF32(0.02564102564102564f * (y + 1));
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, M503_WATER_GRID * 2);
            for (x = 0; x < M503_WATER_GRID; x++) {
                u32 *out = row[x * 2];
                vtx = &work->vtx[y + 1][x];
                out[1] = beF32(vtx->y);
                out[2] = z1;
                memcpy(&out[3], &vtx->color, 4); // ENDIAN: r, g, b, a in this order, as GXColor1u32 sends them
                out[5] = v1;
                vtx = &work->vtx[y][x];
                out[7] = beF32(vtx->y);
                out[8] = z0;
                memcpy(&out[9], &vtx->color, 4); // ENDIAN: as above
                out[11] = v0;
            }
            PortGXVertexBytes(row, sizeof(row));
        }
        return;
    }
#endif
    for (y = 0; y < M503_WATER_GRID - 1; y++) {
        for (x = 0; x < M503_WATER_GRID - 1; x++) {
            fx = -585.0 + (30.0 * x);
            fz = -585.0 + (30.0 * y);
            u = 0.02564102564102564 * x;
            v = 0.02564102564102564 * y;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            vtx = &work->vtx[y][x];
            GXPosition3f32(fx, vtx->y, fz);
#ifdef TARGET_PC
            GXColor1u32(M503_COLOR_U32(vtx->color)); // ENDIAN: color word
#else
            GXColor1u32(*(u32 *)&vtx->color); // ENDIAN: color word
#endif
            GXTexCoord2f32(u, v);
            vtx = &work->vtx[y][x + 1];
            GXPosition3f32(30.0 + fx, vtx->y, fz);
#ifdef TARGET_PC
            GXColor1u32(M503_COLOR_U32(vtx->color)); // ENDIAN: color word
#else
            GXColor1u32(*(u32 *)&vtx->color); // ENDIAN: color word
#endif
            GXTexCoord2f32(0.02564102564102564 + u, v);
            vtx = &work->vtx[y + 1][x + 1];
            GXPosition3f32(30.0 + fx, vtx->y, 30.0 + fz);
#ifdef TARGET_PC
            GXColor1u32(M503_COLOR_U32(vtx->color)); // ENDIAN: color word
#else
            GXColor1u32(*(u32 *)&vtx->color); // ENDIAN: color word
#endif
            GXTexCoord2f32(0.02564102564102564 + u, 0.02564102564102564 + v);
            vtx = &work->vtx[y + 1][x];
            GXPosition3f32(fx, vtx->y, 30.0 + fz);
#ifdef TARGET_PC
            GXColor1u32(M503_COLOR_U32(vtx->color)); // ENDIAN: color word
#else
            GXColor1u32(*(u32 *)&vtx->color); // ENDIAN: color word
#endif
            GXTexCoord2f32(u, 0.02564102564102564 + v);
        }
    }
}

float fn_1_BFE8(float x, float z)
{
    float ang = 0.0f;
    float h = 0.0f;
    float offX;
    float offZ;

    h = fn_1_C18C(x, z);
    for (ang = 0.0f; ang < 359.0f; ang += 90.0f) {
        offX = 100.0 * (0.5 * HuSin(ang));
        offZ = 100.0 * (0.5 * HuCos(ang));
        h += fn_1_C18C(x + offX, z + offZ);
    }
    return 20.0 + (h / 5.0f);
}

float fn_1_C18C(float x, float z)
{
    OMOBJ *obj = lbl_1_bss_B8;
    s16 mdl;
    HU3DMODEL *model;
    M503_WATER_WORK *work;
    float v00;
    float v01;
    float v10;
    float v11;
    u32 ix;
    u32 iz;

    mdl = obj->mdlId[10];
    model = &Hu3DData[mdl];
    work = model->hookData;
    x -= -585.0;
    ix = (u32)(x / 30.0);
    if (ix >= 0x27) {
        return 0.0f;
    }
    z -= -585.0;
    iz = (u32)(z / 30.0);
    if (iz >= 0x27) {
        return 0.0f;
    }
    x = (x - (30.0 * (float)ix)) / 30.0;
    z = (z - (30.0 * (float)iz)) / 30.0;
    v00 = work->vtx[iz][ix].y;
    v01 = work->vtx[iz][ix + 1].y;
    v10 = work->vtx[iz + 1][ix].y;
    v11 = work->vtx[iz + 1][ix + 1].y;
    v00 = v00 + (x * ((v01 - v00) / 30.0));
    v10 = v10 + (x * ((v11 - v10) / 30.0));
    return v00 + (z * ((v10 - v00) / 30.0));
}

void fn_1_C424(float x, float z, float strength)
{
    u32 j;
    u32 i;
    u32 colBase;
    u32 rowBase;
    OMOBJ *obj;
    HU3DMODEL *model;
    M503_WATER_WORK *work;
    M503_WATER_VTX (*vtxBase)[M503_WATER_GRID];
    float (*cosBase)[13];
    u32 col;
    u32 row;
    s16 mdl;
    float c;

    obj = lbl_1_bss_B8;
    mdl = obj->mdlId[10];
    model = &Hu3DData[mdl];
    work = model->hookData;
    vtxBase = work->vtx;
    cosBase = work->cosTbl;
    colBase = (u32)((x - -585.0) / 30.0);
    colBase -= 6;
    rowBase = (u32)((z - -585.0) / 30.0);
    rowBase -= 6;
    for (i = 0; i < 13; i++) {
        row = rowBase + i;
        if (row < 0x28) {
            for (j = 0; j < 13; j++) {
                col = colBase + j;
                if (col < 0x28) {
                    c = cosBase[i][j];
                    vtxBase[row][col].add -= strength * c;
                }
            }
        }
    }
}

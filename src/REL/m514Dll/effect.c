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

#ifdef TARGET_PC
#include "prompts.h"
// ENDIAN: GXColor read as the packed 0xRRGGBBAA word GXColor1u32 expects (a u32 cast of the bytes is 0xAABBGGRR on little-endian)
#define GXCOLOR_U32(c) ((((u32)(c).r) << 24) | (((u32)(c).g) << 16) | (((u32)(c).b) << 8) | ((u32)(c).a))
#endif

#include "REL/m514Dll.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
extern void PortGXVertexWords(const u32 *w, u32 n); // n words of vertices as GXPosition3f32, GXColor1u32 and GXTexCoord2f32 send them
static int ringIdle(const HU3DMODEL *modelP);
static int sparkIdle(const HU3DMODEL *modelP);
static int dustIdle(const HU3DMODEL *modelP);
extern int PortCfgInt(const char *key, int def);
// MP5_FX_JOIN (default 1): the rings, sparks and dust discs go out as one draw each; 0: a draw (and for the dust a matrix) for every one, as the original
static int fxJoin(void)
{
    static int on = -1;
    if (on < 0) {
        on = PortCfgInt("MP5_FX_JOIN", 1);
    }
    return on;
}
static u32 f32w(float v)
{
    u32 w;
    memcpy(&w, &v, 4);
    return w;
}
#endif

#define RAND16() ((s32)(frand() & 0xFFFF))

// Water ring effect (3 of them), hookData of mdlId[0]
typedef struct M514Ring_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 timer;
    /* 0x0C */ float width;
    /* 0x10 */ float baseWidth;
    /* 0x14 */ float alpha;
    /* 0x18 */ float angle;
    /* 0x1C */ float arc;
    /* 0x20 */ float arcTarget;
    /* 0x24 */ float maxY;
    /* 0x28 */ float perspective;
    /* 0x2C */ Vec start;
    /* 0x38 */ Vec pos;
} M514Ring; // size 0x44

typedef struct M514RingWork_s {
    /* 0x00 */ M514Ring ring[3];
} M514RingWork; // size 0xCC

// Spark sprite (256 of them), hookData of mdlId[1]
typedef struct M514Spark_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 phaseR;
    /* 0x08 */ s32 phaseG;
    /* 0x0C */ s32 phaseB;
    /* 0x10 */ GXColor color;
    /* 0x14 */ float size;
    /* 0x18 */ float x;
    /* 0x1C */ float y;
    /* 0x20 */ float z;
} M514Spark; // size 0x24

typedef struct M514SparkWork_s {
    /* 0x0000 */ ANIMDATA *anim;
    /* 0x0004 */ M514Spark spark[256];
} M514SparkWork; // size 0x2404

// Landing dust disc (512 of them), hookData of mdlId[2]
typedef struct M514Dust_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ float size;
    /* 0x0C */ GXColor color;
    /* 0x10 */ Vec pos;
} M514Dust; // size 0x1C

typedef struct M514DustWork_s {
    /* 0x0000 */ M514Dust dust[512];
    /* 0x3800 */ float sinTbl[16];
    /* 0x3840 */ float cosTbl[16];
} M514DustWork; // size 0x3880

// HUD sprite state (lbl_1_bss_218->data)
typedef struct M514Hud_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ float alpha;
    /* 0x0C */ HUSPRGRPID grp;
    /* 0x10 */ float scale;
    /* 0x14 */ s16 bankReq;
    /* 0x16 */ s16 bankCur;
    /* 0x18 */ s32 unk18;
} M514Hud; // size 0x1C

// TODO(shared header): sprite.h has HuSprTexLoad commented out
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

void fn_1_5B90(OMOBJ *obj);
void fn_1_5BEC(OMOBJ *obj);
void fn_1_5C34(OMOBJ *obj);
void fn_1_5CD4(OMOBJ *obj);
void fn_1_5DE4(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_6588(OMOBJ *obj);
void fn_1_6644(OMOBJ *obj);
void fn_1_68EC(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_6C44(OMOBJ *obj);
void fn_1_6D7C(OMOBJ *obj);
void fn_1_6ED4(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_7184(OMOBJ *obj);
void fn_1_728C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_76D0(OMOBJ *obj);
void fn_1_77BC(OMOBJ *obj);
void fn_1_7EBC(Vec *pos);

GXColor lbl_1_data_4D8[8] = {
    { 0xFF, 0x00, 0x00, 0x00 },
    { 0xFF, 0x80, 0x00, 0x00 },
    { 0xFF, 0xFF, 0x00, 0x00 },
    { 0x00, 0xFF, 0x00, 0x00 },
    { 0x00, 0x80, 0xFF, 0x00 },
    { 0x00, 0x00, 0xFF, 0x00 },
    { 0x80, 0x00, 0xFF, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};

OMOBJ *lbl_1_bss_218;

void fn_1_5B04(HUPROCESS *process)
{
    OMOBJ *obj;
    M514Hud *hud;

    obj = omAddObjEx(process, 0x3C, 4, 0, -1, fn_1_5B90);
    lbl_1_bss_218 = obj;
    hud = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514Hud), 0x10000000);
    obj->data = hud;
    memset(hud, 0, sizeof(M514Hud));
}

void fn_1_5B8C(void)
{
}

void fn_1_5B90(OMOBJ *obj)
{
    fn_1_5C34(obj);
    fn_1_6588(obj);
    fn_1_6C44(obj);
    fn_1_76D0(obj);
    fn_1_7184(obj);
    obj->objFunc = fn_1_5BEC;
}

void fn_1_5BEC(OMOBJ *obj)
{
    fn_1_5CD4(obj);
    fn_1_6644(obj);
    fn_1_6D7C(obj);
    fn_1_77BC(obj);
}

void fn_1_5C34(OMOBJ *obj)
{
    HU3DMODEL *model;
    M514RingWork *work;
    HU3DMODELID mdl;

    mdl = Hu3DHookFuncCreate(fn_1_5DE4);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_5DE4); // draws only
    Hu3DHookIdleSet((const void *)fn_1_5DE4, ringIdle);
#endif
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 6);
    model = &Hu3DData[mdl];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514RingWork), 0x10000000);
    model->hookData = work;
    memset(work, 0, sizeof(M514RingWork));
}

void fn_1_5CD4(OMOBJ *obj)
{
    M514Ring *ring;
    s32 i;
    HU3DMODEL *model;
    s16 mdl;
    M514RingWork *work;

    mdl = obj->mdlId[0];
    model = &Hu3DData[mdl];
    work = model->hookData;
    ring = work->ring;
    for (i = 0; i < 3; i++, ring++) {
        switch (ring->state) {
            case 2:
            case 0:
                break;
            case 1:
                ring->state++;
                ring->angle = 0.0f;
                ring->arc = ring->arcTarget = 5.0f;
                ring->perspective = 1.0f;
                break;
            case 3:
                if (!((ring->alpha = ring->alpha - 0.01) > 0.0f)) {
                    ring->state = 0;
                }
                break;
        }
    }
}

#ifdef TARGET_PC
static int ringIdle(const HU3DMODEL *modelP)
{
    const M514RingWork *work = modelP->hookData;
    return work->ring[0].state < 2 && work->ring[1].state < 2 && work->ring[2].state < 2;
}
static int sparkIdle(const HU3DMODEL *modelP)
{
    const M514SparkWork *work = modelP->hookData;
    s32 i;
    for (i = 0; i < 256; i++) {
        if (work->spark[i].state != 0) {
            return 0;
        }
    }
    return 1;
}
static int dustIdle(const HU3DMODEL *modelP)
{
    const M514DustWork *work = modelP->hookData;
    s32 i;
    for (i = 0; i < 512; i++) {
        if (work->dust[i].state >= 2) {
            return 0;
        }
    }
    return 1;
}
#endif

void fn_1_5DE4(HU3DMODEL *modelP, Mtx *mtx)
{
    M514Ring *ring;
    s32 k;
    GXColor *p;
    s32 i;
    s32 seg;
    M514RingWork *work;
    s32 alphaA;
    s32 alphaB;
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    float rOut;
    float rIn;
    float a0;
    float ofs;
    float a1;
    float persp;
    float curve;
    float sinv;
    float step;
    float width;
    float radius;
    float x0;
    float y0;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
    Mtx m;
    GXColor colA[7];
    GXColor colB[7];
    Vec center;
    Vec delta;

    work = modelP->hookData;
    ring = work->ring;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    memcpy(colA, lbl_1_data_4D8, sizeof(colA));
    memcpy(colB, lbl_1_data_4D8, sizeof(colB));
    for (i = 0; i < 3; i++, ring++) {
        if (ring->state < 2) {
            continue;
        }
        center.x = ring->start.x + 0.5 * (ring->pos.x - ring->start.x);
        center.y = 0.0f;
        center.z = ring->start.z + 0.5 * (ring->pos.z - ring->start.z);
        persp = ring->perspective;
        delta.x = ring->pos.x - center.x;
        delta.y = ring->pos.y - center.y;
        delta.z = ring->pos.z - center.z;
        radius = PSVECMag(&delta);
        width = ring->width;
        step = ring->arc / 24.0f;
        PSMTXIdentity(m);
        PSMTXTrans(m, center.x, center.y, center.z);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, 0);
#ifdef TARGET_PC
        if (fxJoin()) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 24 * 24); // one draw of 24 segments, not 24
        }
#endif
        seg = 0;
        ofs = 0.0f;
        for (; seg < 24; seg++, ofs += step) {
            a0 = 270.0 + (ofs + ring->angle);
            a1 = a0 + step;
            if (0.0 != ring->arc) {
                curve = 180.0 * (ofs / ring->arc);
            } else {
                curve = 0.0f;
            }
            sinv = HuSin(curve);
            alphaA = 128.0f * sinv * ring->alpha;
            sinv = HuSin(curve + step);
            alphaB = 128.0f * sinv * ring->alpha;
            for (k = 0; k < 7; k++) {
                p = &colA[k];
                p->a = alphaA;
                p = &colB[k];
                p->a = alphaB;
            }
#ifdef TARGET_PC
            if (fxJoin()) { // the values of the loop below, with each sine and cosine taken once a segment and not for each of its corners
                const double sin0 = HuSin(a0), cos0 = HuCos(a0), sin1 = HuSin(a1), cos1 = HuCos(a1);
                u32 v[24][4];
                u32 *w = v[0];
                for (k = 0; k < 6; k++) {
                    rOut = radius - width * (float)k;
                    if (rOut < 0.0f) {
                        rOut = 0.0f;
                    }
                    rIn = rOut - width;
                    if (rIn < 0.0f) {
                        rIn = 0.0f;
                    }
                    y0 = persp * (rOut * cos0);
                    x0 = rOut * sin0;
                    y1 = persp * (rOut * cos1);
                    x1 = rOut * sin1;
                    y2 = persp * (rIn * cos1);
                    x2 = rIn * sin1;
                    y3 = persp * (rIn * cos0);
                    x3 = rIn * sin0;
                    *w++ = f32w(x0); *w++ = f32w(y0); *w++ = 0; *w++ = GXCOLOR_U32(colA[k]);
                    *w++ = f32w(x1); *w++ = f32w(y1); *w++ = 0; *w++ = GXCOLOR_U32(colB[k]);
                    *w++ = f32w(x2); *w++ = f32w(y2); *w++ = 0; *w++ = GXCOLOR_U32(colB[k + 1]);
                    *w++ = f32w(x3); *w++ = f32w(y3); *w++ = 0; *w++ = GXCOLOR_U32(colA[k + 1]);
                }
                PortGXVertexWords(v[0], 24 * 4);
                continue;
            }
#endif
            GXBegin(GX_QUADS, GX_VTXFMT0, 24);
            for (k = 0; k < 6; k++) {
                rOut = radius - width * (float)k;
                if (rOut < 0.0f) {
                    rOut = 0.0f;
                }
                rIn = rOut - width;
                if (rIn < 0.0f) {
                    rIn = 0.0f;
                }
                y0 = persp * (rOut * HuCos(a0));
                x0 = rOut * HuSin(a0);
                GXPosition3f32(x0, y0, 0.0f);
#ifdef TARGET_PC
                c0 = GXCOLOR_U32(colA[k]); // ENDIAN: GXColor as RGBA word
#else
                c0 = *(u32 *)&colA[k];
#endif
                GXColor1u32(c0);
                y1 = persp * (rOut * HuCos(a1));
                x1 = rOut * HuSin(a1);
                GXPosition3f32(x1, y1, 0.0f);
#ifdef TARGET_PC
                c1 = GXCOLOR_U32(colB[k]); // ENDIAN: GXColor as RGBA word
#else
                c1 = *(u32 *)&colB[k];
#endif
                GXColor1u32(c1);
                y2 = persp * (rIn * HuCos(a1));
                x2 = rIn * HuSin(a1);
                GXPosition3f32(x2, y2, 0.0f);
#ifdef TARGET_PC
                c2 = GXCOLOR_U32(colB[k + 1]); // ENDIAN: GXColor as RGBA word
#else
                c2 = *(u32 *)&colB[k + 1];
#endif
                GXColor1u32(c2);
                y3 = persp * (rIn * HuCos(a0));
                x3 = rIn * HuSin(a0);
                GXPosition3f32(x3, y3, 0.0f);
#ifdef TARGET_PC
                c3 = GXCOLOR_U32(colA[k + 1]); // ENDIAN: GXColor as RGBA word
#else
                c3 = *(u32 *)&colA[k + 1];
#endif
                GXColor1u32(c3);
            }
        }
    }
}

void fn_1_6588(OMOBJ *obj)
{
    HU3DMODEL *model;
    M514SparkWork *work;
    HU3DMODELID mdl;

    mdl = Hu3DHookFuncCreate(fn_1_68EC);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_68EC); // draws only
    Hu3DHookIdleSet((const void *)fn_1_68EC, sparkIdle);
#endif
    obj->mdlId[1] = mdl;
    Hu3DModelLayerSet(mdl, 6);
    model = &Hu3DData[mdl];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514SparkWork), 0x10000000);
    model->hookData = work;
    memset(work, 0, sizeof(M514SparkWork));
    work->anim = HuSprAnimDataRead(0x480020);
}

void fn_1_6644(OMOBJ *obj)
{
    M514Spark *spark;
    GXColor *col;
    s32 n;
    s32 i;
    HU3DMODEL *model;
    s32 a;
    s16 mdl;
    M514SparkWork *work;
    float ang;
#ifdef TARGET_PC
    static u8 tbl[32]; // 255.0 * HuSin(5.625 * n) for the 32 phases there are
    if (tbl[16] == 0) {
        for (n = 0; n < 32; n++) {
            ang = 5.625 * (float)n;
            tbl[n] = 255.0 * HuSin(ang);
        }
    }
#endif

    mdl = obj->mdlId[1];
    model = &Hu3DData[mdl];
    work = model->hookData;
    for (i = 0; i < 256; i++) {
        spark = &work->spark[i];
        if (spark->state != 0) {
            spark->size -= 0.5;
            spark->y += 2.0;
            col = &spark->color;
            a = col->a - 6;
            col->a = a;
#ifdef TARGET_PC
            col->r = tbl[spark->phaseR++ & 0x1F];
            col->g = tbl[spark->phaseG++ & 0x1F];
            col->b = tbl[spark->phaseB++ & 0x1F];
#else
            n = spark->phaseR++ & 0x1F;
            ang = 5.625 * (float)n;
            col->r = 255.0 * HuSin(ang);
            n = spark->phaseG++ & 0x1F;
            ang = 5.625 * (float)n;
            col->g = 255.0 * HuSin(ang);
            n = spark->phaseB++ & 0x1F;
            ang = 5.625 * (float)n;
            col->b = 255.0 * HuSin(ang);
#endif
            if (spark->size <= 0.0f || a <= 0) {
                spark->state = 0;
            }
        }
    }
}

void fn_1_68EC(HU3DMODEL *modelP, Mtx *mtx)
{
    M514SparkWork *work;
    M514Spark *spark;
    s32 i;
    u32 color;
    float size;
    float x;
    float y;

    work = modelP->hookData;
    HuSprTexLoad(work->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_OR);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(*mtx, 0);
#ifdef TARGET_PC
    if (fxJoin()) { // one draw for all of them
        static u32 v[256][4][6];
        s32 num = 0;
        for (i = 0; i < 256; i++) {
            u32 *w = v[num][0];
            u32 xa, xb, ya, yb;
            spark = &work->spark[i];
            if (spark->state == 0) {
                continue;
            }
            color = GXCOLOR_U32(spark->color); // ENDIAN: GXColor as RGBA word
            size = spark->size;
            x = spark->x;
            y = spark->y;
            xa = f32w(x - size);
            xb = f32w(x + size);
            ya = f32w(y - size);
            yb = f32w(y + size);
            *w++ = xa; *w++ = ya; *w++ = 0; *w++ = color; *w++ = 0;          *w++ = 0;
            *w++ = xb; *w++ = ya; *w++ = 0; *w++ = color; *w++ = 0x3F800000; *w++ = 0;
            *w++ = xb; *w++ = yb; *w++ = 0; *w++ = color; *w++ = 0x3F800000; *w++ = 0x3F800000;
            *w++ = xa; *w++ = yb; *w++ = 0; *w++ = color; *w++ = 0;          *w++ = 0x3F800000;
            num++;
        }
        if (num != 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, num * 4);
            PortGXVertexWords(v[0][0], num * 4 * 6);
        }
        return;
    }
#endif
    for (i = 0; i < 256; i++) {
        spark = &work->spark[i];
        if (spark->state == 0) {
            continue;
        }
#ifdef TARGET_PC
        color = GXCOLOR_U32(spark->color); // ENDIAN: GXColor as RGBA word
#else
        color = *(u32 *)&spark->color;
#endif
        size = spark->size;
        x = spark->x;
        y = spark->y;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(x - size, y - size, 0.0f);
        GXColor1u32(color);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(x + size, y - size, 0.0f);
        GXColor1u32(color);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(x + size, y + size, 0.0f);
        GXColor1u32(color);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(x - size, y + size, 0.0f);
        GXColor1u32(color);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void fn_1_6C44(OMOBJ *obj)
{
    HU3DMODEL *model;
    M514DustWork *work;
    HU3DMODELID mdl;
    float ang;
    s32 i;

    mdl = Hu3DHookFuncCreate(fn_1_6ED4);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_6ED4); // draws only
    Hu3DHookIdleSet((const void *)fn_1_6ED4, dustIdle);
#endif
    obj->mdlId[2] = mdl;
    Hu3DModelLayerSet(mdl, 4);
    model = &Hu3DData[mdl];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514DustWork), 0x10000000);
    model->hookData = work;
    memset(work, 0, sizeof(M514DustWork));
    i = 0;
    ang = 0.0f;
    for (; i < 16; i++, ang += 22.0f) {
        work->sinTbl[i] = HuSin(ang);
        work->cosTbl[i] = HuCos(ang);
    }
}

void fn_1_6D7C(OMOBJ *obj)
{
    M514Dust *dust;
    GXColor *col;
    s32 i;
    HU3DMODEL *model;
    s16 mdl;
    M514DustWork *work;

    mdl = obj->mdlId[2];
    model = &Hu3DData[mdl];
    work = model->hookData;
    dust = work->dust;
    for (i = 0; i < 512; i++, dust++) {
        switch (dust->state) {
            case 0:
                break;
            case 1:
                dust->state++;
                *(u32 *)&dust->color = 0;
            case 2:
                col = &dust->color;
                if ((col->a += 4) < 0x30) {
                    break;
                }
                dust->state++;
                dust->timer = 0;
                col->a = 0x30;
            case 3:
                if (++dust->timer < 300.0) {
                    break;
                }
                dust->state++;
            case 4:
                col = &dust->color;
                if (--col->a <= 4) {
                    dust->state = 0;
                }
                break;
        }
    }
}


void fn_1_6ED4(HU3DMODEL *modelP, Mtx *mtx)
{
    M514Dust *dust;
    s32 k;
    float *sinTbl;
    float *cosTbl;
    M514DustWork *work;
    s32 i;
    u32 color;
    float size;
    Mtx m;

    work = modelP->hookData;
    dust = work->dust;
    sinTbl = work->sinTbl;
    cosTbl = work->cosTbl;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
#ifdef TARGET_PC
    if (fxJoin()) { // port: all discs as one strip in view space instead of a fan and a matrix for each (up to 512).  A disc has one colour, so its 16 corners
      // taken alternately from both sides cover what the fan covered; its first and last corner twice join it to the next one.
        static const u8 order[18] = { 0, 0, 1, 15, 2, 14, 3, 13, 4, 12, 5, 11, 6, 10, 7, 9, 8, 8 };
        static Mtx unit = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } };
        static u16 seen[512];
        static u32 v[32 * 18][4];
        float rim[18][3];
        s32 num = 0, left = 0, n;
        for (k = 0; k < 18; k++) {
            const float s = sinTbl[order[k]], c = cosTbl[order[k]];
            for (i = 0; i < 3; i++) {
                rim[k][i] = (*mtx)[i][0] * s + (*mtx)[i][2] * c;
            }
        }
        for (i = 0; i < 512; i++) { // the list is made once: the vertex count sent with GXBegin must be right to the last one
            const M514Dust *d = &dust[i];
            if (d->state >= 2
                && (*mtx)[2][0] * d->pos.x + (*mtx)[2][1] * d->pos.y + (*mtx)[2][2] * d->pos.z + (*mtx)[2][3] < 2.0f * d->size) {
                seen[left++] = i; // (those wholly behind the camera are left out)
            }
        }
        if (left == 0) {
            return;
        }
        GXLoadPosMtxImm(unit, 0);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, left * 18);
        for (n = 0; n < left; n++) {
            const M514Dust *d = &dust[seen[n]];
            const float cx = (*mtx)[0][0] * d->pos.x + (*mtx)[0][1] * d->pos.y + (*mtx)[0][2] * d->pos.z + (*mtx)[0][3];
            const float cy = (*mtx)[1][0] * d->pos.x + (*mtx)[1][1] * d->pos.y + (*mtx)[1][2] * d->pos.z + (*mtx)[1][3];
            const float cz = (*mtx)[2][0] * d->pos.x + (*mtx)[2][1] * d->pos.y + (*mtx)[2][2] * d->pos.z + (*mtx)[2][3];
            size = d->size;
            color = GXCOLOR_U32(d->color); // ENDIAN: GXColor as RGBA word
            for (k = 0; k < 18; k++) {
                u32 *w = v[num++];
                w[0] = f32w(cx + size * rim[k][0]);
                w[1] = f32w(cy + size * rim[k][1]);
                w[2] = f32w(cz + size * rim[k][2]);
                w[3] = color;
            }
            if (num == 32 * 18) {
                PortGXVertexWords(v[0], num * 4);
                num = 0;
            }
        }
        PortGXVertexWords(v[0], num * 4);
        return;
    }
#endif
    for (i = 0; i < 512; i++, dust++) {
        if (dust->state < 2) {
            continue;
        }
        size = dust->size;
#ifdef TARGET_PC
        color = GXCOLOR_U32(dust->color); // ENDIAN: GXColor as RGBA word
#else
        color = *(u32 *)&dust->color;
#endif
        PSMTXIdentity(m);
        PSMTXTrans(m, dust->pos.x, dust->pos.y, dust->pos.z);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, 0);
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXColor1u32(color);
        for (k = 0; k < 16; k++) {
            GXPosition3f32(size * sinTbl[k], 0.0f, size * cosTbl[k]);
            GXColor1u32(color);
        }
        GXPosition3f32(sinTbl[0] * size, 0.0f, cosTbl[0] * size);
        GXColor1u32(color);
    }
}

void fn_1_7184(OMOBJ *obj)
{
    HU3DPARTICLEDATA *data;
    HU3DMODELID mdl;
    HU3DPARTICLE *particle;
    s32 i;
    ANIMDATA *anim;

    anim = HuSprAnimDataRead(0x480021);
    mdl = Hu3DParticleCreate(anim, 0x80);
    obj->mdlId[3] = mdl;
    particle = Hu3DData[mdl].hookData;
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleHookSet(mdl, fn_1_728C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_728C); // writes its own particles only
#endif
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_728C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s32 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->pos.x += 100.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->pos.y += 30.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->pos.z += 100.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->accel.x = 2.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->accel.y = 1.0 + (0.2 * (1.52587890625e-05 * (float)RAND16()));
                data->accel.z = 0.8 * (3.0517578125e-05 * (float)(RAND16() - 0x8000));
                data->scale = 80.0 + (30.0 * (1.52587890625e-05 * (float)RAND16()));
                data->zRot = 360.0 * (1.52587890625e-05 * (float)RAND16());
                data->color.a = 0xC8;
            case 1:
                data->scale += 5.0f;
                data->color.a -= 2;
                if (data->color.a > 0xF0) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    data->pos.x += data->accel.x;
                    data->pos.y += data->accel.y;
                    data->pos.z += data->accel.z;
                    data->accel.x *= 0.95;
                    data->accel.y -= 0.03;
                    data->accel.z *= 0.95;
                }
                break;
        }
    }
}

void fn_1_76D0(OMOBJ *obj)
{
    M514Hud *hud;
    HUSPRGRPID grp;
    s16 member;
    void *data;
    ANIMDATA *anim;

    data = obj->data;
    hud = data;
    hud->state = 0;
    hud->alpha = 0.0f;
    hud->scale = 0.0f;
    hud->bankReq = hud->bankCur = -1;
    anim = HuSprAnimDataRead(0x48001F);
#ifdef TARGET_PC
    mp5_prompts_patch_ab_discs(anim);    // Vita symbols on the A / B discs
#endif
    grp = HuSprGrpCreate(1);
    hud->grp = grp;
    HuSprGrpPosSet(grp, 288.0f, 410.0f);
    member = 0;
    HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 10, 0));
    HuSprAttrSet(grp, member, 4);
}

void fn_1_77BC(OMOBJ *obj)
{
    M514Hud *hud;
    HUSPRGRPID grp;
    s16 member;
    void *data;

    data = obj->data;
    hud = data;
    grp = hud->grp;
    member = 0;
    if (hud->bankReq >= 0) {
        if ((hud->alpha += 0.2) > 1.0) {
            hud->alpha = 1.0f;
        }
        HuSprTPLvlSet(grp, member, hud->alpha);
        HuSprAttrReset(grp, member, 4);
        if (hud->bankCur != hud->bankReq) {
            hud->state = 1;
            hud->scale = 0.0f;
        }
    } else {
        if ((hud->alpha -= 0.2) <= 0.0) {
            hud->alpha = 0.0f;
            HuSprAttrSet(grp, member, 4);
        } else {
            HuSprTPLvlSet(grp, member, hud->alpha);
        }
    }
    switch (hud->state) {
        case 0:
            break;
        case 1:
            if (!((hud->scale += 0.3) < 1.5)) {
                hud->state++;
            }
            break;
        case 2:
            if (!((hud->scale -= 0.1) > 1.0)) {
                hud->state = 0;
                hud->scale = 1.0f;
            }
            break;
    }
    HuSprScaleSet(grp, member, hud->scale, hud->scale);
    if (hud->bankReq != hud->bankCur) {
        if (hud->bankReq >= 0) {
            HuSprBankSet(grp, member, hud->bankReq);
        }
        hud->bankCur = hud->bankReq;
    }
}

s32 fn_1_79F8(Vec *pos, float size)
{
    M514Ring *ring;
    s32 i;
    OMOBJ *obj;
    HU3DMODEL *model;
    s16 mdl;
    M514RingWork *work;

    obj = lbl_1_bss_218;
    mdl = obj->mdlId[0];
    model = &Hu3DData[mdl];
    work = model->hookData;
    ring = work->ring;
    for (i = 0; i < 3; i++, ring++) {
        if (ring->state == 0) {
            ring->state++;
            ring->timer = 1;
            ring->start = *pos;
            ring->pos = *pos;
            ring->baseWidth = size;
            ring->width = size;
            ring->alpha = 1.0f;
            ring->arc = ring->arcTarget = 5.0f;
            ring->maxY = 0.0f;
            ring->perspective = 1.0f;
            return i;
        }
    }
    return -1;
}

void fn_1_7B14(s32 no)
{
    OMOBJ *obj = lbl_1_bss_218;
    s16 mdl = obj->mdlId[0];
    HU3DMODEL *model = &Hu3DData[mdl];
    M514Ring *rings = model->hookData;
    M514Ring *ring;

    if (no >= 0 && no < 3) {
        ring = rings + no;
        ring->state = 0;
    }
}

void fn_1_7B8C(s32 no)
{
    OMOBJ *obj = lbl_1_bss_218;
    s16 mdl = obj->mdlId[0];
    HU3DMODEL *model = &Hu3DData[mdl];
    M514Ring *rings = model->hookData;
    M514Ring *ring;

    if (no >= 0 && no < 3) {
        ring = rings + no;
        if (ring->state != 0) {
            ring->state = 3;
        }
    }
}

void fn_1_7C10(s32 no, Vec *pos)
{
    M514Ring *ring;
    OMOBJ *obj;
    HU3DMODEL *model;
    s32 falling;
    s16 mdl;
    M514RingWork *work;

    obj = lbl_1_bss_218;
    mdl = obj->mdlId[0];
    model = &Hu3DData[mdl];
    work = model->hookData;
    falling = 0;
    if (no >= 0 && no < 3) {
        ring = &work->ring[no];
        if (pos->y < ring->pos.y) {
            falling = 1;
        }
        if (ring->maxY < pos->y) {
            ring->maxY = pos->y;
        }
        ring->pos.x += 0.1 * (pos->x - ring->pos.x);
        ring->pos.y += 0.1 * (pos->y - ring->pos.y);
        ring->pos.z = pos->z;
        ring->perspective = 1.0 - ((ring->pos.x - ring->start.x) / 4000.0);
        ring->width = ring->baseWidth * (0.9 * (1.0 + (1.0 - ring->perspective)));
        if (ring->arcTarget < 120.0 && falling == 0) {
            if ((ring->arcTarget += 4.0f) > 120.0) {
                ring->arcTarget = 120.0f;
            }
        } else if (0.0 != ring->maxY) {
            ring->arcTarget = 120.0 + (60.0 * ((ring->maxY - pos->y) / ring->maxY));
        }
        ring->arc += 0.2 * (ring->arcTarget - ring->arc);
        if (ring->arc > 180.0) {
            ring->arc = 180.0f;
        }
        if (--ring->timer <= 0) {
            ring->timer = 2;
            fn_1_7EBC(pos);
        }
    }
}

void fn_1_7EBC(Vec *pos)
{
    M514Spark *spark;
    s32 i;
    OMOBJ *obj;
    HU3DMODEL *model;
    s16 mdl;
    M514SparkWork *work;

    obj = lbl_1_bss_218;
    mdl = obj->mdlId[1];
    model = &Hu3DData[mdl];
    work = model->hookData;
    for (i = 0; i < 256; i++) {
        spark = &work->spark[i];
        if (spark->state == 0) {
            spark->state = 1;
            spark->phaseR = frand();
            spark->phaseG = frand();
            spark->phaseB = frand();
            *(u32 *)&spark->color = -1;
            spark->size = 40.0 + (20.0 * (1.52587890625e-05 * (float)RAND16()));
            spark->x = (pos->x + (30.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)))) - 50.0;
            spark->y = pos->y + (50.0 * (3.0517578125e-05 * (float)(RAND16() - 0x8000)));
            spark->z = pos->z - 100.0;
            return;
        }
    }
}

void fn_1_80C0(Vec *pos, float size)
{
    M514Dust *dust;
    s32 i;
    OMOBJ *obj;
    HU3DMODEL *model;
    s16 mdl;
    M514DustWork *work;

    obj = lbl_1_bss_218;
    mdl = obj->mdlId[2];
    model = &Hu3DData[mdl];
    work = model->hookData;
    dust = work->dust;
    for (i = 0; i < 512; i++, dust++) {
        if (dust->state == 0) {
            dust->state++;
            dust->pos.x = pos->x;
            dust->pos.y = 3.0 + pos->y;
            dust->pos.z = pos->z;
            dust->size = size;
            return;
        }
    }
}

void fn_1_8180(Vec *pos)
{
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    s32 i;
    OMOBJ *obj;
    s16 mdl;

    obj = lbl_1_bss_218;
    mdl = obj->mdlId[3];
    particle = Hu3DData[mdl].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            return;
        }
    }
}

void fn_1_8228(s32 no)
{
    OMOBJ *obj = lbl_1_bss_218;
    M514Hud *data = obj->data;
    M514Hud *hud = data;

    hud->bankReq = (s16)no;
}

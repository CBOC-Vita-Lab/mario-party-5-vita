#define HU_ENGINE_SRC
#include "game/sprite.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/test_env.h"
#endif
#include "game/init.h"
#include "game/hu3d.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h" /* Hu3DSettle */
#endif
#include "game/disp.h"
#include "dolphin/mtx.h"
#include "dolphin/gx.h"
#include "dolphin/vi.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);;

typedef struct HuSprLayer_s {
    s16 drawNo;
    s16 layer;
    s16 camera;
} HUSPRLAYER;

static void *bmpNoCC[8];
static HUSPRLAYER HuSprLayer[HU3D_LAYER_HOOK_MAX];

static s16 bmpCCIdx;

void mtxTransCat(Mtx matrix, float x, float y, float z);

static void HuSprLayerHook(s16 layer);

#ifdef TARGET_PC
/* E2: the sprite pass sets the same ~25 GX state words for every sprite and layer. They only change after HuSprDispInit (every
 * HuSprExec is preceded by one, and a FUNC sprite's callback is followed by one), so they are set once per pass. Option bit 0x40;
 * verify mode (0x100) executes the skipped calls anyway and compares the SDK register shadow before/after. */
extern u32 Hu3DDrawOpt;
extern u32 Hu3DE2Stats[8];
s32 Hu3DDrawLessGet(void);   /* hsfdraw.c, MP5_DRAWLESS */
u32 Hu3DE2GxHash(void);
static BOOL e2SprConst;      /* constant sprite state is set */
static BOOL e2SprOrder;      /* TEV stage 0 order is set */
static s32 e2SprBlend = -1;
static u32 e2SprTevColor;
static s32 e2SprNumTev = -1;
static BOOL e2SprTevColorOK;

#define E2_SPR_ON() (Hu3DDrawOpt & 0x40)
#define E2_SPR_VERIFY() (Hu3DDrawOpt & 0x100)

#define E2_SPR_BATCH_MAX_QUADS 256
#define E2_SPR_BATCH_MAX_VERTS (E2_SPR_BATCH_MAX_QUADS * 4)

typedef struct E2SprBatchVtx_s {
    float x, y, z;
    float u, v;
    u8 r, g, b, a;
} E2SPRBATCHVTX;

typedef struct E2SprTexKey_s {
    ANIMDATA *anim;
    void *data;
    void *pal;
    s16 bmpNo;
    s16 sizeX;
    s16 sizeY;
    s16 palNum;
    u16 dataFmt;
    GXTexWrapMode wrapS;
    GXTexWrapMode wrapT;
    GXTexFilter filter;
} E2SPRTEXKEY;

typedef struct E2SprBatchKey_s {
    s16 scissorX;
    s16 scissorY;
    s16 scissorW;
    s16 scissorH;
    s32 blend;
    E2SPRTEXKEY tex;
} E2SPRBATCHKEY;

static E2SPRBATCHVTX e2SprBatchVb[E2_SPR_BATCH_MAX_VERTS];
static s32 e2SprBatchVtxN;
static E2SPRBATCHKEY e2SprBatchKey;
static BOOL e2SprBatchFmt;
static BOOL e2SprInFlush;
static BOOL e2SprScissorValid;
static s16 e2SprScissorX, e2SprScissorY, e2SprScissorW, e2SprScissorH;
static BOOL e2SprTexValid;
static E2SPRTEXKEY e2SprAppliedTex;
static int e2SprBatchOpt = -1;

typedef struct E2SprTex_s {
    ANIMDATA *anim;
    void *data;
    void *pal;
    s16 bmpNo, texMapId, sizeX, sizeY, palNum;
    u16 dataFmt;
    s32 wrapS, wrapT, filter;
    BOOL hasTlut;
    GXTexObj tex;
    GXTlutObj tlut;
} E2SPRTEX;
static E2SPRTEX e2SprTexCache[256];

static void E2SprConstState(void)
{
    GXColor color;

    /* m562: the wobble of its emblem (fn_1_51C4: an indirect offset of the second texture coordinate only) was still on: icon and clock came out as upright stripes */
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    color.r = color.g = color.b = color.a = 255;
    GXSetChanAmbColor(GX_COLOR0A0, color);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetZCompLoc(GX_FALSE);
}

static BOOL SprBatchEnabled(void)
{
    if(e2SprBatchOpt < 0) {
        const char *e = MP5_TEST_ENV("MP5_SPR_BATCH");
        e2SprBatchOpt = (e && *e) ? (atoi(e) != 0) : 1;
    }
    return e2SprBatchOpt != 0 && !E2_SPR_VERIFY();
}

static BOOL SprTexKeyEqual(const E2SPRTEXKEY *a, const E2SPRTEXKEY *b)
{
    return a->anim == b->anim && a->bmpNo == b->bmpNo && a->data == b->data && a->pal == b->pal
        && a->sizeX == b->sizeX && a->sizeY == b->sizeY && a->palNum == b->palNum
        && a->dataFmt == b->dataFmt && a->wrapS == b->wrapS && a->wrapT == b->wrapT && a->filter == b->filter;
}

static BOOL SprBatchKeyEqual(const E2SPRBATCHKEY *a, const E2SPRBATCHKEY *b)
{
    return a->scissorX == b->scissorX && a->scissorY == b->scissorY
        && a->scissorW == b->scissorW && a->scissorH == b->scissorH
        && a->blend == b->blend && SprTexKeyEqual(&a->tex, &b->tex);
}

static void SprApplyBlend(s32 blendNow)
{
    if(blendNow == 1) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if(blendNow == 2) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
}

static void SprBatchFlush(void)
{
    s32 i;

    if(e2SprBatchVtxN == 0) {
        return;
    }
    if(!e2SprConst) {
        E2SprConstState();
        e2SprConst = TRUE;
    }
    if(!e2SprBatchFmt) {
        Mtx idMtx;
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTevStages(1);
        MTXIdentity(idMtx);
        GXLoadPosMtxImm(idMtx, GX_PNMTX0);
        e2SprBatchFmt = TRUE;
        e2SprOrder = TRUE;
        e2SprNumTev = 1;
    }
    if(!e2SprScissorValid || e2SprScissorX != e2SprBatchKey.scissorX || e2SprScissorY != e2SprBatchKey.scissorY
        || e2SprScissorW != e2SprBatchKey.scissorW || e2SprScissorH != e2SprBatchKey.scissorH) {
        GXSetScissor(e2SprBatchKey.scissorX, e2SprBatchKey.scissorY, e2SprBatchKey.scissorW, e2SprBatchKey.scissorH);
        e2SprScissorX = e2SprBatchKey.scissorX;
        e2SprScissorY = e2SprBatchKey.scissorY;
        e2SprScissorW = e2SprBatchKey.scissorW;
        e2SprScissorH = e2SprBatchKey.scissorH;
        e2SprScissorValid = TRUE;
    }
    if(e2SprBlend != e2SprBatchKey.blend) {
        SprApplyBlend(e2SprBatchKey.blend);
        e2SprBlend = e2SprBatchKey.blend;
    }
    if(!e2SprTexValid || !SprTexKeyEqual(&e2SprAppliedTex, &e2SprBatchKey.tex)) {
        e2SprInFlush = TRUE;
        HuSprTexLoad(e2SprBatchKey.tex.anim, e2SprBatchKey.tex.bmpNo, 0,
            e2SprBatchKey.tex.wrapS, e2SprBatchKey.tex.wrapT, e2SprBatchKey.tex.filter);
        e2SprInFlush = FALSE;
        e2SprAppliedTex = e2SprBatchKey.tex;
        e2SprTexValid = TRUE;
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, (u16)e2SprBatchVtxN);
    for(i = 0; i < e2SprBatchVtxN; i++) {
        const E2SPRBATCHVTX *v = &e2SprBatchVb[i];
        GXPosition3f32(v->x, v->y, v->z);
        GXColor4u8(v->r, v->g, v->b, v->a);
        GXTexCoord2f32(v->u, v->v);
    }
    GXEnd();
    e2SprBatchVtxN = 0;
}

static void SprBatchResetState(void)
{
    if(e2SprBatchFmt) {
        e2SprBatchFmt = FALSE;
        e2SprConst = FALSE;
        e2SprOrder = FALSE;
        e2SprNumTev = -1;
        e2SprTevColorOK = FALSE;
    }
}

static void SprBatchRestoreVtx(void)
{
    if(e2SprBatchFmt) {
        /* POS and TEX0 descriptors and attr formats are unchanged from HuSprDispInit; only disable CLR0 and restore ChanCtrl. */
        GXSetVtxDesc(GX_VA_CLR0, GX_NONE);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
        SprBatchResetState();
    }
}

static void SprBatchFlushAndRestore(void)
{
    SprBatchFlush();
    SprBatchRestoreVtx();
}

void HuSprBatchFlush(void)
{
    /* End-of-pass flush (HuSprExec / HuSprLayerHook): subsequent passes (WipeExecAlways, pfDrawFonts, Hu3DDrawPreInit,
     * HuSprDispInit, layer hooks) always set their own VtxDesc/VtxAttrFmt/ChanCtrl, so skip redundant restore calls. */
    SprBatchFlush();
    SprBatchResetState();
}

static void SprBatchPushQuad(const E2SPRBATCHKEY *key, Mtx modelview, const float pos[4][2],
    const float u[4], const float v[4], u8 r, u8 g, u8 b, u8 a)
{
    s32 k;

    if(Hu3DDrawLessGet() & 16) {
        /* nothing of it can be seen: every texel fails the "alpha >= 1" test, or the quad is outside the picture or its scissor box */
        float x0 = 1.0e9f, x1 = -1.0e9f, y0 = 1.0e9f, y1 = -1.0e9f;
        if(a == 0) {
            return;
        }
        for(k = 0; k < 4; k++) {
            float x = modelview[0][0]*pos[k][0] + modelview[0][1]*pos[k][1] + modelview[0][3];
            float y = modelview[1][0]*pos[k][0] + modelview[1][1]*pos[k][1] + modelview[1][3];
            if(x < x0) x0 = x;
            if(x > x1) x1 = x;
            if(y < y0) y0 = y;
            if(y > y1) y1 = y;
        }
        if(x1 <= x0 || y1 <= y0 || x1 <= -PortWsPad() || x0 >= HU_DISP_WIDTH+PortWsPad() || y1 <= 0.0f || y0 >= HU_DISP_HEIGHT
            || key->scissorW <= 0 || key->scissorH <= 0) {
            return;
        }
    }
    if(e2SprBatchVtxN > 0 && (e2SprBatchVtxN + 4 > E2_SPR_BATCH_MAX_VERTS || !SprBatchKeyEqual(&e2SprBatchKey, key))) {
        SprBatchFlush();
    }
    if(e2SprBatchVtxN == 0) {
        e2SprBatchKey = *key;
    }
    for(k = 0; k < 4; k++) {
        E2SPRBATCHVTX *vtx = &e2SprBatchVb[e2SprBatchVtxN++];
        float px = pos[k][0];
        float py = pos[k][1];
        vtx->x = modelview[0][0]*px + modelview[0][1]*py + modelview[0][3];
        vtx->y = modelview[1][0]*px + modelview[1][1]*py + modelview[1][3];
        vtx->z = modelview[2][0]*px + modelview[2][1]*py + modelview[2][3];
        vtx->u = u[k];
        vtx->v = v[k];
        vtx->r = r;
        vtx->g = g;
        vtx->b = b;
        vtx->a = a;
    }
}

static void SprBatchLayerPush(const HUSPRITE *sp, ANIMDATA *anim, const ANIMLAYER *layer, const ANIMBMP *bmp,
    s32 blendNow, s16 chanSum, GXColor color, Mtx modelview, const float pos[4][2], const float u[4], const float v[4])
{
    E2SPRBATCHKEY key;
    u8 vr = 255, vg = 255, vb = 255, va = 255;

    if(layer->alpha != 255 || chanSum != 255*4) {
        vr = color.r;
        vg = color.g;
        vb = color.b;
        va = (u8)((u16)(sp->a*layer->alpha) >> 8);
    }
    key.scissorX = sp->scissorX;
    key.scissorY = sp->scissorY;
    key.scissorW = sp->scissorW;
    key.scissorH = sp->scissorH;
    key.blend = blendNow;
    key.tex.anim = anim;
    key.tex.data = (void *)bmp->data;
    key.tex.pal = (void *)bmp->palData;
    key.tex.bmpNo = layer->bmpNo;
    key.tex.sizeX = bmp->sizeX;
    key.tex.sizeY = bmp->sizeY;
    key.tex.palNum = (s16)bmp->palNum;
    key.tex.dataFmt = bmp->dataFmt & ANIM_BMP_FMTMASK;
    key.tex.wrapS = sp->wrapS;
    key.tex.wrapT = sp->wrapT;
    key.tex.filter = ((sp->attr & HUSPR_ATTR_LINEAR) || HuSprWsCover(sp)) ? GX_LINEAR : GX_NEAR;
    SprBatchPushQuad(&key, modelview, pos, u, v, vr, vg, vb, va);
}
#endif

void HuSprDispInit(void)
{
    Mtx44 proj;
    s16 i;
#ifdef TARGET_PC
    SprBatchFlush();
#endif
    for(i=0; i<8; i++) {
        bmpNoCC[i] = NULL;
    }
    bmpCCIdx = 0;
    GXInvalidateTexAll();
#ifdef TARGET_PC
    e2SprConst = FALSE;
    e2SprOrder = FALSE;
    e2SprBlend = -1;
    e2SprNumTev = -1;
    e2SprTevColorOK = FALSE;
    e2SprBatchVtxN = 0;
    e2SprBatchFmt = FALSE;
    e2SprTexValid = FALSE;
#endif
#ifdef TARGET_PC
    /* E3 widescreen: sprites keep their 4:3 layout centred, the logical x range grows by the pad on both sides */
    MTXOrtho(proj, 0, HU_DISP_HEIGHT, -PortWsPad(), HU_DISP_WIDTH+PortWsPad(), 0, 10);
#else
    MTXOrtho(proj, 0, HU_DISP_HEIGHT, 0, HU_DISP_WIDTH, 0, 10);
#endif
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    if(RenderMode->field_rendering) {
        GXSetViewportJitter(0, 0, HU_FB_WIDTH, HU_FB_HEIGHT, 0, 1, VIGetNextField());
    } else {
        GXSetViewport(0, 0, HU_FB_WIDTH, HU_FB_HEIGHT, 0, 1);
    }
    GXSetScissor(0, 0, HU_FB_WIDTH, HU_FB_HEIGHT);
#ifdef TARGET_PC
    e2SprScissorValid = TRUE;
    e2SprScissorX = 0;
    e2SprScissorY = 0;
    e2SprScissorW = HU_FB_WIDTH;
    e2SprScissorH = HU_FB_HEIGHT;
#endif
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
}

void HuSprDisp(HUSPRITE *sp)
{
    s16 i;
    ANIMDATA *anim = sp->data;
    ANIMPAT *pat = sp->patP;
    Vec axis = {0, 0, 1};
    Mtx modelview, rot;
    s16 chanSum;
#ifdef TARGET_PC
    BOOL extendF = FALSE;
    BOOL batchF = SprBatchEnabled() && !(sp->attr & HUSPR_ATTR_FUNC) && !sp->bg;
#endif
    
#ifdef TARGET_PC
    if(!batchF) {
        SprBatchFlushAndRestore();
        GXSetScissor(sp->scissorX, sp->scissorY, sp->scissorW, sp->scissorH);
        e2SprScissorValid = TRUE;
        e2SprScissorX = sp->scissorX;
        e2SprScissorY = sp->scissorY;
        e2SprScissorW = sp->scissorW;
        e2SprScissorH = sp->scissorH;
    }
#else
    GXSetScissor(sp->scissorX, sp->scissorY, sp->scissorW, sp->scissorH);
#endif
    if(sp->attr & HUSPR_ATTR_FUNC) {
        if(sp->func) {
            HUSPRFUNC func = sp->func;
#ifdef TARGET_PC
            Hu3DSettle(HU3D_SETTLE_SPRFUNC);
            Hu3DSkinJoin(); /* a sprite function may read any vertex buffer */
#endif
            func(sp);
            HuSprDispInit();
        }
        
    } else {
        ANIMLAYER *layer;
        ANIMBMP *bgBmp;
        GXColor color;
#ifdef TARGET_PC
        s32 blendNow = (sp->attr & HUSPR_ATTR_ADDCOL) ? 1 : ((sp->attr & HUSPR_ATTR_INVCOL) ? 2 : 0);
        if(!batchF) {
            if(E2_SPR_ON() && e2SprConst) {
                if(E2_SPR_VERIFY()) {
                    u32 h = Hu3DE2GxHash();
                    E2SprConstState();
                    if(h != Hu3DE2GxHash()) {
                        Hu3DE2Stats[5]++;
                    }
                }
            } else {
                E2SprConstState();
                e2SprConst = TRUE;
            }
            {
                u32 hb = 0;
                BOOL red = (E2_SPR_ON() && blendNow == e2SprBlend);

                if(red && !E2_SPR_VERIFY()) {
                } else {
                    if(red) {
                        hb = Hu3DE2GxHash();
                    }
                    SprApplyBlend(blendNow);
                    if(red && hb != Hu3DE2GxHash()) {
                        Hu3DE2Stats[5]++;
                    }
                }
                e2SprBlend = blendNow;
            }
        }
        color.r = sp->r;
        color.g = sp->g;
        color.b = sp->b;
        color.a = sp->a;
        chanSum = color.r+color.g+color.b+color.a;
#else
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        color.r = color.g = color.b = color.a = 255;
        GXSetChanAmbColor(GX_COLOR0A0, color);
        GXSetChanMatColor(GX_COLOR0A0, color);
        color.r = sp->r;
        color.g = sp->g;
        color.b = sp->b;
        color.a = sp->a;
        chanSum = color.r+color.g+color.b+color.a;
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
        if(sp->attr & HUSPR_ATTR_ADDCOL) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        } else if(sp->attr & HUSPR_ATTR_INVCOL) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        }
#endif
        if(sp->bg) {
            ANIMPAT *bgPat;
            ANIMFRAME *bgFrame;
            bgFrame = sp->bg->bank[sp->bgBank].frame;
            bgPat = &sp->bg->pat[bgFrame->pat];
            layer = bgPat->layer;
            bgBmp = &sp->bg->bmp[layer->bmpNo];
            HuSprTexLoad(sp->bg, layer->bmpNo, 1, GX_CLAMP, GX_CLAMP, GX_NEAR);
            GXSetNumIndStages(1);
            GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_TRUE, bgBmp->sizeX*16, bgBmp->sizeY*16);
            GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP1);
            GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_16, GX_ITS_16);
            GXSetTevIndTile(GX_TEVSTAGE0, GX_INDTEXSTAGE0, 16, 16, 16, 16, GX_ITF_4, GX_ITM_0, GX_ITB_NONE, GX_ITBA_OFF);
        }
#ifndef TARGET_PC
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetZCompLoc(GX_FALSE);
#endif
        if(0 != sp->zRot) {
            MTXRotAxisDeg(rot, &axis, sp->zRot);
            MTXScale(modelview, sp->scale.x, sp->scale.y, 1.0f);
            MTXConcat(rot, modelview, modelview);
        } else {
            MTXScale(modelview, sp->scale.x, sp->scale.y, 1.0f);
        }
        mtxTransCat(modelview, sp->pos.x, sp->pos.y, 0);
        MTXConcat(*sp->groupMtx, modelview, modelview);
#ifdef TARGET_PC
        if(PortWsActive()) {
            /* WS1: the sprite's group is placed as a whole (edge anchor / fill) */
            float shift, scale;
            HuSprWsXform(sp, &shift, &scale);
            PortWsMtxPlace(modelview, shift, scale);
            if(HuSprWsCover(sp)) {
                /* a photo that covers the picture: as much larger in height as in width */
                float k = PortWsScale();
                modelview[1][0] *= k;
                modelview[1][1] *= k;
                modelview[1][3] = 240.0f+(modelview[1][3]-240.0f)*k;
            }
        }
#endif
#ifdef TARGET_PC
        if(!batchF) {
            GXLoadPosMtxImm(modelview, GX_PNMTX0);
        }
        extendF = PortWsActive() && PortWsGroupExtend((int)(((char *)sp->groupMtx-(char *)&HuSprGrpData[0].mtx)/sizeof(HUSPRGRP)));
#else
        GXLoadPosMtxImm(modelview, GX_PNMTX0);
#endif
        for(i=pat->layerNum-1; i>=0; i--) {
            float pos[4][2];
            float uvX1, uvY1, uvX2, uvY2;
            ANIMBMP *bmp;
            layer = &pat->layer[i];
            bmp = &anim->bmp[layer->bmpNo];
            if(!bmp) {
                continue;
            }
#ifdef TARGET_PC
            if(!batchF) {
                if(!(E2_SPR_ON() && e2SprOrder) || E2_SPR_VERIFY()) {
                    u32 h = Hu3DE2GxHash();
                    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
                    if(e2SprOrder && E2_SPR_ON() && h != Hu3DE2GxHash()) {
                        Hu3DE2Stats[5]++;
                    }
                    e2SprOrder = TRUE;
                }
                HuSprTexLoad(anim, layer->bmpNo, 0, sp->wrapS, sp->wrapT, ((sp->attr & HUSPR_ATTR_LINEAR) || HuSprWsCover(sp)) ? GX_LINEAR : GX_NEAR);
                {
                    BOOL colorF = (layer->alpha != 255 || chanSum != 255*4);
                    u32 key;
                    u32 h;
                    BOOL red;

                    if(colorF) {
                        color.a = (u16)(sp->a*layer->alpha) >> 8;
                        key = ((u32)color.r << 24) | ((u32)color.g << 16) | ((u32)color.b << 8) | color.a;
                        red = (E2_SPR_ON() && e2SprTevColorOK && key == e2SprTevColor);
                        h = (red && E2_SPR_VERIFY()) ? Hu3DE2GxHash() : 0;
                        if(!red || E2_SPR_VERIFY()) {
                            GXSetTevColor(GX_TEVREG0, color);
                            if(red && h != Hu3DE2GxHash()) {
                                Hu3DE2Stats[5]++;
                            }
                        }
                        e2SprTevColor = key;
                        e2SprTevColorOK = TRUE;
                    }
                    red = (E2_SPR_ON() && e2SprNumTev == (colorF ? 2 : 1));
                    h = (red && E2_SPR_VERIFY()) ? Hu3DE2GxHash() : 0;
                    if(!red || E2_SPR_VERIFY()) {
                        GXSetNumTevStages(colorF ? 2 : 1);
                        if(red && h != Hu3DE2GxHash()) {
                            Hu3DE2Stats[5]++;
                        }
                    }
                    e2SprNumTev = colorF ? 2 : 1;
                }
            }
#else
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            HuSprTexLoad(anim, layer->bmpNo, 0, sp->wrapS, sp->wrapT, (sp->attr & HUSPR_ATTR_LINEAR) ? GX_LINEAR : GX_NEAR);
            if(layer->alpha != 255 || chanSum != 255*4) {
                color.a = (u16)(sp->a*layer->alpha) >> 8;
                GXSetTevColor(GX_TEVREG0, color);
                GXSetNumTevStages(2);
            } else {
                GXSetNumTevStages(1);
            }
#endif
            if(!sp->bg) {
                pos[0][0] = layer->vtx[0]-pat->centerX;
                pos[0][1] = layer->vtx[1]-pat->centerY;
                pos[1][0] = layer->vtx[2]-pat->centerX;
                pos[1][1] = layer->vtx[3]-pat->centerY;
                pos[2][0] = layer->vtx[4]-pat->centerX;
                pos[2][1] = layer->vtx[5]-pat->centerY;
                pos[3][0] = layer->vtx[6]-pat->centerX;
                pos[3][1] = layer->vtx[7]-pat->centerY;
                if(layer->flip & ANIM_LAYER_FLIPX) {
                    uvX2 = layer->startX/(float)bmp->sizeX;
                    uvX1 = (layer->startX+layer->sizeX)/(float)bmp->sizeX;
                } else {
                    uvX1 = layer->startX/(float)bmp->sizeX;
                    uvX2 = (layer->startX+layer->sizeX)/(float)bmp->sizeX;
                }
                if(layer->flip & ANIM_LAYER_FLIPY) {
                    uvY2 = layer->startY/(float)bmp->sizeY;
                    uvY1 = (layer->startY+layer->sizeY)/(float)bmp->sizeY;
                } else {
                    uvY1 = layer->startY/(float)bmp->sizeY;
                    uvY2 = (layer->startY+layer->sizeY)/(float)bmp->sizeY;
                }
            } else {
                pos[0][0] = pos[3][0] = -(bgBmp->sizeX*16)/2;
                pos[0][1] = pos[1][1] = -(bgBmp->sizeY*16)/2;
                pos[2][0] = pos[1][0] = pos[0][0]+(bgBmp->sizeX*16);
                pos[2][1] = pos[3][1] = pos[0][1]+(bgBmp->sizeY*16);
                uvX1 = uvY1 =  1.0/(bgBmp->sizeX*16);
                uvX2 = uvY2 = 1.0f;
            }
#ifdef TARGET_PC
            {
                float u[4], v[4];
                BOOL extended = FALSE;

                u[0] = u[3] = uvX1*sp->uvScaleX;
                u[1] = u[2] = uvX2*sp->uvScaleX;
                v[0] = v[1] = uvY1*sp->uvScaleY;
                v[2] = v[3] = uvY2*sp->uvScaleY;
                if(extendF && !sp->bg && sp->zRot == 0.0f && sp->wrapS == GX_CLAMP) {
                    /* WS1: PORT_WSA_EXTEND: a full-width plate keeps its 4:3 size and its outermost texel columns are stretched out to the screen edges
                     * (for logos / solid-colour plates where stretching the whole picture would distort it) */
                    float lx = pos[0][0], rx = pos[0][0];
                    float uL = u[0], uR = u[1];
                    float mx = modelview[0][0] < 0 ? -modelview[0][0] : modelview[0][0];
                    float ext = mx > 0.0001f ? PORT_WS_PAD/mx : 0.0f;
                    s16 k;
                    for(k=1; k<4; k++) {
                        if(pos[k][0] < lx) lx = pos[k][0];
                        if(pos[k][0] > rx) rx = pos[k][0];
                    }
                    if(rx > lx && ext > 0.0f) {
                        float sl = modelview[0][0]*lx+modelview[0][3], sr = modelview[0][0]*rx+modelview[0][3];
                        float lo = sl < sr ? sl : sr, hi = sl < sr ? sr : sl;
                        BOOL extL = (lo <= 4.0f), extR = (hi >= PORT_WS_LOGICAL_W-4.0f);
                        float du = (uR-uL)/(uvX2 >= uvX1 ? 1.0f : 1.0f);
                        /* u of the quad's left (local x min) and right (local x max) vertices; pos[0],pos[3] carry uvX1, pos[1],pos[2] uvX2 */
                        float uAtMin = (pos[0][0] == lx) ? uL : uR, uAtMax = (pos[0][0] == lx) ? uR : uL;
                        float dudx = (uAtMax-uAtMin)/(rx-lx);
                        BOOL clampL = (uAtMin < 0.0001f || uAtMin > 0.9999f), clampR = (uAtMax < 0.0001f || uAtMax > 0.9999f);
                        float eL = ((modelview[0][0] > 0) ? extL : extR) && ((modelview[0][0] > 0) ? clampL : clampR) ? ext : 0.0f;   /* extension of the local-min side */
                        float eR = ((modelview[0][0] > 0) ? extR : extL) && ((modelview[0][0] > 0) ? clampR : clampL) ? ext : 0.0f;   /* of the local-max side */
                        (void)du;
                        if(eL > 0.0f || eR > 0.0f) {
                            for(k=0; k<4; k++) {
                                if(pos[k][0] == lx) {
                                    u[k] -= dudx*eL;
                                    pos[k][0] -= eL;
                                } else if(pos[k][0] == rx) {
                                    u[k] += dudx*eR;
                                    pos[k][0] += eR;
                                }
                            }
                            extended = TRUE;
                        }
                    }
                }
                if(batchF) {
                    SprBatchLayerPush(sp, anim, layer, bmp, blendNow, chanSum, color, modelview, pos, u, v);
                    continue;
                }
                if(extended) {
                    s16 k;
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for(k=0; k<4; k++) {
                        GXPosition3f32(pos[k][0], pos[k][1], 0);
                        GXTexCoord2f32(u[k], v[k]);
                    }
                    GXEnd();
                    continue;
                }
            }
#endif
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(pos[0][0], pos[0][1], 0);
            GXTexCoord2f32(uvX1*sp->uvScaleX, uvY1*sp->uvScaleY);
            GXPosition3f32(pos[1][0], pos[1][1], 0);
            GXTexCoord2f32(uvX2*sp->uvScaleX, uvY1*sp->uvScaleY);
            GXPosition3f32(pos[2][0], pos[2][1], 0);
            GXTexCoord2f32(uvX2*sp->uvScaleX, uvY2*sp->uvScaleY);
            GXPosition3f32(pos[3][0], pos[3][1], 0);
            GXTexCoord2f32(uvX1*sp->uvScaleX, uvY2*sp->uvScaleY);
            GXEnd();
        }
        if(sp->bg) {
            GXSetNumIndStages(0);
            GXSetTevDirect(GX_TEVSTAGE0);
            GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        }
    }
}

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter)
{
    GXTexObj texObj;
    GXTlutObj tlutObj;
    ANIMBMP *bmp = &anim->bmp[bmpNo];
    s16 sizeX = bmp->sizeX;
    s16 sizeY = bmp->sizeY;
#ifdef TARGET_PC
    E2SPRTEX *e2Ent = NULL;

    memset(&texObj, 0, sizeof(texObj));
    memset(&tlutObj, 0, sizeof(tlutObj));
    if(texMapId == 0) {
        if(!e2SprInFlush && (e2SprBatchVtxN > 0 || e2SprBatchFmt)) {
            SprBatchFlushAndRestore();
        }
        e2SprTexValid = FALSE;
    }
    if(Hu3DDrawOpt & 0x4) {
        u32 fmt = bmp->dataFmt & ANIM_BMP_FMTMASK;
        e2Ent = &e2SprTexCache[((((uintptr_t)anim >> 4) + bmpNo * 7 + texMapId * 3) ^ ((uintptr_t)bmp->data >> 5)) & 255];
        if(e2Ent->anim == anim && e2Ent->bmpNo == bmpNo && e2Ent->texMapId == texMapId && e2Ent->data == (void *)bmp->data
            && e2Ent->pal == (void *)bmp->palData && e2Ent->sizeX == sizeX && e2Ent->sizeY == sizeY && e2Ent->palNum == (s16)bmp->palNum
            && e2Ent->dataFmt == fmt && e2Ent->wrapS == (s32)wrapS && e2Ent->wrapT == (s32)wrapT && e2Ent->filter == (s32)filter) {
            Hu3DE2Stats[2]++;
            if(e2Ent->hasTlut) {
                GXLoadTlut(&e2Ent->tlut, texMapId);
            }
            GXLoadTexObj(&e2Ent->tex, texMapId);
            return;
        }
        Hu3DE2Stats[3]++;
    }
#endif
    switch(bmp->dataFmt & ANIM_BMP_FMTMASK) {
        case ANIM_BMP_RGBA8:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_RGBA8, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_RGB565:
        case ANIM_BMP_RGB5A3:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_RGB5A3, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_C8:
            GXInitTlutObj(&tlutObj, bmp->palData, GX_TL_RGB5A3, bmp->palNum);
            GXLoadTlut(&tlutObj, texMapId);
            GXInitTexObjCI(&texObj,bmp->data, sizeX, sizeY, GX_TF_C8, wrapS, wrapT, GX_FALSE, texMapId);
            break;
            
        case ANIM_BMP_C4:
            GXInitTlutObj(&tlutObj, bmp->palData, GX_TL_RGB5A3, bmp->palNum);
            GXLoadTlut(&tlutObj, texMapId);
            GXInitTexObjCI(&texObj,bmp->data, sizeX, sizeY, GX_TF_C4, wrapS, wrapT, GX_FALSE, texMapId);
            break;
            
        case ANIM_BMP_IA8:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_IA8, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_IA4:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_IA4, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_I8:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_I8, wrapS, wrapT, GX_FALSE);
            break;
        
        case ANIM_BMP_I4:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_I4, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_A8:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_CTF_A8, wrapS, wrapT, GX_FALSE);
            break;
            
        case ANIM_BMP_CMPR:
            GXInitTexObj(&texObj, bmp->data, sizeX, sizeY, GX_TF_CMPR, wrapS, wrapT, GX_FALSE);
            break;
            
        default:
#ifdef TARGET_PC
            return;
#endif
            break;
    }
    GXInitTexObjLOD(&texObj, filter, filter, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
#ifdef TARGET_PC
    if(e2Ent) {
        u32 fmt = bmp->dataFmt & ANIM_BMP_FMTMASK;

        e2Ent->anim = anim;
        e2Ent->bmpNo = bmpNo;
        e2Ent->texMapId = texMapId;
        e2Ent->data = (void *)bmp->data;
        e2Ent->pal = (void *)bmp->palData;
        e2Ent->sizeX = sizeX;
        e2Ent->sizeY = sizeY;
        e2Ent->palNum = (s16)bmp->palNum;
        e2Ent->dataFmt = fmt;
        e2Ent->wrapS = (s32)wrapS;
        e2Ent->wrapT = (s32)wrapT;
        e2Ent->filter = (s32)filter;
        e2Ent->hasTlut = (fmt == ANIM_BMP_C8 || fmt == ANIM_BMP_C4);
        e2Ent->tex = texObj;
        if(e2Ent->hasTlut) {
            e2Ent->tlut = tlutObj;
        }
    }
#endif
    GXLoadTexObj(&texObj, texMapId);
}

void HuSprExecLayerInit(void)
{
    s16 i;
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        HuSprLayer[i].layer = -1;
    }
}

void HuSprExecLayerCameraSet(s16 drawNo, s16 camera, s16 layer)
{
    s16 i;
    
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        if(-1 == HuSprLayer[i].layer) {
            break;
        }
    }
    if(i == HU3D_LAYER_HOOK_MAX) {
        return;
    }
    HuSprLayer[i].layer = layer;
    HuSprLayer[i].camera = camera;
    HuSprLayer[i].drawNo = drawNo;
    Hu3DLayerHookSet(layer, HuSprLayerHook);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)HuSprLayerHook); /* draws sprites; a sprite function waits itself */
#endif
}

void HuSprExecLayerSet(s16 drawNo, s16 layer)
{
    s16 i;
    
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        if(-1 == HuSprLayer[i].layer) {
            break;
        }
    }
    if(i == HU3D_LAYER_HOOK_MAX) {
        return;
    }
    HuSprLayer[i].layer = layer;
    HuSprLayer[i].camera = -1;
    HuSprLayer[i].drawNo = drawNo;
    Hu3DLayerHookSet(layer, HuSprLayerHook);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)HuSprLayerHook); /* draws sprites; a sprite function waits itself */
#endif
}

static void HuSprLayerHook(short layer)
{
    s16 i;
    for(i=0; i<HU3D_LAYER_HOOK_MAX; i++) {
        if(layer == HuSprLayer[i].layer) {
            break;
        }
    }
    if(i == HU3D_LAYER_HOOK_MAX) {
        return;
    }
    if((Hu3DCameraBit & HuSprLayer[i].camera) == 0) {
        return;
    }
    HuSprDispInit();
    HuSprExec(HuSprLayer[i].drawNo);
#ifdef TARGET_PC
    SprBatchFlush();
#endif
}
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
// NOTE: math.h is deliberately not pulled in here; its inline sqrtf emits extra weak rodata
// that the original object does not have. sin() is declared by hand instead.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);

#include "REL/storyresultdll.h"

#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"

#define TOUEI_FB_W 80
#define TOUEI_FB_H 80

static void ToueiFBCopy(s16 layerNo);
static void RankGlowHook(s16 layerNo);
static void ToueiMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

static char *ToueiCenterObj[15] = {
    "root_head",
    "root_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
    "ske_head",
};

static float ToueiCenterOfsY[13] = {
    15.0f,
    18.0f,
    12.0f,
    20.0f,
    15.0f,
    6.0f,
    15.0f,
    20.0f,
    10.0f,
    15.0f,
    15.0f,
    15.0f,
    15.0f,
};

float CapsuleGlowTPLvl;
static s16 ToueiNo;
static HuVecF ToueiFbCopyPos;
static void *RankGlowCopyBuf;
static void *ToueiFbCopyBuf;

void ToueiDispInit(void)
{
    s16 charNo;
    HuVecF pos3D;
    HuVecF pos2D;
    s16 posX;
    s16 posY;

    charNo = GwPlayerConf[0].charNo;
    ToueiFbCopyBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(TOUEI_FB_W, TOUEI_FB_H, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    Hu3DModelObjPosGet(CharMdlId, ToueiCenterObj[charNo], &pos3D);
    pos3D.y += ToueiCenterOfsY[charNo];
    Hu3D3Dto2D(&pos3D, 1, &pos2D);
#ifdef TARGET_PC
    posX = PortWsEfbX(pos2D.x);
#else
    posX = pos2D.x * (640.0 / 576.0);
#endif
    posY = pos2D.y;
    posX &= 0xFFFE;
    posY &= 0xFFFE;
    ToueiFbCopyPos.x = posX;
    ToueiFbCopyPos.y = posY;
    Hu3DModelMatHookSet(CapsuleMdlId, ToueiMatHook);
    RankGlowCopyBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0), HU_MEMNUM_OVL);
    Hu3DLayerHookSet(8, ToueiFBCopy);
    CapsuleGlowTPLvl = 0.0f;
    Hu3DLayerHookSet(10, RankGlowHook);
}

static void ToueiFBCopy(s16 layerNo)
{
    if (Hu3DCameraNo == 0) {
        Hu3DFbCopyExec(ToueiFbCopyPos.x - (TOUEI_FB_W / 2), ToueiFbCopyPos.y - (TOUEI_FB_H / 2), TOUEI_FB_W, TOUEI_FB_H, GX_TF_RGB565, 0, ToueiFbCopyBuf);
        DispZClear();
        ToueiNo = 0;
    }
}

static void RankGlowHook(s16 layerNo)
{
    Mtx44 proj;
    Mtx modelview;
    GXColor color;
    HU3DCAMERA *cameraP = Hu3DCamera;

    {
        if (Hu3DCameraNo == 1) {
            Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGBA8, 0, RankGlowCopyBuf);
            DispZClear();
        } else if (Hu3DCameraNo == 2) {
            C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
            GXSetProjection(proj, GX_ORTHOGRAPHIC);
            GXSetViewport(0, 0, 640, 480, 0, 1);
            GXSetScissor(0, 0, 640, 480);
            GXSetNumTexGens(1);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
            // ORIGINAL BUG: color.r/g/b are never initialized, only alpha is set
            color.a = 255.0f * CapsuleGlowTPLvl;
            GXSetTevColor(GX_TEVREG0, color);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetNumTevStages(1);
            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetNumChans(1);
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
            GXSetZCompLoc(GX_FALSE);
            PSMTXIdentity(modelview);
            GXLoadPosMtxImm(modelview, GX_PNMTX0);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            Hu3DTexLoad(RankGlowCopyBuf, 640, 480, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE, GX_TEXMAP0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition2f32(0.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition2f32(640.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition2f32(640.0f, 480.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition2f32(0.0f, 480.0f);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
}

// NONMATCHING: ~98%, the operand order of the `fov * 0.5f` multiply is swapped (same issue as partyresultdll/toueidisp.c)
void DispZClear(void)
{
    HU3DCAMERA *cameraP = &Hu3DCamera[0];
    Mtx44 proj;
    Mtx modelview;
    Vec pos;
    Vec target;
    Vec up;
    GXColor color;

    C_MTXPerspective(proj, cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
    GXSetViewport(0, 0, 640, 480, 0, 1);
    GXSetScissor(0, 0, 640, 480);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    color.r = color.g = color.b = 0;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_GEQUAL, 0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);

    pos.x = pos.y = pos.z = 0;
    target.x = target.y = 0;
    target.z = -100;
    up.x = up.z = 0;
    up.y = 1;
    C_MTXLookAt(modelview, &pos, &up, &target);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    pos.x = 1.2f * (10000 * -sin(cameraP->fov * 0.5f));
#ifdef TARGET_PC
    pos.x *= PortWsCoverScale(); /* cover the side areas of a wide picture too */
#endif
    pos.y = (1 / 1.2f) * (10000 * -sin(cameraP->fov * 0.5f));
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-pos.x, -pos.y, -10000);
    GXPosition3f32(pos.x, -pos.y, -10000);
    GXPosition3f32(pos.x, pos.y, -10000);
    GXPosition3f32(-pos.x, pos.y, -10000);
}

static void ToueiMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    GXTexObj texObj;
    GXColor color = { 32, 32, 32, 128 };
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];

    GXInitTexObj(&texObj, ToueiFbCopyBuf, TOUEI_FB_W, TOUEI_FB_H, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    ToueiNo++;
}

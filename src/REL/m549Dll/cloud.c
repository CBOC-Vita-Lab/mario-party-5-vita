#define _MATH_H
#include "REL/m549Dll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/pass_reuse.h"
#endif

#include "game/hu3d.h"
#include "game/memory.h"
#include "game/data.h"
#include "game/object.h"
#include "game/sprite.h"

void fn_1_11694(s16 layerNo);
void fn_1_1172C(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

f32 lbl_1_data_510[6] = { 0.03f, 0.0f, 0.02f, 0.0f, 0.04f, 0.02f };

static f32 lbl_1_bss_15F8;
static ANIMDATA *lbl_1_bss_15FC;
static ANIMDATA *lbl_1_bss_1600;
static void *lbl_1_bss_1604;

void fn_1_115A8(M549Work *work)
{
    s32 i;

    Hu3DLayerHookSet(8, fn_1_11694);
    lbl_1_bss_1604 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_1600 = HuSprAnimRead(HuDataSelHeapReadNum(0x6B0019, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_15FC = HuSprAnimRead(HuDataSelHeapReadNum(0x21000C, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 10; i++) {
        Hu3DModelMatHookSet(work->models[i + 5].modelId, fn_1_1172C);
    }
}

#ifdef TARGET_PC
static Mtx copySeenMtx;
#endif
void fn_1_11694(s16 layerNo)
{
    if ((Hu3DCameraBit & 2) != 0) {
#ifdef TARGET_PC
        static PortPassKeep keep;
        static Mtx kept;
        PSMTXCopy(Hu3DCameraMtx, copySeenMtx);
        if (!PortCopyReuse(&keep, copySeenMtx, kept)) /* every second picture: the copy of the last one, where it was seen then */
#endif
        {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(lbl_1_bss_1604, GX_FALSE);
        }
        lbl_1_bss_15F8 -= 0.002f;
    }
}

void fn_1_1172C(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    Mtx tmp;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;
    GXTexObj texObj;
    GXColor color = { 0x10, 0x10, 0x10, 0x00 };
    HU3DCAMERA *camera = Hu3DCamera;

    GXInitTexObj(&texObj, lbl_1_bss_1604, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_bss_1600, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_15FC, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, camera->fov, PortWsViewAspect(1.3333334f, camera->viewportX, camera->viewportY, camera->viewportW, camera->viewportH), 0.5f, -0.5f, 0.5f, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, camera->fov, 1.3333334f, 0.5f, -0.5f, 0.5f, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, tmp);
#ifdef TARGET_PC
    PSMTXConcat(lightMtx, Hu3DCameraNo == 1 ? copySeenMtx : Hu3DCameraMtx, texMtx);
#else
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
#endif
    PSMTXConcat(texMtx, tmp, texMtx);
    GXLoadTexMtxImm(texMtx, 0x21, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x21, GX_FALSE, 0x7D);
    PSMTXTrans(tmp, 0.0f, lbl_1_bss_15F8, 0.0f);
    PSMTXScale(scaleMtx, 0.8f, 0.8f, 1.0f);
    PSMTXConcat(scaleMtx, tmp, texMtx);
    GXLoadTexMtxImm(texMtx, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_data_510, -1);
}

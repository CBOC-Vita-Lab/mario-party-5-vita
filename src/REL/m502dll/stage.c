#define _MATH_H
#include "REL/m502dll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/pass_reuse.h"
#endif

#include "game/hu3d.h"
#include "game/object.h"
#include "string.h"

// TODO(shared header): include/game/sprite.h has HuSprTexLoad commented out
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

extern M502Game *lbl_1_data_0; // m502.c
extern s32 lbl_1_data_B60[8]; // camera.c

void fn_1_21B8(M502Stage *stage, s32 idx, M502Slot *slot);
void fn_1_2704(M502Stage *stage);
void fn_1_27A8(M502Stage *stage);
void fn_1_27AC(s16 layerNo);
static void fn_1_2878(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);
void fn_1_2E08(M502Stage *stage, float rise);
void fn_1_3298(M502Stage *stage);
void fn_1_3380(float speed);
void fn_1_3390(HU3DDRAWOBJ *drawObj);

s16 lbl_1_data_B80[4] = { 0, 1, 2, 3 };
s16 lbl_1_data_B88[8] = { 4, 5, 6, 7, 8, 9, 10, 11 };
char *lbl_1_data_C00[8] = {
    "model-hasira", "model-kabe00", "model-kabe01", "model-kabe02", "model-kabe04", "model-yuka00", "model-yuka01", "model-yuka02",
};
float lbl_1_data_C20[6] = { 0.03f, 0.0f, 0.0f, 0.0f, 0.04f, 0.0f };

float lbl_1_bss_5038;
float lbl_1_bss_503C;
float lbl_1_bss_5040;
s32 lbl_1_bss_5044;

void fn_1_21B8(M502Stage *stage, s32 idx, M502Slot *slot)
{
    s16 *models;
    s32 i;
    s16 mdl;

    models = (s16 *)&slot->game->res;
    memset(stage, 0, sizeof(M502Stage));
    stage->slot = slot;
    stage->scrollSpeed = 0.002f;
    for (i = 0; i < 4; i++) {
        mdl = Hu3DModelLink(models[lbl_1_data_B80[i]]);
        stage->model[i] = mdl;
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, lbl_1_data_B60[idx]);
        Hu3DModelLayerSet(mdl, 1);
        Hu3DModelAttrReset(mdl, 1);
    }
    for (i = 0; i < 8; i++) {
        stage->modelNo[i] = lbl_1_data_B88[i];
        stage->modelName[i] = lbl_1_data_C00[i];
    }
    for (i = 0; i < 5; i++) {
        stage->pillar[i] = Hu3DModelLink(models[i + 0x81]);
        Hu3DModelAttrSet(stage->pillar[i], 1);
        Hu3DModelAttrSet(stage->pillar[i], 0x40000001);
        Hu3DModelPosSet(stage->pillar[i], 300.0f * (float)i - 622.5f, -9300.0f, -5.0f);
        Hu3DModelRotSet(stage->pillar[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(stage->pillar[i], lbl_1_data_B60[idx + 4]);
        Hu3DModelLayerSet(stage->pillar[i], 4);
        Hu3DModelMatHookSet(stage->pillar[i], fn_1_2878);
        Hu3DModelAttrReset(stage->pillar[i], 1);
    }
    for (i = 0; i < 3; i++) {
        stage->splash[i] = Hu3DModelLink(models[i + 0x86]);
        Hu3DModelAttrSet(stage->splash[i], 1);
        Hu3DModelAttrSet(stage->splash[i], 0x40000001);
        Hu3DModelPosSet(stage->splash[i], 300.0f * (float)i - 600.5f, -9300.0f, -5.0f);
        Hu3DModelScaleSet(stage->splash[i], 1.3f, 0.0f, 1.0f);
        Hu3DModelRotSet(stage->splash[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(stage->splash[i], lbl_1_data_B60[idx + 4]);
        Hu3DModelLayerSet(stage->splash[i], 4);
    }
    stage->core = models[idx + 0x89];
    Hu3DModelAttrSet(stage->core, 1);
    Hu3DMotionShapeSpeedSet(stage->core, 0.0f);
    Hu3DMotionShapeTimeSet(stage->core, 0.01f);
    Hu3DModelScaleSet(stage->core, 1.0f, 1.0f, 1.0f);
    Hu3DModelRotSet(stage->core, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(stage->core, lbl_1_data_B60[idx + 4]);
    Hu3DModelLayerSet(stage->core, 4);
}

void fn_1_2704(M502Stage *stage)
{
    s32 i;
    s16 mdl;

    for (i = 0; i < 5; i++) {
        Hu3DModelKill(stage->pillar[i]);
        stage->pillar[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        mdl = stage->model[i];
        Hu3DModelKill(mdl);
    }
    memset(stage, 0, sizeof(M502Stage));
}

void fn_1_27A8(M502Stage *stage)
{
}

void fn_1_27AC(s16 layerNo)
{
    HU3DWATER *water = &Hu3DWaterData;
    s32 paused;

    if ((Hu3DCameraBit & 8) != 0) {
#ifdef TARGET_PC
        static PortPassKeep keep;
        static Mtx kept;
        Mtx seen;
        PSMTXCopy(Hu3DCameraMtx, seen);
        if (!PortCopyReuse(&keep, seen, kept)) /* every second picture (the cameras stand still) */
#endif
        {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(lbl_1_data_0->res.buf, GX_FALSE);
        }
        if ((paused = omUPauseFlag + omPauseChk()) == 0) {
            lbl_1_bss_5038 += 0.002f;
        }
    }
}

static void fn_1_2878(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    Mtx tmp;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;
    GXTexObj texObj;
    GXColor color = { 0x40, 0x40, 0x40, 0x18 };
    s32 paused;
    HU3DCAMERA *camera;
    M502Stage *stage;
    float lightY;

    camera = &Hu3DCamera[Hu3DCameraNo];
    stage = &lbl_1_data_0->slots[Hu3DCameraNo - 4].stage;
    if ((paused = omUPauseFlag + omPauseChk()) == 0) {
        stage->scrollY += stage->scrollSpeed;
    }
    GXInitTexObj(&texObj, lbl_1_data_0->res.buf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_data_0->res.anim1, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_data_0->res.anim2, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    lightY = 0.125 + 0.25 * (Hu3DCameraNo - 4);
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, camera->fov, PortWsViewAspect(1.3333334f, camera->viewportX, camera->viewportY, camera->viewportW, camera->viewportH), 0.5f, -0.5f, lightY, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, camera->fov, 1.3333334f, 0.5f, -0.5f, lightY, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, tmp);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, tmp, texMtx);
    GXLoadTexMtxImm(texMtx, 0x21, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x21, GX_FALSE, 0x7D);
    PSMTXTrans(tmp, 0.5f * lbl_1_bss_5038, 0.25f * stage->scrollY, 0.0f);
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
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_data_C20, -1);
}

void fn_1_2E08(M502Stage *stage, float rise)
{
    s32 splashTbl[4] = { 0, 1, 2, 1 };
    s32 col;

    col = stage->slot->player.col + 1;
    switch (stage->state) {
        case 0:
            stage->scaleX = 1.0f;
            stage->scaleY = 1.0f;
            stage->splashScaleY = 0.0f;
            stage->riseY = 0.0f;
            stage->state++;
            stage->splashIdx = 0;
            lbl_1_bss_5044 = 0;
            Hu3DModelAttrReset(stage->splash[splashTbl[stage->splashIdx]], 1);
            return;
        case 1:
            lbl_1_bss_5044 = (lbl_1_bss_5044 + 1) & 1;
            stage->scaleY += rise;
            if (stage->scaleY > 6.0f) {
                stage->scaleY = 6.0f;
                stage->state++;
            }
            stage->scrollSpeed = 0.002f + 0.003f * (stage->scaleY - 1.0f);
            if (stage->scaleY < 3.0f) {
                stage->splashScaleY = 1.2f * (stage->scaleY - 1.0f) * 0.5f;
            } else {
                stage->splashScaleY = 1.2f;
            }
            if (stage->scaleY > 1.0f) {
                stage->scaleX = 1.1f;
            }
            if (stage->scaleY > 2.0f) {
                stage->scaleX = 1.2f;
            }
            if (stage->scaleY > 3.0f) {
                stage->scaleX = 1.3f;
            }
            stage->riseY = 300.0 * (stage->scaleY - 1.0);
            Hu3DModelPosSet(stage->pillar[col], 300.0f * (float)col - 622.5f, -9300.0f + stage->riseY, 5.0f);
            Hu3DModelScaleSet(stage->pillar[col], stage->scaleX, stage->scaleY, 1.0f);
            if (lbl_1_bss_5044 != 0) {
                Hu3DModelAttrSet(stage->splash[splashTbl[stage->splashIdx]], 1);
                stage->splashIdx = (stage->splashIdx + 1) & 3;
                Hu3DModelAttrReset(stage->splash[splashTbl[stage->splashIdx]], 1);
            }
            Hu3DModelPosSet(stage->splash[splashTbl[stage->splashIdx]], 300.0f * (float)col - 600.0f, (-9300.0f + stage->riseY) - 2.0f, 5.0f);
            Hu3DModelScaleSet(stage->splash[splashTbl[stage->splashIdx]], 1.3f, stage->splashScaleY, 1.0f);
            return;
        case 2:
            break;
    }
}

void fn_1_3298(M502Stage *stage)
{
    s32 col;

    col = stage->slot->player.col + 1;
    switch (stage->state2) {
        case 0:
            Hu3DModelAttrReset(stage->core, 1);
            Hu3DMotionShapeSpeedSet(stage->core, 1.0f);
            Hu3DModelPosSet(stage->core, 300.0f * (float)col - 600.0f, -9301.0f, 0.0f);
            stage->state2++;
        case 1:
            break;
    }
}

void fn_1_3380(float speed)
{
    lbl_1_bss_5040 = speed;
}

void fn_1_3390(HU3DDRAWOBJ *drawObj)
{
    Mtx tmp;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;
    GXTexObj texObj;
    GXColor color = { 0x60, 0x60, 0x60, 0x09 };
    s32 paused;
    HU3DCAMERA *camera;
    float lightY;

    camera = &Hu3DCamera[Hu3DCameraNo];
    if ((paused = omUPauseFlag + omPauseChk()) == 0) {
        lbl_1_bss_503C += lbl_1_bss_5040;
    }
    GXInitTexObj(&texObj, lbl_1_data_0->res.buf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_data_0->res.anim1, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_data_0->res.anim2, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    lightY = 0.5 + (float)(Hu3DCameraNo - 4);
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, camera->fov, PortWsViewAspect(1.3333334f, camera->viewportX, camera->viewportY, camera->viewportW, camera->viewportH), 0.5f, -0.5f, lightY, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, camera->fov, 1.3333334f, 0.5f, -0.5f, lightY, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, tmp);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, tmp, texMtx);
    GXLoadTexMtxImm(texMtx, 0x21, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x21, GX_FALSE, 0x7D);
    PSMTXTrans(tmp, 0.0f, lbl_1_bss_503C, 0.0f);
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
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_data_C20, -1);
}

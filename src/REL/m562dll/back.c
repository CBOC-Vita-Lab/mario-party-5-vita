#define _MATH_H
#include "REL/m562dll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif

#include "game/frand.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "string.h"

extern double sin(double x);

// TODO(shared header): include/game/sprite.h has HuSprTexLoad commented out
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

void fn_1_3808(M562Back *back, M562Work *work);
void fn_1_41B4(M562Back *back);
void fn_1_427C(M562Back *back);
void fn_1_4404(M562Back *back, s16 mdl, s16 *state, s16 *wait);
void fn_1_4748(M562Back *back, s16 stage, float t);
void fn_1_508C(void);
void fn_1_51C4(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

// Sun / flare positions and sizes per stage (position, then scale)
Vec lbl_1_data_60 = { 0.0f, -4000.0f, -26000.0f };
float lbl_1_data_6C = 25.0f;
Vec lbl_1_data_70 = { 0.0f, -2600.0f, -26000.0f };
float lbl_1_data_7C = 40.0f;
Vec lbl_1_data_80 = { 0.0f, -3300.0f, -26000.0f };
float lbl_1_data_8C = 50.0f;
Vec lbl_1_data_90 = { 0.0f, -3300.0f, -26000.0f };
float lbl_1_data_9C = 60.0f;
Vec lbl_1_data_A0 = { 0.0f, -3300.0f, -26000.0f };
float lbl_1_data_AC = 80.0f;
float lbl_1_data_B0[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.01f, 0.0f };

float lbl_1_bss_7810;
float lbl_1_bss_7814[3]; // unused tail of the original .bss object (size 0x10)

void fn_1_3808(M562Back *back, M562Work *work)
{
    M562Work *w = work;
    Vec *pp;
    M562Camera *camera = &w->camera[0];
    s16 mdl;

    memset(back, 0, sizeof(M562Back));
    back->work = work;
    mdl = Hu3DModelCreateData(0x750008);
    back->mdlC = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    mdl = Hu3DModelCreateData(0x750009);
    back->mdlE = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    mdl = Hu3DModelCreateData(0x75000A);
    back->mdl10 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x75000B);
    back->mdl12 = mdl;
    Hu3DModelPosSet(mdl, -680.0f, 370.0f, -2100.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot16 = Hu3DJointMotionData(mdl, 0x75002B);
    Hu3DMotionSet(mdl, back->mot16);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x75000C);
    back->mdl14 = mdl;
    Hu3DModelPosSet(mdl, 680.0f, 370.0f, -2100.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot18 = Hu3DJointMotionData(mdl, 0x75002C);
    Hu3DMotionSet(mdl, back->mot18);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    {
        Vec pos = { 0.0f, -50.0f, -1700.0f };
        pp = &pos;
        *(Vec *)&back->unk34 = *pp;
    }
    back->bobTime = 0;
    back->unk30 = 1;
    mdl = Hu3DModelCreateData(0x75000D);
    back->mdl1A = mdl;
    Hu3DModelPosSet(mdl, back->unk34, back->unk38, back->unk3C);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelMatHookSet(mdl, fn_1_51C4);
    mdl = Hu3DModelCreateData(0x75000E);
    back->mdl1C = mdl;
    Hu3DModelPosSet(mdl, back->unk34, back->unk38, back->unk3C);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DMotionSpeedSet(mdl, 0.25f);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot1E = Hu3DJointMotionData(mdl, 0x75005F);
    Hu3DMotionSet(mdl, back->mot1E);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x75000F);
    back->mdl20 = mdl;
    Hu3DModelPosSet(mdl, back->unk34, back->unk38, back->unk3C);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot22 = Hu3DJointMotionData(mdl, 0x750060);
    Hu3DMotionSet(mdl, back->mot22);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750010);
    back->mdl40 = mdl;
    Hu3DModelPosSet(mdl, lbl_1_data_60.x, lbl_1_data_60.y, lbl_1_data_60.z);
    Hu3DModelRotSet(mdl, 37.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 25.0f, 25.0f, 25.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    back->mot42 = Hu3DJointMotionData(mdl, 0x75005C);
    Hu3DMotionSet(mdl, back->mot42);
    Hu3DMotionSpeedSet(mdl, 0.25f);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750011);
    back->mdl44 = mdl;
    Hu3DModelPosSet(mdl, lbl_1_data_60.x, lbl_1_data_60.y, lbl_1_data_60.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot48 = Hu3DJointMotionData(mdl, 0x75005D);
    Hu3DMotionSet(mdl, back->mot48);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750012);
    back->mdl46 = mdl;
    Hu3DModelPosSet(mdl, lbl_1_data_60.x, lbl_1_data_60.y, lbl_1_data_60.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    back->mot4A = Hu3DJointMotionData(mdl, 0x75005E);
    Hu3DMotionSet(mdl, back->mot4A);
    Hu3DModelAttrReset(mdl, 0x40000001);
    back->flareScale = 40.0f;
    back->flareWait = 60;
}

void fn_1_41B4(M562Back *back)
{
    Hu3DMotionKill(back->mot4A);
    Hu3DModelKill(back->mdl46);
    Hu3DMotionKill(back->mot48);
    Hu3DModelKill(back->mdl44);
    Hu3DMotionKill(back->mot42);
    Hu3DModelKill(back->mdl40);
    Hu3DMotionKill(back->mot22);
    Hu3DModelKill(back->mdl20);
    Hu3DMotionKill(back->mot1E);
    Hu3DModelKill(back->mdl1C);
    Hu3DModelKill(back->mdl1A);
    Hu3DMotionKill(back->mot18);
    Hu3DModelKill(back->mdl14);
    Hu3DMotionKill(back->mot16);
    Hu3DModelKill(back->mdl12);
    Hu3DModelKill(back->mdl10);
    Hu3DModelKill(back->mdlE);
    Hu3DModelKill(back->mdlC);
    memset(back, 0, sizeof(M562Back));
}

void fn_1_427C(M562Back *back)
{
    M562Work *work = back->work;
    Vec pos;
    float t;

    fn_1_4404(back, back->mdl44, &back->state4C, &back->wait50);
    fn_1_4404(back, back->mdl46, &back->state4E, &back->wait52);
    if (work->stage != 4) {
        t = (float)(back->bobTime % 400) / 400.0f;
        pos.x = back->unk34;
        pos.y = back->unk38 + 30.0 * sin(3.141592653589793 * (360.0f * t) / 180.0);
        pos.z = back->unk3C;
        Hu3DModelPosSet(back->mdl1A, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(back->mdl1C, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(back->mdl20, pos.x, pos.y, pos.z);
        if (back->unk30 != 0) {
            back->bobTime++;
        }
    }
}

// Flare animation: wait a random time, then spawn at a random angle, play the motion once, hide
void fn_1_4404(M562Back *back, s16 mdl, s16 *state, s16 *wait)
{
    float rnd;
    float maxTime;
    Mtx m2;
    Mtx m1;

    switch (*state) {
        case 0:
            *wait = back->flareWait / 2 + frand() % back->flareWait;
            *state = 1;
            break;
        case 1:
            if ((*wait)-- <= 0) {
                rnd = (float)(frand() % 10000) / 10000.0f;
                PSMTXScale(m2, 1.0f, 1.0f, 1.0f);
                PSMTXTrans(m2, 0.0f, 0.0f, 0.0f);
                PSMTXRotRad(m1, 'X', 0.7853982f);
                PSMTXConcat(m1, m2, m2);
                PSMTXRotRad(m1, 'Y', 0.017453292f * (360.0f * rnd - 180.0f));
                PSMTXConcat(m1, m2, m2);
                PSMTXRotRad(m1, 'X', 0.6457718f);
                PSMTXConcat(m1, m2, m2);
                PSMTXCopy(m2, Hu3DData[mdl].mtx);
                rnd = (float)(frand() % 10000) / 10000.0f;
                rnd = 0.5f + 0.5f * rnd;
                Hu3DModelScaleSet(mdl, rnd * back->flareScale, rnd * back->flareScale, rnd * back->flareScale);
                Hu3DMotionTimeSet(mdl, 0.0f);
                Hu3DModelAttrReset(mdl, 1);
                *wait = 0;
                *state = 2;
            }
            break;
        case 2:
            maxTime = Hu3DMotionMaxTimeGet(mdl);
            if (Hu3DMotionTimeGet(mdl) >= maxTime) {
                Hu3DModelAttrSet(mdl, 1);
                *wait = 0;
                *state = 0;
            }
            break;
    }
}

// Sun and flare layout blended from the previous stage's values (t = 0) to this one's (t = 1)
void fn_1_4748(M562Back *back, s16 stage, float t)
{
    Vec pos;
    float scale;

    switch (stage) {
        case 0:
            pos.x = lbl_1_data_60.x * t + lbl_1_data_90.x * (1.0f - t);
            pos.y = lbl_1_data_60.y * t + lbl_1_data_90.y * (1.0f - t);
            pos.z = lbl_1_data_60.z * t + lbl_1_data_90.z * (1.0f - t);
            scale = lbl_1_data_6C * t + lbl_1_data_9C * (1.0f - t);
            Hu3DModelScaleSet(back->mdl40, scale, scale, scale);
            Hu3DModelPosSet(back->mdl40, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl44, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl46, pos.x, pos.y, pos.z);
            back->flareScale = 40.0f;
            back->flareWait = 60;
            Hu3DMotionSpeedSet(back->mdl44, 1.0f);
            Hu3DMotionSpeedSet(back->mdl46, 1.0f);
            Hu3DMotionSpeedSet(back->mdl40, 0.25f);
            break;
        case 1:
            pos.x = lbl_1_data_70.x * t + lbl_1_data_60.x * (1.0f - t);
            pos.y = lbl_1_data_70.y * t + lbl_1_data_60.y * (1.0f - t);
            pos.z = lbl_1_data_70.z * t + lbl_1_data_60.z * (1.0f - t);
            scale = lbl_1_data_7C * t + lbl_1_data_6C * (1.0f - t);
            Hu3DModelScaleSet(back->mdl40, scale, scale, scale);
            Hu3DModelPosSet(back->mdl40, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl44, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl46, pos.x, pos.y, pos.z);
            back->flareScale = 45.0f * t + 40.0f * (1.0f - t);
            back->flareWait = 60;
            Hu3DMotionSpeedSet(back->mdl44, 1.0f);
            Hu3DMotionSpeedSet(back->mdl46, 1.0f);
            Hu3DMotionSpeedSet(back->mdl40, 0.25f);
            break;
        case 2:
            pos.x = lbl_1_data_80.x * t + lbl_1_data_70.x * (1.0f - t);
            pos.y = lbl_1_data_80.y * t + lbl_1_data_70.y * (1.0f - t);
            pos.z = lbl_1_data_80.z * t + lbl_1_data_70.z * (1.0f - t);
            scale = lbl_1_data_8C * t + lbl_1_data_7C * (1.0f - t);
            Hu3DModelScaleSet(back->mdl40, scale, scale, scale);
            Hu3DModelPosSet(back->mdl40, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl44, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl46, pos.x, pos.y, pos.z);
            back->flareScale = 50.0f * t + 45.0f * (1.0f - t);
            back->flareWait = 50;
            Hu3DMotionSpeedSet(back->mdl44, 1.0f);
            Hu3DMotionSpeedSet(back->mdl46, 1.0f);
            Hu3DMotionSpeedSet(back->mdl40, 0.25f);
            break;
        case 3:
            pos.x = lbl_1_data_90.x * t + lbl_1_data_80.x * (1.0f - t);
            pos.y = lbl_1_data_90.y * t + lbl_1_data_80.y * (1.0f - t);
            pos.z = lbl_1_data_90.z * t + lbl_1_data_80.z * (1.0f - t);
            scale = lbl_1_data_9C * t + lbl_1_data_8C * (1.0f - t);
            Hu3DModelScaleSet(back->mdl40, scale, scale, scale);
            Hu3DModelPosSet(back->mdl40, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl44, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl46, pos.x, pos.y, pos.z);
            back->flareScale = 55.0f * t + 50.0f * (1.0f - t);
            back->flareWait = 40;
            Hu3DMotionSpeedSet(back->mdl44, 1.0f);
            Hu3DMotionSpeedSet(back->mdl46, 1.0f);
            Hu3DMotionSpeedSet(back->mdl40, 0.25f);
            break;
        case 4:
            pos.x = lbl_1_data_A0.x * t + lbl_1_data_90.x * (1.0f - t);
            pos.y = lbl_1_data_A0.y * t + lbl_1_data_90.y * (1.0f - t);
            pos.z = lbl_1_data_A0.z * t + lbl_1_data_90.z * (1.0f - t);
            scale = lbl_1_data_AC * t + lbl_1_data_9C * (1.0f - t);
            Hu3DModelScaleSet(back->mdl40, scale, scale, scale);
            Hu3DModelPosSet(back->mdl40, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl44, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(back->mdl46, pos.x, pos.y, pos.z);
            back->flareScale = 110.0f * t + 55.0f * (1.0f - t);
            back->flareWait = 20.0f * t + 40.0f * (1.0f - t);
            Hu3DMotionSpeedSet(back->mdl44, 5.0f * t + (1.0f - t));
            Hu3DMotionSpeedSet(back->mdl46, 5.0f * t + (1.0f - t));
            Hu3DMotionSpeedSet(back->mdl40, 2.0f * t + 0.25f * (1.0f - t));
            break;
    }
}

// Layer hook: copies the framebuffer into the water-warp texture
// NONMATCHING: stack layout of the unused locals (water, paused) differs; same behavior
void fn_1_508C(void)
{
    HU3DWATER *water = &Hu3DWaterData;
    GXColor clear = { 0, 0, 0, 0 };
    s32 paused;

    if (lbl_1_bss_0->texBuf && lbl_1_bss_0->stage != 4 && (Hu3DCameraBit & 1) != 0) {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXSetCopyClear(clear, 0xFFFFFF);
        GXCopyTex(lbl_1_bss_0->texBuf, GX_TRUE);
        paused = omUPauseFlag + omPauseChk();
        if (paused == 0) {
        }
    }
}

// Material hook of the emblem: applies a wobbling screen-space warp using the framebuffer copy
void fn_1_51C4(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    GXTexObj texObj;
    GXColor color = { 0x40, 0x50, 0x50, 0x00 };
    Mtx tmp;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;

    if (lbl_1_bss_0->texBuf) {
        if (lbl_1_bss_0->back.unk28 == 0) {
            lbl_1_data_B0[4] = 0.01f;
        } else {
            lbl_1_data_B0[4] = 1.0f;
        }
        GXSetNumTexGens(2);
        GXSetNumTevStages(1);
        GXInitTexObj(&texObj, lbl_1_bss_0->texBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        HuSprTexLoad(lbl_1_bss_0->anim, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
#ifdef TARGET_PC
        C_MTXLightPerspective(lightMtx, 45.0f, PortWsViewAspect(1.2f, 0.0f, 0.0f, 640.0f, 480.0f), 0.5f, -0.5f, 0.5f, 0.5f); /* the screen copy holds the widened view */
#else
        C_MTXLightPerspective(lightMtx, 45.0f, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
#endif
        PSMTXIdentity(tmp);
        PSMTXTrans(tmp, 0.0f, -51.0f, -874.0f);
        PSMTXInverse(Hu3DCameraMtx, camInv);
        PSMTXConcat(camInv, tmp, tmp);
        PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
        PSMTXConcat(texMtx, tmp, texMtx);
        GXLoadTexMtxImm(texMtx, 0x1E, GX_MTX3x4);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, 0x1E);
        if (lbl_1_bss_0->back.unk24 != 0) {
            lbl_1_bss_7810 += 0.05f;
        }
        PSMTXTrans(tmp, 0.0f, lbl_1_bss_7810, 0.0f);
        PSMTXScale(scaleMtx, 120.0f, 120.0f, 120.0f);
        PSMTXConcat(scaleMtx, tmp, texMtx);
        GXLoadTexMtxImm(texMtx, 0x21, GX_MTX2x4);
        GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 0x21);
        if (lbl_1_bss_0->back.unk24 != 0) {
            GXSetTevColor(GX_TEVREG0, color);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        } else {
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }
        GXSetNumIndStages(1);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
        GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
        GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
        GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_data_B0, -1);
    }
}

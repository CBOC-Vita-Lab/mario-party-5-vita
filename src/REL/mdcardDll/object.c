#include "REL/mdcardDll.h"
#include "stdarg.h"
#include "string.h"

static float stdCurveSample[MDMATH_CURVE_STD_MAX][MDMATH_CURVE_SAMPLE_MAX] = {
    { 0.0f, 0.1f, 0.4f, 0.2f, 1.0f },
    { 0.0f, 0.5f, 1.0f },
};

static int stdCurveSampleNum[MDMATH_CURVE_STD_MAX];
static float stdCurveTime[MDMATH_CURVE_STD_MAX][MDMATH_CURVE_SAMPLE_MAX];
static float stdCurveSlope[MDMATH_CURVE_STD_MAX][MDMATH_CURVE_SAMPLE_MAX];

void MdObjDebugFontCreate(OMOBJ *obj)
{
    MDDEBUGFONT_WORK *debugFont = obj->data;
    MdDebugFontCreate(debugFont);
    obj->objFunc = MdObjDebugFontMain;
}

void MdObjDebugFontMain(OMOBJ *obj)
{
    MDDEBUGFONT_WORK *debugFont = obj->data;
    static char *ctrlStr[MD_DEBUGFONT_CTRL_MAX] = {
        "nop",
        "camera",
        "light",
        "shadow",
        "model"
    };
    MdDebugFontUpdate(debugFont);
    
    if(HuPadBtnDown[0] & PAD_BUTTON_LEFT) {
        if(--debugFont->ctrl == -1) {
            debugFont->ctrl = MD_DEBUGFONT_CTRL_MAX-1;
        }
    }
    if(HuPadBtnDown[0] & PAD_BUTTON_RIGHT) {
        debugFont->ctrl = ++debugFont->ctrl%MD_DEBUGFONT_CTRL_MAX;
    }
    MdDebugFontPrint(debugFont, "<- %s ->", ctrlStr[debugFont->ctrl]);
    MdDebugFontPrint(debugFont, "X : FONT COLOR");
    MdDebugFontPrint(debugFont, "Y : FONT ONOFF");
}

void MdObjPadMain(OMOBJ *obj)
{
    MDPAD_WORK *pad = obj->data;
    int i;
    for(i=0; i<4; i++) {
        pad->DStkDown[i] = HuPadDStk[i] & ~pad->DStk[i];
        pad->DStk[i] = HuPadDStk[i];
    }
}

void MdObjCameraCreate(OMOBJ *obj)
{
    MDCAMERA_WORK *camera = obj->data;
    MdCameraCreate(camera);
    obj->objFunc = MdObjCameraMain;
}

void MdObjCameraMain(OMOBJ *obj)
{
    MDCAMERA_WORK *camera = obj->data;
    MdCameraUpdate(camera);
}

void MdObjLightCreate(OMOBJ *obj)
{
    MDLIGHT_WORK *light = obj->data;
    MdLightCreate(light);
    obj->objFunc = MdObjLightMain;
}

void MdObjLightMain(OMOBJ *obj)
{
    MDLIGHT_WORK *light = obj->data;
    MdLightUpdate(light);
}

void MdObjShadowCreate(OMOBJ *obj)
{
    MDSHADOW_WORK *shadow = obj->data;
    MdShadowCreate(shadow);
    obj->objFunc = MdObjShadowMain;
}

void MdObjShadowMain(OMOBJ *obj)
{
    MDSHADOW_WORK *shadow = obj->data;
    MdShadowUpdate(shadow);
}

void MdObjMessCreate(OMOBJ *obj)
{
    MDMESS_WORK *mess = obj->data;
    MdMessCreate(mess);
    obj->objFunc = MdObjMessMain;
}

void MdObjMessMain(OMOBJ *obj)
{
    MDMESS_WORK *mess = obj->data;
}

void MdDebugFontCreate(MDDEBUGFONT_WORK *debugFont)
{
    debugFont->createF = TRUE;
    debugFont->ctrl = MD_DEBUGFONT_CTRL_CAMERA;
    debugFont->printF = FALSE;
    debugFont->color = FONT_COLOR_YELLOW;
    debugFont->posX = 16;
    debugFont->posY = 40;
    debugFont->ofsY = 216;
    debugFont->rowOfsY = 0;
    debugFont->rowH = 15;
    debugFont->size = 1.5f;
    debugFont->maxLen = 0;
}

void MdDebugFontUpdate(MDDEBUGFONT_WORK *debugFont)
{
    debugFont->maxLen = 0;
    debugFont->rowOfsY = debugFont->ofsY;
}

void MdDebugFontPrint(MDDEBUGFONT_WORK *debugFont, const char *str, ...)
{
    size_t len = 0;
    char outBuf[160];
    va_list arg;
    if(debugFont->printF) {
        
        
        va_start(arg, str);
        vsprintf(outBuf, str, arg);
        len = strlen(outBuf);
        if(debugFont->maxLen < len) {
            debugFont->maxLen = len;
        }
        fontcolor = debugFont->color;
        print8(debugFont->posX, debugFont->posY+debugFont->rowOfsY, debugFont->size, "%s", outBuf);
        va_end(arg);
        debugFont->rowOfsY += debugFont->rowH;
    }
}

void MdCameraCreate(MDCAMERA_WORK *cameraWork)
{
    int type[MDCAMERA_MAX] = {
        HU3D_CAM0,
        HU3D_CAM1,
    };
    MDCAMERA_RECT rect[MDCAMERA_MAX] = {
        { 0, 0, 640, 480 },
        { 0, 0, 640, 480 },
    };
    MDCAMERA_PARAM param[MDCAMERA_MAX] = {
        {
            { 160, 31, 9030 },
            { 0, 470, 0 },
        },
        {
            { 90, 0, 2500 },
            { 0, 400, 0 },
        },
    };
    float aspect[MDCAMERA_MAX];
    
    MDCAMERA *camera;
    int i;
    
    cameraWork->selCamera = 0;
    cameraWork->createF = TRUE;
    for(i=0; i<MDCAMERA_MAX; i++) {
        camera = &cameraWork->camera[i];
        camera->bit = type[i];
        Hu3DCameraCreate(camera->bit);
        camera->pos.x = 0;
        camera->pos.y = 0;
        camera->pos.z = 0;
        camera->target.x = 0;
        camera->target.y = 0;
        camera->target.z = 0;
        camera->hvr.x = param[i].hvr.x;
        camera->hvr.y = param[i].hvr.y;
        camera->hvr.z = param[i].hvr.z;
        camera->unk50 = 0;
        camera->center.x = param[i].center.x;
        camera->center.y = param[i].center.y;
        camera->center.z = param[i].center.z;
        camera->fovy = 30;
        aspect[i] = ((rect[i].w*HU_DISP_WIDTH)/640)/((rect[i].h*480)/480);
        Hu3DCameraPerspectiveSet(camera->bit, camera->fovy, 20, 20000, aspect[i]);
        Hu3DCameraViewportSet(camera->bit, rect[i].x, rect[i].y, rect[i].w, rect[i].h, 0, 1);
        Hu3DCameraScissorSet(camera->bit, rect[i].x, rect[i].y, rect[i].w, rect[i].h);
    }
    MdCameraUpdate(cameraWork);
}

void MdCameraDebug(MDCAMERA_WORK *cameraWork)
{
    MDCAMERA *camera;
    if(HuPadBtnDown[0] & PAD_TRIGGER_R) {
        cameraWork->selCamera = ++cameraWork->selCamera%MDCAMERA_MAX;
    }
    camera = &cameraWork->camera[cameraWork->selCamera];
    if(HuPadTrigL[0] <= 75) {
        if(HuPadSubStkX[0] <= -29) {
            camera->hvr.x += 1;
        } else if(HuPadSubStkX[0] >= 29) {
            camera->hvr.x -= 1;
        }
        if(HuPadSubStkY[0] <= -29) {
            camera->hvr.y -= 1;
        } else if(HuPadSubStkY[0] >= 29) {
            camera->hvr.y += 1;
        }
    } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
        if(HuPadStkY[0] <= -36) {
            camera->center.y -= 50;
        } else if(HuPadStkY[0] >= 36) {
            camera->center.y += 50;
        }
        if(HuPadSubStkY[0] <= -29) {
            camera->hvr.z += 50;
        } else if(HuPadSubStkY[0] >= 29) {
            camera->hvr.z -= 50;
        }
    } else {
        if(HuPadStkY[0] <= -36) {
            camera->center.y -= 10;
        } else if(HuPadStkY[0] >= 36) {
            camera->center.y += 10;
        }
        if(HuPadSubStkY[0] <= -29) {
            camera->hvr.z += 10;
        } else if(HuPadSubStkY[0] >= 29) {
            camera->hvr.z -= 10;
        }
    }
}

void MdCameraUpdate(MDCAMERA_WORK *cameraWork)
{
    int i;
    static HuVecF up = { 0, 1, 0 };
    static HuVecF forward = { 0, 0, 1 };
    
    for(i=0; i<MDCAMERA_MAX; i++) {
        MDCAMERA *camera = &cameraWork->camera[i];
        camera->target.x = camera->center.x;
        camera->target.y = camera->center.y;
        camera->target.z = camera->center.z;
        camera->pos.x = camera->target.x+(camera->hvr.z*HuCos(camera->hvr.y)*HuCos(camera->hvr.x));
        camera->pos.y = camera->target.y+(camera->hvr.z*HuSin(camera->hvr.y));
        camera->pos.z = camera->target.z+(camera->hvr.z*HuCos(camera->hvr.y)*HuSin(camera->hvr.x));
        VECSubtract(&camera->target, &camera->pos, &camera->dir);
        VECNormalize(&camera->dir, &camera->dir);
        VECCrossProduct(&up, &camera->dir, &camera->cross);
        VECNormalize(&camera->cross, &camera->cross);
        VECCrossProduct(&camera->dir, &camera->cross, &camera->up);
        VECNormalize(&camera->up, &camera->up);
        Hu3DCameraPosSet(camera->bit,
            camera->pos.x, camera->pos.y, camera->pos.z,
            camera->up.x, camera->up.y, camera->up.z,
            camera->target.x, camera->target.y, camera->target.z);
    }
}

void MdCameraPrint(MDCAMERA_WORK *cameraWork)
{
    MDCAMERA *camera = &cameraWork->camera[cameraWork->selCamera];
    MdDebugFontPrint(cameraWork->debugFont, "camera(HU3D_CAM%d))", cameraWork->selCamera);
    MdDebugFontPrint(cameraWork->debugFont, "   hvr(%.1f / %.1f / %.1f / %.1f)", camera->hvr.x, camera->hvr.y, camera->hvr.z);
    MdDebugFontPrint(cameraWork->debugFont, "   pos(%.1f / %.1f / %.1f)", camera->pos.x, camera->pos.y, camera->pos.z);
    MdDebugFontPrint(cameraWork->debugFont, "target(%.1f / %.1f / %.1f)", camera->target.x, camera->target.y, camera->target.z);
    MdDebugFontPrint(cameraWork->debugFont, "  fovy(%.1f)", camera->fovy);
}

void MdCameraPosSet(MDCAMERA *camera, float h, float v, float r, float cx, float cy, float cz)
{
    camera->hvr.x = h;
    camera->hvr.y = v;
    camera->hvr.z = r;
    camera->center.x = cx;
    camera->center.y = cy;
    camera->center.z = cz;
}

void MdLightCreate(MDLIGHT_WORK *lightWork)
{
    MDLIGHT *light;
    Hu3DLighInit();
    lightWork->createF = TRUE;
    lightWork->lightSel = 0;
    light = &lightWork->light[0];
    light->type = MDLIGHT_TYPE_G_DIRECT;
    light->hvr.x = 45;
    light->hvr.y = 35;
    light->hvr.z = 1000;
    light->center.x = 0;
    light->center.y = 0;
    light->center.z = 0;
    light->rgb.r = 204;
    light->rgb.g = 179;
    light->rgb.b = 115;
    light->rgb.a = 255;
    light->pos.x = 0;
    light->pos.y = 0;
    light->pos.z = 0;
    light->target.x = 0;
    light->target.y = 0;
    light->target.z = 0;
    light->lightDir.x = 0;
    light->lightDir.y = 0;
    light->lightDir.z = 1;
    light->lightPos = light->pos;
    VECSubtract(&light->target, &light->pos, &light->lightDir);
    light->gLightId = Hu3DGLightCreateV(&light->lightPos, &light->lightDir, &light->rgb);
    MdLightUpdateData(light);
    Hu3DGLightStaticSet(light->gLightId, TRUE);
    Hu3DGLightInfinitytSet(light->gLightId);
}

void MdLightUpdate(MDLIGHT_WORK *lightWork)
{
    int i;
    for(i=0; i<MDLIGHT_MAX; i++) {
        MDLIGHT *light = &lightWork->light[i];
        MdLightUpdateData(light);
    }
}

void MdLightUpdateData(MDLIGHT *light)
{
    if(light->type == MDLIGHT_TYPE_NOP) {
        return;
    }
    if(light->type == MDLIGHT_TYPE_G_DIRECT || light->type == MDLIGHT_TYPE_L_DIRECT) {
        light->target.x = light->center.x;
        light->target.y = light->center.y;
        light->target.z = light->center.z;
        light->pos.x = light->target.x+(light->hvr.z*HuCos(light->hvr.y)*HuCos(light->hvr.x));
        light->pos.y = light->target.y+(light->hvr.z*HuSin(light->hvr.y));
        light->pos.z = light->target.z+(light->hvr.z*HuCos(light->hvr.y)*HuSin(light->hvr.x));
        light->lightPos = light->pos;
        VECSubtract(&light->target, &light->pos, &light->lightDir);
        VECNormalize(&light->lightDir, &light->lightDir);
        if(light->type == MDLIGHT_TYPE_G_DIRECT) {
            Hu3DGLightPosSetV(light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DGLightColorSet(light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
        } else if(light->type == MDLIGHT_TYPE_L_DIRECT) {
            Hu3DLLightPosSetV(light->lLightId, light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DLLightColorSet(light->lLightId, light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
        }
    } else if(light->type == MDLIGHT_TYPE_G_POINT || light->type == MDLIGHT_TYPE_L_POINT) {
        light->target.x = light->center.x;
        light->target.y = light->center.y;
        light->target.z = light->center.z;
        light->pos.x = light->target.x+(light->hvr.z*HuCos(light->hvr.y)*HuCos(light->hvr.x));
        light->pos.y = light->target.y+(light->hvr.z*HuSin(light->hvr.y));
        light->pos.z = light->target.z+(light->hvr.z*HuCos(light->hvr.y)*HuSin(light->hvr.x));
        light->lightPos = light->target;
        VECSubtract(&light->pos, &light->target, &light->lightDir);
        VECNormalize(&light->lightDir, &light->lightDir);
        if(light->type == MDLIGHT_TYPE_G_POINT) {
            Hu3DGLightPosSetV(light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DGLightColorSet(light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
        } else if(light->type == MDLIGHT_TYPE_L_POINT) {
            Hu3DLLightPosSetV(light->lLightId, light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DLLightColorSet(light->lLightId, light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
            Hu3DLLightPointSet(light->lLightId, light->gLightId, light->hvr.z, 0.1f, GX_DA_GENTLE);
        }
    } else if(light->type == MDLIGHT_TYPE_G_SPOT || light->type == MDLIGHT_TYPE_L_SPOT) {
        light->lightPos = light->pos;
        VECSubtract(&light->target, &light->pos, &light->lightDir);
        VECNormalize(&light->lightDir, &light->lightDir);
        if(light->type == MDLIGHT_TYPE_G_SPOT) {
            Hu3DGLightPosSetV(light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DGLightColorSet(light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
        } else if(light->type == MDLIGHT_TYPE_L_SPOT) {
            Hu3DLLightPosSetV(light->lLightId, light->gLightId, &light->lightPos, &light->lightDir);
            Hu3DLLightColorSet(light->lLightId, light->gLightId, light->rgb.r, light->rgb.g, light->rgb.b, light->rgb.a);
        }
    }
}

void MdLightDebug(MDLIGHT_WORK *lightWork)
{
    MDLIGHT *light;
    if(HuPadBtnDown[0] & PAD_TRIGGER_R) {
        lightWork->lightSel = ++lightWork->lightSel%MDLIGHT_MAX;
    }
    light = &lightWork->light[lightWork->lightSel];
    if(light->type == MDLIGHT_TYPE_G_DIRECT || light->type == MDLIGHT_TYPE_L_DIRECT) {
        if(HuPadTrigL[0] <= 75) {
            if(HuPadSubStkX[0] <= -29) {
                light->hvr.x += 1;
            } else if(HuPadSubStkX[0] >= 29) {
                light->hvr.x -= 1;
            }
            if(HuPadSubStkY[0] <= -29) {
                light->hvr.y -= 1;
            } else if(HuPadSubStkY[0] >= 29) {
                light->hvr.y += 1;
            }
        } else {
            if(HuPadSubStkY[0] <= -29) {
                light->hvr.z -= 5;
            } else if(HuPadSubStkY[0] >= 29) {
                light->hvr.z += 5;
            }
        }
    } else if(light->type == MDLIGHT_TYPE_G_POINT || light->type == MDLIGHT_TYPE_L_POINT) {
        if(HuPadTrigL[0] <= 75) {
            if(HuPadSubStkX[0] <= -29) {
                light->center.x += 10;
            } else if(HuPadSubStkX[0] >= 29) {
                light->center.x -= 10;
            }
            if(HuPadSubStkY[0] <= -29) {
                light->center.z -= 10;
            } else if(HuPadSubStkY[0] >= 29) {
                light->center.z += 10;
            }
        } else {
            if(HuPadSubStkY[0] <= -29) {
                light->center.y -= 5;
            } else if(HuPadSubStkY[0] >= 29) {
                light->center.y += 5;
            }
            if(HuPadSubStkX[0] <= -29) {
                light->hvr.z -= 5;
            } else if(HuPadSubStkX[0] >= 29) {
                light->hvr.z += 5;
            }
        }
    } else if(light->type == MDLIGHT_TYPE_G_SPOT || light->type == MDLIGHT_TYPE_L_SPOT) {
        if(HuPadTrigL[0] <= 75) {
            if(HuPadSubStkX[0] <= -29) {
                light->pos.x -= 5;
            } else if(HuPadSubStkX[0] >= 29) {
                light->pos.x += 5;
            }
            if(HuPadSubStkY[0] <= -29) {
                light->pos.z -= 5;
            } else if(HuPadSubStkY[0] >= 29) {
                light->pos.z += 5;
            }
            if(HuPadStkY[0] <= -36) {
                light->pos.y -= 5;
            } else if(HuPadStkY[0] >= 36) {
                light->pos.y += 5;
            }
        } else {
            if(HuPadSubStkX[0] <= -29) {
                light->target.x -= 5;
            } else if(HuPadSubStkX[0] >= 29) {
                light->target.x += 5;
            }
            if(HuPadSubStkY[0] <= -29) {
                light->target.z -= 5;
            } else if(HuPadSubStkY[0] >= 29) {
                light->target.z += 5;
            }
            if(HuPadStkY[0] <= -36) {
                light->target.y -= 5;
            } else if(HuPadStkY[0] >= 36) {
                light->target.y += 5;
            }
        }
    }
    
    
}

void MdLightPrint(MDLIGHT_WORK *lightWork)
{
    MDLIGHT *light = &lightWork->light[lightWork->lightSel];
    static char *lightType[MDLIGHT_TYPE_MAX] = {
        "NOP",
        "G_DIRECT",
        "L_DIRECT",
        "G_POINT",
        "L_POINT",
        "G_SPOT",
        "L_SPOT"
    };
    MdDebugFontPrint(lightWork->debugFont, "light(%d)->%s)", lightWork->lightSel, lightType[light->type]);
    MdDebugFontPrint(lightWork->debugFont, "   hvr(%.1f / %.1f / %.1f)", light->hvr.x, light->hvr.y, light->hvr.z);
    MdDebugFontPrint(lightWork->debugFont, "   pos(%.1f / %.1f / %.1f)", light->pos.x, light->pos.y, light->pos.z);
    MdDebugFontPrint(lightWork->debugFont, "target(%.1f / %.1f / %.1f)", light->target.x, light->target.y, light->target.z);
    MdDebugFontPrint(lightWork->debugFont, "rgb(%d / %d / %d)", light->rgb.r, light->rgb.g, light->rgb.b);
}

void MdShadowCreate(MDSHADOW_WORK *shadowWork)
{
    MDSHADOW *shadow;
    int i;
    MDCAMERA_WORK *camera = sysP->camera;
    shadowWork->createF = TRUE;
    shadowWork->shadowSel = 0;
    Hu3DShadowCreate(30, 20, 10000);
    for(i=0; i<MDSHADOW_MAX; i++) {
        shadow = &shadowWork->shadow[i];
        shadow->cameraBit = camera->camera[MDCAMERA_BG].bit;
        shadow->tpLvl = 0.3f;
        shadow->hvr.x = 65;
        shadow->hvr.y = 65;
        shadow->hvr.z = 6000;
        shadow->center.x = 0;
        shadow->center.y = 0;
        shadow->center.z = 0;
    }
    MdShadowUpdate(shadowWork);
}

void MdShadowUpdate(MDSHADOW_WORK *shadowWork)
{
    int i;
    static HuVecF up = { 0, 1, 0 };
    for(i=0; i<MDSHADOW_MAX; i++) {
        MDSHADOW *shadow = &shadowWork->shadow[i];
        shadow->target.x = shadow->center.x;
        shadow->target.y = shadow->center.y;
        shadow->target.z = shadow->center.z;
        shadow->pos.x = shadow->target.x+(shadow->hvr.z*HuCos(shadow->hvr.y)*HuCos(shadow->hvr.x));
        shadow->pos.y = shadow->target.y+(shadow->hvr.z*HuSin(shadow->hvr.y));
        shadow->pos.z = shadow->target.z+(shadow->hvr.z*HuCos(shadow->hvr.y)*HuSin(shadow->hvr.x));
        VECSubtract(&shadow->target, &shadow->pos, &shadow->dir);
        VECNormalize(&shadow->dir, &shadow->dir);
        VECCrossProduct(&up, &shadow->dir, &shadow->cross);
        VECNormalize(&shadow->cross, &shadow->cross);
        VECCrossProduct(&shadow->dir, &shadow->cross, &shadow->up);
        VECNormalize(&shadow->up, &shadow->up);
        Hu3DShadowTPLvlSet(shadow->tpLvl);
        Hu3DShadowPosSet(&shadow->pos, &shadow->up, &shadow->target);
    }
}

void MdShadowDebug(MDSHADOW_WORK *shadowWork)
{
    MDSHADOW *shadow;
    if(HuPadBtnDown[0] & PAD_TRIGGER_R) {
        shadowWork->shadowSel = ++shadowWork->shadowSel%MDSHADOW_MAX;
    }
    shadow = &shadowWork->shadow[shadowWork->shadowSel];
    if(HuPadTrigL[0] <= 75) {
        if(HuPadSubStkX[0] <= -29) {
            shadow->hvr.x += 1;
        } else if(HuPadSubStkX[0] >= 29) {
            shadow->hvr.x -= 1;
        }
        if(HuPadSubStkY[0] <= -29) {
            shadow->hvr.y -= 1;
        } else if(HuPadSubStkY[0] >= 29) {
            shadow->hvr.y += 1;
        }
    } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
        if(HuPadSubStkY[0] <= -29) {
            shadow->hvr.z += 50;
        } else if(HuPadSubStkY[0] >= 29) {
            shadow->hvr.z -= 50;
        }
        if(HuPadStkY[0] <= -36) {
            shadow->center.y -= 50;
        } else if(HuPadStkY[0] >= 36) {
            shadow->center.y += 50;
        }
    } else {
        if(HuPadSubStkY[0] <= -29) {
            shadow->hvr.z += 10;
        } else if(HuPadSubStkY[0] >= 29) {
            shadow->hvr.z -= 10;
        }
        if(HuPadStkY[0] <= -36) {
            shadow->center.y -= 10;
        } else if(HuPadStkY[0] >= 36) {
            shadow->center.y += 10;
        }
    }
}

void MdShadowPrint(MDSHADOW_WORK *shadowWork)
{
    MDSHADOW *shadow = &shadowWork->shadow[shadowWork->shadowSel];
    MdDebugFontPrint(shadowWork->debugFont, "shadow(%d))", shadowWork->shadowSel);
    MdDebugFontPrint(shadowWork->debugFont, "   hvr(%.1f / %.1f / %.1f)", shadow->hvr.x, shadow->hvr.y, shadow->hvr.z);
    MdDebugFontPrint(shadowWork->debugFont, "   pos(%.1f / %.1f / %.1f)", shadow->pos.x, shadow->pos.y, shadow->pos.z);
    MdDebugFontPrint(shadowWork->debugFont, "target(%.1f / %.1f / %.1f)", shadow->target.x, shadow->target.y, shadow->target.z);
}

Mtx *MdMathMatrixDir(HuVecF *start, HuVecF *end)
{
    static Mtx out;
    static HuVecF up = { 0, 1, 0 };
    HuVecF cross;
    HuVecF cross2;
    HuVecF dir;
    HuVecF a;
    HuVecF b;
    
    b = *end;
    a = *start;
    VECSubtract(&b, &a, &dir);
    VECNormalize(&dir, &dir);
    VECCrossProduct(&up, &dir, &cross);
    VECNormalize(&cross, &cross);
    VECCrossProduct(&dir, &cross, &cross2);
    VECNormalize(&cross2, &cross2);
    out[0][1] = cross2.x;
    out[1][1] = cross2.y;
    out[2][1] = cross2.z;
    out[0][0] = cross.x;
    out[1][0] = cross.y;
    out[2][0] = cross.z;
    out[0][2] = dir.x;
    out[1][2] = dir.y;
    out[2][2] = dir.z;
    return &out;
}

void MdMathMatrixRot(Mtx *matrix, HuVecF *rot)
{
    Mtx rotX, rotY, rotZ;
    MTXRotDeg(rotX, 'X', rot->x);
    MTXRotDeg(rotY, 'Y', rot->y);
    MTXRotDeg(rotZ, 'Z', rot->z);
    MTXConcat(rotZ, rotX, *matrix);
    MTXConcat(*matrix, rotY, *matrix);
}

void MdMathMatrixRotRPY(Mtx *matrix, HuVecF *rot)
{
    Mtx rotX, rotY, rotZ;
    MTXRotDeg(rotX, 'X', rot->x);
    MTXRotDeg(rotY, 'Y', rot->y);
    MTXRotDeg(rotZ, 'Z', rot->z);
    MTXConcat(rotZ, rotY, *matrix);
    MTXConcat(*matrix, rotX, *matrix);
}

void MdMathMtxTrans(Mtx *src, Mtx *dst, HuVecF *trans)
{
    MTXTransApply(*src, *dst, trans->x, trans->y, trans->z);
}

void MdMathClamp(float *val, float min, float max)
{
    if(*val <= min) {
        *val = min;
    }
    if(*val >= max) {
        *val = max;
    }
}

void MdMathAngleClamp(float *angle)
{
    if(*angle > 180.0f) {
        *angle = -180.0f+(*angle-180.0f);
    } else if(*angle < -180.0f) {
        *angle = 180.0f+(*angle+180.0f);
    }
}

void MdMathOscillate(int type, float *in, float *out, float t)
{
    *in += 1/t;
    if(*in <= 0) {
        *in = 0;
    }
    if(*in >= 1) {
        *in = 1;
    }
    switch(type) {
        case MDMATH_OSC_0:
            *out = *in;
            break;
        
        case MDMATH_OSC_90:
            *out = HuSin((*in)*90);
            break;
        
        case MDMATH_OSC_90_REV:
            *out = 1-HuSin(90-((*in)*90));
            break;
        
        case MDMATH_OSC_180:
            *out = HuSin((*in)*180);
            break;
        
        case MDMATH_OSC_360:
            *out = HuSin((*in)*360);
            break;
        
        case MDMATH_OSC_540:
            *out = HuSin((*in)*540);
            break;
        
        case MDMATH_OSC_720:
            *out = HuSin((*in)*720);
            break;
        
    }
}

static float StdCurveGet(int type, float t);
static void CurveInit(int sampleNum, float *sampleT, float *sample, float *sampleSlope);
static float CurveGet(int sampleNum, float t, float *sampleT, float *sample, float *sampleSlope);
static void StdCurveInit(int idx);

void MdMathStdCurveGet(int type, float *in, float *out, float t)
{
    *in += 1/t;
    if(*in <= 0) {
        *in = 0;
    }
    if(*in >= 1) {
        *in = 1;
    }
    *out = StdCurveGet(type, *in);
}

void MdMathLerp(float *out, float a, float b, float t)
{
    *out = a+(t*(b-a));
}

void MdMathLerpScale(HuVecF *out, float a, float b, float t)
{
    float result = a+(t*(b-a));
    out->x = result;
    out->y = result;
    out->z = result;
}

void MdMathLerpColor(u8 *out, float a, float b, float t)
{
    *out = a+(t*(b-a));
}

void MdMathLerpOfs(float *out, float a, float b, float t, float ofs)
{
    *out = a+((b-a)*(t+ofs));
}

void MdMathLerpScaleOfs(HuVecF *out, float a, float b, float t, float ofs)
{
    float result = a+((b-a)*(t+ofs));
    out->x = result;
    out->y = result;
    out->z = result;
}

void MdMathCurveInit(int sampleNum, float *sampleT, float *sample, float *sampleSlope)
{
    int i;
    sampleT[0] = 0;
    (sampleT-1)[sampleNum] = 1;
    for(i=1; i<sampleNum-1; i++) {
        sampleT[i] = (1.0f/(sampleNum-1))*i;
    }
    
    CurveInit(sampleNum, sampleT, sample, sampleSlope);
}

void MdMathCurveGet(float *out, int sampleNum, float *sampleT, float *sample, float *sampleSlope, float t)
{
    *out = CurveGet(sampleNum, t, sampleT, sample, sampleSlope);
}

void MdMathStdCurveInit(void)
{
    int i;
    int j;
    for(i=0; i<MDMATH_CURVE_STD_MAX; i++) {
        for(j=0; j<MDMATH_CURVE_SAMPLE_MAX; j++) {
            if(1.0f == stdCurveSample[i][j]) {
                stdCurveSampleNum[i] = j+1;
                break;
            }
        }
    }
    for(i=0; i<MDMATH_CURVE_STD_MAX; i++) {
        stdCurveTime[i][0] = 0;
        stdCurveTime[i][stdCurveSampleNum[i]-1] = 1;
        for(j=1; j<stdCurveSampleNum[i]-1; j++) {
            stdCurveTime[i][j] = (1.0f/(stdCurveSampleNum[i]-1))*j;
        }
    }
    for(i=0; i<MDMATH_CURVE_STD_MAX; i++) {
        StdCurveInit(i);
    }
}

static void CurveInit(int sampleNum, float *sampleT, float *sample, float *sampleSlope)
{
    int i;
    float step;
    static float dt[MDMATH_CURVE_SAMPLE_MAX+1];
    static float dt2[MDMATH_CURVE_SAMPLE_MAX+1];
    static float slope[MDMATH_CURVE_SAMPLE_MAX+1];
    sampleNum--;
    for(i=0; i<sampleNum; i++) {
        dt[i] = sampleT[i+1]-sampleT[i];
        slope[i] = (sample[i+1]-sample[i])/dt[i];
    }
    slope[sampleNum] = slope[0];
    for(i=1; i<sampleNum; i++) {
        dt2[i] = 2*(sampleT[i+1]-sampleT[i-1]);
    }
    dt2[sampleNum] = 2*(dt[0]+dt[sampleNum-1]);
    for(i=1; i<=sampleNum; i++) {
        sampleSlope[i] = slope[i]-slope[i-1];
    }
    slope[1] = dt[0];
    slope[sampleNum-1] = dt[sampleNum-1];
    slope[sampleNum] = dt2[sampleNum];
    for(i=2; i<sampleNum-1; i++) {
        slope[i] = 0;
    }
    for(i=1; i<sampleNum; i++) {
        step = dt[i]/dt2[i];
        sampleSlope[i+1] = sampleSlope[i+1]-(step*sampleSlope[i]);
        dt2[i+1] = dt2[i+1]-(step*dt[i]);
        slope[i+1] = slope[i+1]-(step*slope[i]);
        
    }
    slope[0] = slope[sampleNum];
    sampleSlope[0] = sampleSlope[sampleNum];
    for(i=sampleNum-2; i>=0; i--) {
        step = dt[i]/dt2[i+1];
        sampleSlope[i] = sampleSlope[i]-(step*sampleSlope[i+1]);
        slope[i] = slope[i]-(step*slope[i+1]);
    }
    step = sampleSlope[0]/slope[0];
    sampleSlope[0] = step;
    sampleSlope[sampleNum] = step;
    for(i=1; i<sampleNum; i++) {
        sampleSlope[i] = (sampleSlope[i]-(step*slope[i]))/dt2[i];
    }
}

static float CurveGet(int sampleNum, float t, float *sampleT, float *sample, float *sampleSlope)
{
    float dt;
    float sampleDt;
    float len;
    
    int i;
    int num;
    int mid;
    
    sampleNum--;
    len = sampleT[sampleNum]-sampleT[0];
    while(t > sampleT[sampleNum]) {
        t -= len;
    }
    while(t < sampleT[0]) {
        t += len;
    }
    for(i=0, num=sampleNum; i<num;) {
        mid = (i+num)/2;
        if(sampleT[mid] < t) {
            i = mid+1;
        } else {
            num = mid;
        }
    }
    if(i > 0) {
        i--;
    }
    sampleDt = sampleT[i+1]-sampleT[i];
    dt = t-sampleT[i];
    return sample[i]+(dt*((dt*((3*sampleSlope[i])+((dt*(sampleSlope[i+1]-sampleSlope[i]))/sampleDt)))+(((sample[i+1]-sample[i])/sampleDt)-(sampleDt*((2*sampleSlope[i])+sampleSlope[i+1])))));
}

static void StdCurveInit(int idx)
{
    int i;
    float *point;
    int pointNum;
    float *time;
    float *samplePoint;
    float step;
    
    static float dt[MDMATH_CURVE_SAMPLE_MAX+1];
    static float dt2[MDMATH_CURVE_SAMPLE_MAX+1];
    static float slope[MDMATH_CURVE_SAMPLE_MAX+1];
    
    pointNum = stdCurveSampleNum[idx]-1;
    time = &stdCurveTime[idx][0];
    samplePoint = &stdCurveSample[idx][0];
    point = &stdCurveSlope[idx][0];
    for(i=0; i<pointNum; i++) {
        dt[i] = time[i+1]-time[i];
        slope[i] = (samplePoint[i+1]-samplePoint[i])/dt[i];
    }
    slope[pointNum] = slope[0];
    for(i=1; i<pointNum; i++) {
        dt2[i] = 2*(time[i+1]-time[i-1]);
    }
    dt2[pointNum] = 2*(dt[0]+dt[pointNum-1]);
    for(i=1; i<=pointNum; i++) {
        point[i] = slope[i]-slope[i-1];
    }
    slope[1] = dt[0];
    slope[pointNum-1] = dt[pointNum-1];
    slope[pointNum] = dt2[pointNum];
    for(i=2; i<pointNum-1; i++) {
        slope[i] = 0;
    }
    for(i=1; i<pointNum; i++) {
        step = dt[i]/dt2[i];
        point[i+1] = point[i+1]-(step*point[i]);
        dt2[i+1] = dt2[i+1]-(step*dt[i]);
        slope[i+1] = slope[i+1]-(step*slope[i]);
        
    }
    slope[0] = slope[pointNum];
    point[0] = point[pointNum];
    for(i=pointNum-2; i>=0; i--) {
        step = dt[i]/dt2[i+1];
        point[i] = point[i]-(step*point[i+1]);
        slope[i] = slope[i]-(step*slope[i+1]);
    }
    step = point[0]/slope[0];
    point[0] = step;
    point[pointNum] = step;
    for(i=1; i<pointNum; i++) {
        point[i] = (point[i]-(step*slope[i]))/dt2[i];
    }
}

static float StdCurveGet(int type, float t)
{
    float dt;
    float sampleDt;
    float len;
    
    float *sampleT;
    float *sampleSlope;
    float *sample;
    int i;
    int num;
    int mid;
    
    int sampleNum;
    sampleNum = stdCurveSampleNum[type]-1;
    sampleT = &stdCurveTime[type][0];
    sample = &stdCurveSample[type][0];
    sampleSlope = &stdCurveSlope[type][0];
    len = sampleT[sampleNum]-sampleT[0];
    while(t > sampleT[sampleNum]) {
        t -= len;
    }
    while(t < sampleT[0]) {
        t += len;
    }
    for(i=0, num=sampleNum; i<num;) {
        mid = (i+num)/2;
        if(sampleT[mid] < t) {
            i = mid+1;
        } else {
            num = mid;
        }
    }
    if(i > 0) {
        i--;
    }
    sampleDt = sampleT[i+1]-sampleT[i];
    dt = t-sampleT[i];
    return sample[i]+(dt*((dt*((3*sampleSlope[i])+((dt*(sampleSlope[i+1]-sampleSlope[i]))/sampleDt)))+(((sample[i+1]-sample[i])/sampleDt)-(sampleDt*((2*sampleSlope[i])+sampleSlope[i+1])))));
}

#define MDMESS_WIN_MODE_PAUSE 0
#define MDMESS_WIN_MODE_OPEN 1
#define MDMESS_WIN_MODE_CLOSE 2
#define MDMESS_WIN_MODE_WAIT 3
#define MDMESS_WIN_MODE_WAIT_CHOICE 4
#define MDMESS_WIN_MODE_CHOICE 5

void MdMessCreate(MDMESS_WORK *mess)
{
    MDMESS_WIN *win;
    MDMESS_SPR *spr;
    int i;

    mess->mode = MDMESS_MODE_NONE;
    mess->winId = HUWIN_NONE;
    mess->createF = TRUE;
    HuWinInit(0);
    for(win=&mess->win[0], i=0; i<MDMESS_WIN_MAX; i++, win++) {
        win->winId = HUWIN_NONE;
        win->unk4 = 0;
        win->unk8 = 0;
        win->unkC = 0;
    }
    spr = &mess->spr;
    spr->mode = 0;
    spr->unk8 = 0;
    spr->unkC = 0;
    spr->unk10 = 0;
    spr->unk14 = 0;
}

void MdMessMain(MDMESS_WORK *mess)
{
    s16 stat;
    switch(mess->mode) {
        case MDMESS_MODE_CREATE:
            MdMessDlgWinCreateInsert(mess, mess->mesNo);
            mess->mode = MDMESS_MODE_WAIT;
            break;
        
        case MDMESS_MODE_CREATE_INSERT:
            MdMessDlgWinCreateInsert(mess, mess->mesNo);
            mess->mode = MDMESS_MODE_WAIT_CHOICE;
            break;
        
        case MDMESS_MODE_WAIT:
            stat = HuWinStatGet(mess->winId);
            if(stat == 0) {
                mess->mode = MDMESS_MODE_DONE;
            }
            break;
        
        case MDMESS_MODE_WAIT_CHOICE:
            stat = HuWinStatGet(mess->winId);
            if(stat == 0) {
                mess->mode = MDMESS_MODE_CHOICE;
            }
            break;
        
        case MDMESS_MODE_CHOICE:
            mess->choice = HuWinChoiceGet(mess->winId, -1);
            mess->mode = MDMESS_MODE_DONE;
            break;
        
        case MDMESS_MODE_KILL:
            MdMessDlgWinKill(mess);
            mess->mode = MDMESS_MODE_NONE;
            break;
    }
}

void MdMessKill(MDMESS_WORK *mess)
{
    HuWinAllKill();
}

void MdMessDlgMesSet(MDMESS_WORK *mess, int mode, u32 mesNo)
{
    MDMESS_SPR *spr = &mess->spr;

    switch(mode) {
        case 0:
            MdMessDlgWinKill(mess);
            mess->mode = MDMESS_MODE_NONE;
            break;
        
        case 1:
        case 3:
            if(mess->winId == HUWIN_NONE) {
                if(mode == 1) {
                    mess->insertF = 0;
                } else {
                    mess->insertF = 1;
                }
                mess->mesNo = mesNo;
                mess->mode = MDMESS_MODE_CREATE;
            }
            break;
        
        case 2:
        case 4:
            if(mess->winId == HUWIN_NONE) {
                if(mode == 2) {
                    mess->insertF = 0;
                } else {
                    mess->insertF = 1;
                }
                mess->mesNo = mesNo;
                mess->mode = MDMESS_MODE_CREATE_INSERT;
            }
            break;
        
        case 5:
            MdMessMain(mess);
            break;
        
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if(mode == 6) {
                spr->mode = 1;
            } else if(mode == 7) {
                spr->mode = 2;
            } else if(mode == 8) {
                spr->mode = 3;
            } else if(mode == 9) {
                spr->mode = 4;
            } else if(mode == 10) {
                spr->mode = 5;
            } else if(mode == 11) {
                spr->mode = 6;
            }
            break;
    }
}

void MdMessDlgInsertMesReset(MDMESS_WORK *mess)
{
    MDMESS_INSERT *insert = &mess->insert;
    insert->num = 0;
}

void MdMessDlgInsertMesAdd(MDMESS_WORK *mess, int mesNo, s16 size)
{
    MDMESS_INSERT *insert = &mess->insert;
    insert->mes[insert->num] = mesNo;
    insert->size[insert->num] = size;
    if(insert->num < 16) {
        insert->num++;
    }
}

void MdMessDlgWinCreateInsert(MDMESS_WORK *mess, u32 mesNo)
{
    MDMESS_INSERT *insert = &mess->insert;
    HuVec2f size;
    int i;
    HUWIN *winP;
    if(mess->winId == HUWIN_NONE) {
        if(mess->insertF == 1) {
            for(i=0; i<insert->num; i++) {
                HuWinInsertMesSizeGet(insert->mes[i], insert->size[i]);
            }
        }
        HuWinMesMaxSizeGet(1, &size, mesNo);
        if(size.x >= 472) {
            size.x = 472;
        }
        mess->winId = HuWinCreate(-10000, 374, size.x, 64, 0);
        if(mess->insertF == 1) {
            for(i=0; i<insert->num; i++) {
                HuWinInsertMesSet(mess->winId, insert->mes[i], insert->size[i]);
            }
        }
        HuWinBGTPLvlSet(mess->winId, 0);
        HuWinDrawNoSet(mess->winId, 0);
        HuWinPriSet(mess->winId, 0);
        HuWinPriSet(mess->winId, 0);
        HuWinMesSet(mess->winId, mesNo);
        winP = &winData[mess->winId];
        winP->padMask = 1;
        HuWinDispOn(mess->winId);
    }
}

void MdMessDlgWinKill(MDMESS_WORK *mess)
{
    if(mess->winId != HUWIN_NONE) {
        HuWinHomeClear(mess->winId);
        HuWinDispOff(mess->winId);
        HuWinKill(mess->winId);
        mess->winId = HUWIN_NONE;
    }
}

void MdMessWinCreate(MDMESS_WORK *mess, int winNo, u32 mesNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HuVec2f size;
    HUWIN *winP;
    if(win->winId == HUWIN_NONE) {
        HuWinMesMaxSizeGet(1, &size, mesNo);
        if(size.x >= 472) {
            size.x = 472;
        }
        if(w == 0) {
            w = size.x;
        }
        if(h == 0) {
            h = size.y;
        }
        win->winId = HuWinCreate(0, 0, w, h, 0);
        HuWinPosSet(win->winId, posX, posY);
        HuWinBGTPLvlSet(win->winId, bgTPLvl);
        HuWinDrawNoSet(win->winId, drawNo);
        HuWinPriSet(win->winId, 0);
        HuWinMesSet(win->winId, mesNo);
        winP = &winData[win->winId];
        winP->padMask = 1;
        HuWinDispOn(win->winId);
    }
}

void MdMessHelpWinCreate(MDMESS_WORK *mess, int winNo, u32 mesNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HuVec2f size;
    HUWIN *winP;
    if(win->winId == HUWIN_NONE) {
        HuWinMesMaxSizeGet(1, &size, mesNo);
        if(w == 0) {
            w = size.x;
        }
        if(h == 0) {
            h = size.y;
        }
        win->winId = HuWinCreate(0, 0, w, h, 0);
        posX = 288.0f-(w/2.0f);
        HuWinPosSet(win->winId, posX, posY);
        HuWinBGTPLvlSet(win->winId, bgTPLvl);
        HuWinDrawNoSet(win->winId, drawNo);
        HuWinPriSet(win->winId, 0);
        HuWinAttrSet(win->winId, 0x800);
        HuWinMesSet(win->winId, mesNo);
        winP = &winData[win->winId];
        winP->padMask = 1;
        HuWinDispOn(win->winId);
    }
}

void MdMessWinOpen(MDMESS_WORK *mess, int winNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HUWIN *winP;
    if(win->winId == HUWIN_NONE) {
        win->winId = HuWinExCreateFrame(posX, posY, w, h, HUWIN_SPEAKER_NONE, 1);
        HuWinPosSet(win->winId, posX, posY);
        HuWinMesPalSet(win->winId, 7, 0, 0, 0);
        HuWinBGTPLvlSet(win->winId, bgTPLvl);
        HuWinDrawNoSet(win->winId, drawNo);
        HuWinPriSet(win->winId, 0);
        winP = &winData[win->winId];
        winP->padMask = 1;
        HuWinExOpen(win->winId);
    }
}

void MdMessWinClose(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinHomeClear(win->winId);
        HuWinDispOff(win->winId);
        HuWinKill(win->winId);
        win->winId = HUWIN_NONE;
    }
}

void MdMessWinKill(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinHomeClear(win->winId);
        HuWinExClose(win->winId);
        HuWinExKill(win->winId);
        win->winId = HUWIN_NONE;
    }
}

void MdMessWinPosSet(MDMESS_WORK *mess, int winNo, float posX, float posY)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinPosSet(win->winId, posX, posY);
    }
}

void MdMessWinHomeClear(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinHomeClear(win->winId);
    }
}

void MdMessWinMesSet(MDMESS_WORK *mess, int winNo, u32 mesNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinMesSet(win->winId, mesNo);
    }
}

void MdMessWinInsertMesSet(MDMESS_WORK *mess, int winNo, u32 mesNo, u32 insertNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    if(win->winId != HUWIN_NONE) {
        HuWinInsertMesSet(win->winId, insertNo, 0);
        HuWinMesSet(win->winId, mesNo);
    }
}

BOOL MdMessWinCheck(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    s16 stat;
    if((stat = HuWinStatGet(win->winId)) == 0) {
        return TRUE;
    }
    return FALSE;
}

s16 MdMessWinChoiceGet(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    s16 choice = HuWinChoiceGet(win->winId, -1);
    return choice;
}

s16 MdMessWinChoiceNowGet(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HUWIN *winP = &winData[win->winId];
    return winP->choice;
}

void MdMessWinChoiceNowSet(MDMESS_WORK *mess, int winNo, s16 choice)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HUWIN *winP = &winData[win->winId];
    winP->choice = choice;
}

s16 MdMessWinStatGet(MDMESS_WORK *mess, int winNo)
{
    MDMESS_WIN *win = &mess->win[winNo];
    s16 stat = HuWinStatGet(win->winId);
    return stat;
}

void MdMessWinAttrSet(MDMESS_WORK *mess, int winNo, u32 attr)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HuWinAttrSet(win->winId, attr);
}

void MdMessWinAttrReset(MDMESS_WORK *mess, int winNo, u32 attr)
{
    MDMESS_WIN *win = &mess->win[winNo];
    HuWinAttrReset(win->winId, attr);
}

void MdMessWinSprUpdate(MDMESS_WORK *mess)
{
    MDMESS_SPR *spr = &mess->spr;
    MDSPRITE_WORK *sprite = sysP->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVec2f *pos1 = MdSpritePosGet(sprite, 0, 1);
    HuVec2f *pos2 = MdSpritePosGet(sprite, 0, 2);
    HuVec2f *pos0 = MdSpritePosGet(sprite, 0, 0);
    HuVec2f *scale1 = MdSpriteScaleGet(sprite, 0, 1);
    HuVec2f *scale2 = MdSpriteScaleGet(sprite, 0, 2);
    HuVec2f *scale0 = MdSpriteScaleGet(sprite, 0, 0);

    switch(spr->mode) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            MdMessDlgMesSet(mess, 0, -1);
            spr->unk4 = 0;
            spr->unk8 = 0;
            spr->unkC = 0;
            spr->unk10 = 0;
            spr->unk14 = 0;
            spr->unk18 = pos1->y;
            spr->unk1C = pos2->y;
            spr->unk20 = scale0->y;
            if(spr->mode == 1) {
                spr->mode = 7;
            } else if(spr->mode == 2) {
                spr->mode = 8;
            } else if(spr->mode == 3) {
                spr->mode = 9;
            } else if(spr->mode == 4) {
                spr->mode = 10;
            } else if(spr->mode == 5) {
                spr->mode = 11;
            } else if(spr->mode == 6) {
                spr->mode = 12;
            }
            break;
        
        case 7:
            spr->unk8 += 1.0f/30;
            if(spr->unk8 <= 0) {
                spr->unk8 = 0;
            }
            if(spr->unk8 >= 1) {
                spr->unk8 = 1;
            }
            spr->unk10 = HuSin(180*spr->unk8);
            MdMathLerp(&pos1->y, -28, -2, spr->unk10);
            MdMathLerp(&pos2->y, 32, 2, spr->unk10);
            MdMathLerp(&scale0->y, 8, 0, spr->unk10);
            if(spr->unk8 >= 1) {
                spr->mode = 0;
            }
            break;
        
        case 8:
            spr->unk8 += 1.0f/15;
            if(spr->unk8 <= 0) {
                spr->unk8 = 0;
            }
            if(spr->unk8 >= 1) {
                spr->unk8 = 1;
            }
            spr->unk10 = HuSin(90*spr->unk8);
            MdMathLerp(&pos1->y, spr->unk18, -2, spr->unk10);
            MdMathLerp(&pos2->y, spr->unk1C, 2, spr->unk10);
            MdMathLerp(&scale0->y, spr->unk20, 0, spr->unk10);
            if(spr->unk8 >= 1) {
                            spr->mode = 13;
            }
            break;
        
        case 9:
            spr->unk8 += 1.0f/15;
            if(spr->unk8 <= 0) {
                spr->unk8 = 0;
            }
            if(spr->unk8 >= 1) {
                spr->unk8 = 1;
            }
            spr->unk10 = HuSin(90*spr->unk8);
            MdMathLerp(&pos1->y, spr->unk18, -28, spr->unk10);
            MdMathLerp(&pos2->y, spr->unk1C, 32, spr->unk10);
            MdMathLerp(&scale0->y, spr->unk20, 8, spr->unk10);
            if(spr->unk8 >= 1) {
                spr->mode = 0;
            }
            break;
        
        case 10:
            if(spr->unk4 == 0) {
                spr->unk8 += 1.0f/15;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, spr->unk18, -2, spr->unk10);
                MdMathLerp(&pos2->y, spr->unk1C, 2, spr->unk10);
                MdMathLerp(&scale0->y, spr->unk20, 0, spr->unk10);
                if(spr->unk8 >= 1) {
                                        spr->unk8 = 0;
                                        spr->unk4++;
                }
            } else if(spr->unk4 == 1) {
                spr->unk8 += 1.0f/15;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(180*spr->unk8);
                MdMathLerp(&pos1->y, -2, 0, spr->unk10);
                MdMathLerp(&pos2->y, 2, 0, spr->unk10);
                MdMathLerp(&scale1->x, 72, 0, spr->unk10);
                MdMathLerp(&scale2->x, 72, 0, spr->unk10);
                MdMathLerp(&scale0->x, 1, 0, spr->unk10);
                if(spr->unk8 >= 1) {
                                        spr->unk8 = 0;
                                        spr->unk4++;
                }
            } else if(spr->unk4 == 2) {
                spr->unk8 += 1.0f/15;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, -2, -28, spr->unk10);
                MdMathLerp(&pos2->y, 2, 32, spr->unk10);
                MdMathLerp(&scale0->y, 0, 8, spr->unk10);
                if(spr->unk8 >= 1) {
                            spr->mode = 0;
                }
            }
            break;
        
        case 11:
            if(spr->unk4 == 0) {
                spr->unk8 += 1.0f/15;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, spr->unk18, -2, spr->unk10);
                MdMathLerp(&pos2->y, spr->unk1C, 2, spr->unk10);
                MdMathLerp(&scale0->y, spr->unk20, 0, spr->unk10);
                if(spr->unk8 >= 1) {
                                        spr->unk8 = 0;
                                        spr->unk4++;
                }
            } else if(spr->unk4 == 1) {
                spr->unk8 += 1.0f/12;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, -2, 0, spr->unk10);
                MdMathLerp(&pos2->y, 2, 0, spr->unk10);
                MdMathLerp(&scale1->x, 72, 0, spr->unk10);
                MdMathLerp(&scale2->x, 72, 0, spr->unk10);
                MdMathLerp(&scale0->x, 1, 0, spr->unk10);
                if(spr->unk8 >= 1) {
                            spr->mode = 0;
                }
            }
            break;
        
        case 12:
            if(spr->unk4 == 0) {
                spr->unk8 += 1.0f/12;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, 0, -2, spr->unk10);
                MdMathLerp(&pos2->y, 0, 2, spr->unk10);
                MdMathLerp(&scale1->x, 0, 72, spr->unk10);
                MdMathLerp(&scale2->x, 0, 72, spr->unk10);
                MdMathLerp(&scale0->x, 0, 1, spr->unk10);
                if(spr->unk8 >= 1) {
                                        spr->unk8 = 0;
                                        spr->unk4++;
                }
            } else if(spr->unk4 == 1) {
                spr->unk8 += 1.0f/15;
                if(spr->unk8 <= 0) {
                    spr->unk8 = 0;
                }
                if(spr->unk8 >= 1) {
                    spr->unk8 = 1;
                }
                spr->unk10 = HuSin(90*spr->unk8);
                MdMathLerp(&pos1->y, -2, -28, spr->unk10);
                MdMathLerp(&pos2->y, 2, 32, spr->unk10);
                MdMathLerp(&scale0->y, 0, 8, spr->unk10);
                if(spr->unk8 >= 1) {
                            spr->mode = 0;
                }
            }
            break;
        
        case 13:
            break;
    }
}

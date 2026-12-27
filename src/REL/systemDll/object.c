#define _MATH_H
#include "REL/systemDll/work.h"
#include "stdarg.h"
#include "string.h"
#include "stdio.h"

// TODO(shared header): these belong in include/REL/systemDll.h
void MdCameraCreate(MDCAMERA_WORK *cameraWork);
void MdCameraUpdate(MDCAMERA_WORK *cameraWork);
void MdCameraPrint(MDCAMERA_WORK *cameraWork);
void MdLightCreate(MDLIGHT *light);
void MdLightDebug(MDLIGHT *light);
void MdLightUpdateData(MDLIGHT *light);
void MdLightPrint(MDLIGHT *light);

void MdObjDebugFontCreate(OMOBJ *obj);
void MdObjDebugFontMain(OMOBJ *obj);
void MdObjPadMain(OMOBJ *obj);
void MdObjCameraCreate(OMOBJ *obj);
void MdObjCameraMain(OMOBJ *obj);
void MdObjLightCreate(OMOBJ *obj);
void MdObjLightMain(OMOBJ *obj);
void MdDebugFontCreate(MDDEBUGFONT_WORK *debugFont);
void MdDebugFontUpdate(MDDEBUGFONT_WORK *debugFont);
void MdDebugFontPrint(const char *str, ...);

static s32 MdlFileTbl[20] = {
    0x008B0000, 0x008C0000, 0x00320000, 0x00330000, 0x00B60000,
    0x00B70000, 0x00EC0000, 0x00ED0000, 0x00E50000, 0x00E60000,
    0x00160000, 0x00170000, 0x00DF0000, 0x00E00000, 0x002C0000,
    0x002D0000, 0x00C80000, 0x00C90000, 0x00AF0000, 0x00B00000,
};

char *MdToueiHookNameTbl[10] = {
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
};

void MdObjDebugFontCreate(OMOBJ *obj)
{
    MDDEBUGFONT_WORK *debugFont = obj->data;
    MdDebugFontCreate(debugFont);
    obj->objFunc = MdObjDebugFontMain;
}

void MdObjDebugFontMain(OMOBJ *obj)
{
    SYS *sys = &sysWork;
    MDDEBUGFONT_WORK *debugFont = obj->data;
    static char *ctrlStr[5] = {
        "nop",
        "camera",
        "mess",
        "filter",
        "light"
    };
    int *ctrl = &sys->ctrl.sel;
    MdDebugFontUpdate(debugFont);
    if(sys->mode == 0) {
        if(HuPadBtnDown[0] & PAD_BUTTON_LEFT) {
            if(--(*ctrl) == -1) {
                *ctrl = 1;
            }
        }
        if(HuPadBtnDown[0] & PAD_BUTTON_RIGHT) {
            *ctrl = ++(*ctrl) % 2;
        }
        MdDebugFontPrint("<- %s ->", ctrlStr[*ctrl]);
        MdDebugFontPrint("X : FONT COLOR");
        MdDebugFontPrint("Y : FONT ONOFF");
    } else if(sys->mode == 1) {
        if(HuPadBtnDown[0] & PAD_BUTTON_LEFT) {
            if(--(*ctrl) == -1) {
                *ctrl = 4;
            }
        }
        if(HuPadBtnDown[0] & PAD_BUTTON_RIGHT) {
            *ctrl = ++(*ctrl) % 5;
        }
        MdDebugFontPrint("<- %s ->", ctrlStr[*ctrl]);
        MdDebugFontPrint("X : FONT COLOR");
        MdDebugFontPrint("Y : FONT ONOFF");
    }
}

void MdDebugFontCreate(MDDEBUGFONT_WORK *debugFont)
{
    debugFont->createF = TRUE;
    debugFont->printF = FALSE;
    debugFont->color = 14;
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

void MdDebugFontPrint(const char *str, ...)
{
    SYS *sys = &sysWork;
    MDDEBUGFONT_WORK *debugFont = sys->debugFont;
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

void MdObjPadMain(OMOBJ *obj)
{
    SYS *sys = &sysWork;
    int i;
    for(i=0; i<4; i++) {
        sys->pad.DStkDown[i] = HuPadDStk[i] & ~sys->pad.DStk[i];
        sys->pad.DStk[i] = HuPadDStk[i];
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
    SYS *sys = &sysWork;
    MDCAMERA_WORK *camera = obj->data;
    int *ctrl = &sys->ctrl.sel;
    MdCameraUpdate(camera);
    if(sys->mode != -1 && *ctrl == 1) {
        MdCameraPrint(camera);
    }
}

void MdObjLightCreate(OMOBJ *obj)
{
    MDLIGHT *light = obj->data;
    MdLightCreate(light);
    obj->objFunc = MdObjLightMain;
}

void MdObjLightMain(OMOBJ *obj)
{
    SYS *sys = &sysWork;
    MDLIGHT *light = obj->data;
    int *ctrl = &sys->ctrl.sel;
    if(sys->mode != -1 && *ctrl == 4) {
        MdLightDebug(light);
    }
    MdLightUpdateData(light);
    if(sys->mode != -1 && *ctrl == 4) {
        MdLightPrint(light);
    }
}

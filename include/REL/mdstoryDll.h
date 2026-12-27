#ifndef _MDSTORYDLL_H
#define _MDSTORYDLL_H

#include "msm_se.h"
#include "msm_stream.h"
#include "msm.h"
#include "game/audio.h"

#include "game/object.h"
#include "game/printfunc.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/pad.h"
#include "game/disp.h"

#include "messdir_enum.h"

enum {
    MESS_STORYMODE_SYS_ENTER = MESSNUM(MESS_STORYMODE_SYS, 0),
    MESS_STORYMODE_SYS_CONTINUE, //1
    MESS_STORYMODE_SYS_NEW_WARN, //2
    MESS_STORYMODE_SYS_QUIT, //3
    MESS_STORYMODE_SYS_START, //4
    MESS_STORYMODE_SYS_CHRSEL, //5
    MESS_STORYMODE_SYS_6, //6
    MESS_STORYMODE_SYS_DIFSEL, //7
    MESS_STORYMODE_SYS_WORLD_CONFIRM, //8
    MESS_STORYMODE_SYS_WORLD_RETRY, //9
    MESS_STORYMODE_SYS_WORLD_START, //10
    MESS_STORYMODE_SYS_WORLD = MESSNUM(MESS_STORYMODE_SYS, 0x15), //0x15+worldNo
    MESS_STORYMODE_SYS_START_YES = MESSNUM(MESS_STORYMODE_SYS, 0x1A)
};

#define MDMATH_OSC_0 0
#define MDMATH_OSC_90 1
#define MDMATH_OSC_90_REV 2
#define MDMATH_OSC_180 3
#define MDMATH_OSC_360 4
#define MDMATH_OSC_540 5
#define MDMATH_OSC_720 6


#define MD_OVLCALL_GOTO 0
#define MD_OVLCALL_CALL 1
#define MD_OVLCALL_RETURN 2

#define MDMESS_WIN_SPEAKER 0
#define MDMESS_WIN_NOSPEAKER 1
#define MDMESS_WIN_LIST_END -1

#define MDMATH_CURVE_SAMPLE_MAX 8


#define MDLIGHT_MAX 1

#define MdProcCall(idx, arg) MdProcTbl[idx](arg)
#define MdProcWait(idx, arg) do { \
    while(!MdProcCall(idx, arg)) { \
        HuPrcVSleep(); \
    } \
} while(0)

#define MDSPR_GRP_MEMBERNO(grp, spr) ((spr)-(grp##_START))

#define MDSPR_GRP_INFO_DEFINE(grp, posX, posY) { grp##_START, grp##_END, posX, posY }

enum {
    MD_LOAD_STATE_NONE,
    MD_LOAD_STATE_BOARD_LOAD,
    MD_LOAD_STATE_WAIT,
    MD_LOAD_STATE_CHAR_LOAD,
    MD_LOAD_STATE_LOAD,
    MD_LOAD_STATE_DONE
};

enum {
    MDMATH_CURVE_STD_BOUNCE, //0
    MDMATH_CURVE_STD_LINE, //1
    MDMATH_CURVE_STD_MAX // 2
};

enum {
    MD_DEBUGFONT_CTRL_NOP, //0
    MD_DEBUGFONT_CTRL_CAMERA, //1
    MD_DEBUGFONT_CTRL_LIGHT, //2
    MD_DEBUGFONT_CTRL_MODEL, //3
    MD_DEBUGFONT_CTRL_MAX //4
};

enum {
    MDCAMERA_BG, //0
    MDCAMERA_MAIN, //1
    MDCAMERA_FG, //2
    MDCAMERA_MAX //3
};

enum {
    MDCAMERA_FOCUS_TARGET, // 0
    MDCAMERA_FOCUS_POS, //1
    MDCAMERA_FOCUS_MAX //2
};

enum {
    MDMESS_WIN_MAIN, //0
    MDMESS_WIN_HELP, //1
    MDMESS_WIN_MAX //2
};

enum {
    MDLIGHT_TYPE_NOP, //0
    MDLIGHT_TYPE_G_DIRECT, //1
    MDLIGHT_TYPE_L_DIRECT, //2
    MDLIGHT_TYPE_G_POINT, //3
    MDLIGHT_TYPE_L_POINT, //4
    MDLIGHT_TYPE_G_SPOT, //5
    MDLIGHT_TYPE_L_SPOT, //6
    MDLIGHT_TYPE_MAX
};

typedef void (*MD_FUNC)(void);
typedef BOOL (*MD_PROC)(int param);


enum {
    MDSPR_ANIM_WIN_FRAME, //0
    MDSPR_ANIM_WIN_BG, //1
    MDSPR_ANIM_CURSOR, //2
    MDSPR_ANIM_3, //3
    MDSPR_ANIM_4, //4
    MDSPR_ANIM_5, //5
    MDSPR_ANIM_6, //6
    MDSPR_ANIM_7, //7
    MDSPR_ANIM_8, //8
    MDSPR_ANIM_9, //9
    MDSPR_ANIM_MAX //10
};

enum {
    MDSPR_WIN_FRAME_TOP, //0
    MDSPR_WIN_FRAME_BOTTOM, //1
    MDSPR_WIN_BG, //2
    MDSPR_CURSOR_LR_R, //3
    MDSPR_CURSOR_LR_L, //4
    MDSPR_CURSOR_UDLR_R, //5
    MDSPR_CURSOR_UDLR_L, //6
    MDSPR_CURSOR_UDLR_U, //7
    MDSPR_CURSOR_UDLR_D, //8
    MDSPR_CURSOR_GLOW_UDLR_R, //9
    MDSPR_CURSOR_GLOW_UDLR_L, //10
    MDSPR_CURSOR_GLOW_UDLR_U, //11
    MDSPR_CURSOR_GLOW_UDLR_D, //12
    MDSPR_13, //13
    MDSPR_14, //14
    MDSPR_MAX //15
};

enum {
    MDSPR_GRP_WIN, //0
    MDSPR_GRP_CURSOR_LR, //1
    MDSPR_GRP_CURSOR_UDLR, //2
    MDSPR_GRP_13, //3
    MDSPR_GRP_14, //4
    MDSPR_GRP_MAX //5
};

enum {
    MDSTORY_OBJ_DEBUGFONT, // 0
    MDSTORY_OBJ_PAD, //1
    MDSTORY_OBJ_CAMERA, //2
    MDSTORY_OBJ_LIGHT, //3
    MDSTORY_OBJ_MAX //4
};

enum {
    MDMODEL_STAR, //0 (0x95001C)
    MDMODEL_STAGE, //1 (0x95001D)
    MDMODEL_STAGE_BG, //2 (0x95001E)
    MDMODEL_CHR0, //3
    MDMODEL_CHR1, //4
    MDMODEL_CHR2, //5
    MDMODEL_CHR3, //6
    MDMODEL_CHR4, //7
    MDMODEL_CHR5, //8
    MDMODEL_CHR6, //9
    MDMODEL_TOUEI0, //10 (7 linked models using Touei*MatHook)
    MDMODEL_TOUEI1, //11
    MDMODEL_TOUEI2, //12
    MDMODEL_TOUEI3, //13
    MDMODEL_TOUEI4, //14
    MDMODEL_TOUEI5, //15
    MDMODEL_TOUEI6, //16
    MDMODEL_TOUEI_OBJ0, //17
    MDMODEL_TOUEI_OBJ1, //18
    MDMODEL_TOUEI_OBJ2, //19
    MDMODEL_TOUEI_OBJ3, //20
    MDMODEL_TOUEI_OBJ4, //21
    MDMODEL_22, //22 (0x950022)
    MDMODEL_23, //23 (0x950020)
    MDMODEL_RING, //24 (0x950021)
    MDMODEL_FONTBGFILTER, //25
    MDMODEL_MAX //26
};

#define MDMODEL_CHR_MAX 7
#define MDMODEL_TOUEI_MAX 7
#define MDMODEL_TOUEI_OBJ_MAX 5

enum {
    MDMODEL_MOT_STAR_0, //0
    MDMODEL_MOT_STAR_1, //1
    MDMODEL_MOT_STAR_2, //2
    MDMODEL_MOT_CHR0, //3 (3 motions per character)
    MDMODEL_MOT_MAX = 24
};

enum {
    MDMODEL_ANIM_TOUEI0, //0
    MDMODEL_ANIM_TOUEI1, //1
    MDMODEL_ANIM_MAX //2
};

#define MDSTORY_TEXBUF_MAX 7
#define MDSTORY_TEXBUF_W 64
#define MDSTORY_TEXBUF_H 64

typedef struct MdDebugFontWork_s {
    BOOL createF; //0x00
    int ctrl; //0x04
    BOOL printF; //0x08
    int color; //0x0C
    s16 posX; //0x10
    s16 posY; //0x12
    s16 ofsY; //0x14
    s16 rowOfsY; //0x16
    s16 rowH; //0x18
    s16 maxLen; //0x1A
    float size; //0x1C
} MDDEBUGFONT_WORK;

typedef struct MdPadWork_s {
    u16 DStkDown[4];
    u16 DStk[4];
} MDPAD_WORK;

typedef struct MdCameraTypeInfo_s {
    int bit;
    int focusType;
} MDCAMERA_TYPE_INFO;

typedef struct MdCameraRect_s {
    float x;
    float y;
    float w;
    float h;
} MDCAMERA_RECT;

typedef struct MdCameraParam_s {
    HuVecF hvr;
    HuVecF center;
} MDCAMERA_PARAM;

typedef struct MdCamera_s {
    u16 bit; //0x00
    int focusType; //0x04
    HuVecF pos; //0x08
    HuVecF target; //0x14
    HuVecF cross; //0x20
    HuVecF up; //0x2C
    HuVecF dir; //0x38
    HuVecF hvr; //0x44
    float unk50;
    HuVecF center; //0x54
    HuVecF unk60[3];
    float fovy; //0x84
} MDCAMERA;

typedef struct MdCameraWork_s {
    BOOL createF; //0x00
    MDDEBUGFONT_WORK *debugFont; //0x04
    MDCAMERA camera[MDCAMERA_MAX]; //0x08
    int selCamera;
} MDCAMERA_WORK;

typedef struct MdLight_s {
    s16 type; //0x00
    HU3DLIGHTID gLightId; //0x02
    HU3DLLIGHTID lLightId; //0x04
    HuVecF hvr; //0x08
    HuVecF center; //0x14
    HuVecF pos; //0x20
    HuVecF target; //0x2C
    HuVecF lightPos; //0x38
    HuVecF lightDir; //0x44
    GXColor rgb; //0x50
} MDLIGHT;

typedef struct MdLightWork_s {
    BOOL createF; //0x00
    int lightSel; //0x04
    MDDEBUGFONT_WORK *debugFont; //0x08
    MDLIGHT light[MDLIGHT_MAX]; //0x0C
} MDLIGHT_WORK;

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDSPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDSPR_MAX]; //0x28
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0x46
} MDSPRITE_WORK;

typedef struct MdModelDebugInfo_s {
    char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_DEBUG_INFO;

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0x34
    HU3DANIMID animId[MDMODEL_ANIM_MAX]; //0x64
    HuVecF *posP[MDMODEL_MAX]; //0x68
    HuVecF *rotP[MDMODEL_MAX]; //0xD0
    HuVecF *scaleP[MDMODEL_MAX]; //0x138
} MDMODEL_WORK;

typedef struct MdMessWin_s {
    s16 mode;
    HUWINID winId; //0x02
    s16 choice; //0x04
    s16 unk6;
    s16 type; //0x08
    s16 unkA;
} MDMESS_WIN;

typedef struct MdMess_s {
    MDMESS_WIN win[MDMESS_WIN_MAX];
} MDMESS_WORK;

typedef struct MdSprInfo_s {
    s16 animNo; //0x00
    s16 pri; //0x02
    HuVec2f pos; //0x04
    HuVec2f scale; //0xC
    float tpLvl; //0x14
} MDSPR_INFO;

typedef struct MdSprGrpInfo_s {
    s16 start; //0x00
    s16 end; //0x02
    float posX; //0x04
    float posY; //0x08
} MDSPR_GRP_INFO;

typedef struct MdTexBufUnit_s {
    void *addr; //0x00
    GXTexObj texObj; //0x04
    s16 posX; //0x24
    s16 posY; //0x26
    u16 w; //0x28
    u16 h; //0x2A
    GXTexFmt texFmt; //0x2C
} MDTEXBUF_UNIT;

typedef struct MdTexBufWork_s {
    MDTEXBUF_UNIT unit[MDSTORY_TEXBUF_MAX]; //0x00
} MDTEXBUF_WORK;

typedef struct MdRing_s {
    BOOL disp; //0x00
    int mode; //0x04
    GXColor color; //0x08
    GXColor endColor; //0x0C
    int unk10;
    float time; //0x14
    float ofsTime; //0x18
    float t; //0x1C
    float ofsT; //0x20
    int mdlNo; //0x24
    HuVecF **posP; //0x28
    HuVecF **rotP; //0x2C
    HuVecF **scaleP; //0x30
    int baseMdlNo; //0x34
    HuVecF baseOfs; //0x38
} MDRING;

typedef struct MdRingWork_s {
    MDRING ring[1]; //0x00
    float scale; //0x44
} MDRING_WORK;

typedef struct MdStoryPlayerSpr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
} MDSTORY_PLAYERSPR;

typedef struct MdStoryChr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
    HuVecF origPos; //0x14
    HuVecF pos; //0x20
    HuVecF origRot; //0x2C
    HuVecF rot; //0x38
} MDSTORY_CHR;

typedef struct MdStoryStar_s {
    s16 unk0;
    s16 mode; //0x02
    s16 motNext; //0x04
} MDSTORY_STAR;

typedef struct Sys_s {
    int subMode; //0x00
    int unk4;
    int flowTime; //0x08
    int flowMode; //0x0C
    int ovlCallMode; //0x10
    OMOVL nextDll; //0x14
    s8 exitF; //0x18
    s8 skipWipeF; //0x19
    s8 unk1A; //0x1A
    s8 unk1B[4]; //0x1B
    s8 unk1F[4]; //0x1F
    s8 unk23[4]; //0x23
    s8 unk27[4]; //0x27 (only [0] is used as a selection)
    s8 unk2B[4]; //0x2B
    s8 unk2F; //0x2F
    s8 unk30; //0x30
    u8 unk31[3]; //0x31
    OMOBJMAN *objman; //0x34
    HUPROCESS *mainProc; //0x38
    HUPROCESS *loadProc; //0x3C
    HUPROCESS *starProc; //0x40
    HUPROCESS *playerSprProc; //0x44
    HUPROCESS *chrProc; //0x48
    HUPROCESS *ringProc; //0x4C
    HUPROCESS *mainWinProc; //0x50
    HUPROCESS *textWinProc; //0x54
    OMOBJ *obj[MDSTORY_OBJ_MAX]; //0x58
    OMOVLHIS *ovlHis; //0x68
    s32 evtNo; //0x6C
    s16 loadState; //0x70
    s16 loadAsyncStat; //0x72
    unsigned int loadDir; //0x74
    s16 loadProcReady; //0x78
    MDDEBUGFONT_WORK *debugFont; //0x7C
    MDPAD_WORK *pad; //0x80
    MDCAMERA_WORK *camera; //0x84
    MDLIGHT_WORK *light; //0x88
    MDSPRITE_WORK *sprite; //0x8C
    MDMODEL_WORK *model; //0x90
    MDTEXBUF_WORK *texbuf; //0x94
    MDSTORY_STAR *star; //0x98
    MDRING_WORK *ring; //0x9C
    MDSTORY_PLAYERSPR playerSpr[1]; //0xA0
    MDSTORY_CHR chr[MDMODEL_CHR_MAX]; //0xB4
    MDMESS_WORK *mess; //0x290
    BOOL initF[6]; //0x294
    int cursorMode; //0x2AC
    int unk2B0;
    float time[7]; //0x2B4
    float t[7]; //0x2D0
    float curveTime[8]; //0x2EC
    float curveSlope[25]; //0x30C
} SYS;

extern SYS *sys;
extern SYS *sysP;
extern SYS sysWork;

void MdMain(void);
void MdInit(void);
void MdClose(void);

void MdObjDebugFontCreate(OMOBJ *obj);
void MdObjDebugFontMain(OMOBJ *obj);
void MdObjPadMain(OMOBJ *obj);
void MdObjCameraCreate(OMOBJ *obj);
void MdObjCameraMain(OMOBJ *obj);
void MdObjLightCreate(OMOBJ *obj);
void MdObjLightMain(OMOBJ *obj);

void MdDebugFontCreate(MDDEBUGFONT_WORK *debugFont);
void MdDebugFontUpdate(MDDEBUGFONT_WORK *debugFont);
void MdDebugFontPrint(MDDEBUGFONT_WORK *debugFont, const char *str, ...);

void MdCameraCreate(MDCAMERA_WORK *cameraWork);
void MdCameraDebug(MDCAMERA_WORK *cameraWork);
void MdCameraUpdate(MDCAMERA_WORK *cameraWork);
void MdCameraPrint(MDCAMERA_WORK *cameraWork);
void MdCameraPosSet(MDCAMERA *camera, float h, float v, float r, float cx, float cy, float cz);

void MdLightCreate(MDLIGHT_WORK *lightWork);
void MdLightUpdate(MDLIGHT_WORK *lightWork);
void MdLightUpdateData(MDLIGHT *light);
void MdLightDebug(MDLIGHT_WORK *lightWork);
void MdLightPrint(MDLIGHT_WORK *lightWork);

void MdMessCreate(MDMESS_WORK *mess);
void MdMessKill(MDMESS_WORK *mess);
void MdMessMain(MDMESS_WORK *mess, int winNo);
void MdMessWinOpen(MDMESS_WORK *mess, int winNo, s16 type, s16 frame, s16 drawNo, s16 pri, float posX, float posY, s16 w, s16 h, float bgTPLvl);
void MdMessWinClose(MDMESS_WORK *mess, int winNo);
void MdMessWinKill2(MDMESS_WORK *mess, int winNo);
void MdMessWinPosSet(MDMESS_WORK *mess, int winNo, float posX, float posY);

void MdMessWinSpeedSet(MDMESS_WORK *mess, int winNo, s16 speed);
void MdMessWinAttrSet(MDMESS_WORK *mess, int winNo, u32 attr);
void MdMessWinAttrReset(MDMESS_WORK *mess, int winNo, u32 attr);
void MdMessWinPad1Set(MDMESS_WORK *mess, int winNo);
void MdMessWinMesSet(MDMESS_WORK *mess, int winNo, BOOL choice, ...);
BOOL MdMessWinCheck(MDMESS_WORK *mess, int winNo);
s16 MdMessWinChoiceNowGet(MDMESS_WORK *mess, int winNo);
void MdMessWinChoiceSet(MDMESS_WORK *mess, int winNo, s16 choice);
int MdMessWinChoiceGet(MDMESS_WORK *mess, int winNo);
void MdMessWinHomeClear(MDMESS_WORK *mess, int winNo);
s16 MdMessWinStatGet(MDMESS_WORK *mess, int winNo);

Mtx *MdMathMatrixDir(HuVecF *start, HuVecF *end);
void MdMathMatrixRot(Mtx *matrix, HuVecF *rot);

void MdMathClamp(float *val, float min, float max);

void MdMathAngleClamp(float *angle);


void MdMathOscillate(int type, float *in, float *out, float t);
void MdMathLerp(float *out, float a, float b, float t);
void MdMathLerpOfs(float *out, float a, float b, float t, float ofs);
void MdMathLerpColor(u8 *out, float a, float b, float t);
void MdMathLerpScale(HuVecF *out, float a, float b, float t);
void MdMathLerpScaleOfs(HuVecF *out, float a, float b, float t, float ofs);
void MdMathStdCurveGet(int type, float *in, float *out, float t);

void MdMathCurveInit(int sampleNum, float *sampleT, float *sample, float *sampleSlope);
void MdMathCurveGet(float *out, int sampleNum, float *sampleT, float *sample, float *sampleSlope, float t);
void MdMathStdCurveInit(void);

void MdSpriteCreate(MDSPRITE_WORK *sprite);
HuVec2f *MdSpritePosGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
HuVec2f *MdSpriteScaleGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
float *MdSpriteAlphaGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);

void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF);
HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo);


void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera);
void MdToueiTexBufInit(void);
void MdToueiMdlInit(void);
void MdToueiLayerHook(s16 layerNo);
void MdTexBufObjPosSet(MDTEXBUF_UNIT *unit, HU3DMODELID modelId, char *objName, u16 cameraBit, HuVecF *ofsP);
void MdTexBufPosSet(MDTEXBUF_UNIT *unit, HuVecF *posP, u16 cameraBit);


void MdRingCreate(void);
void MdRingMain(void);
void MdRingDispSet(int no, BOOL dispF);
void MdRingOfsSet(int no, float x, float y, float z);
void MdRingScaleSet(int no, float scale);
void MdRingModeSet(int no, int mode);
void MdRingMdlSet(int no, int mdlNo);
void MdRingColorReset(int no);


#endif
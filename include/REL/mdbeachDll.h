#ifndef _MDBEACHDLL_H
#define _MDBEACHDLL_H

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
    MDCAMERA_MAX //2
};

enum {
    MDCAMERA_FOCUS_TARGET, // 0
    MDCAMERA_FOCUS_POS, //1
    MDCAMERA_FOCUS_MAX //2
};

enum {
    MDMESS_WIN_MAIN, //0
    MDMESS_WIN_HELP, //1
    MDMESS_WIN_TEAM1, //2
    MDMESS_WIN_TEAM2, //3
    MDMESS_WIN_4, //4
    MDMESS_WIN_MAX //5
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


enum {
    MDBEACH_OBJ_DEBUGFONT, //0
    MDBEACH_OBJ_PAD, //1
    MDBEACH_OBJ_CAMERA, //2
    MDBEACH_OBJ_LIGHT, //3
    MDBEACH_OBJ_MAX //4
};

enum {
    MDBEACH_LOAD_STATE_NONE, //0
    MDBEACH_LOAD_STATE_BOARD_LOAD, //1
    MDBEACH_LOAD_STATE_WAIT, //2
    MDBEACH_LOAD_STATE_CHAR_LOAD, //3
    MDBEACH_LOAD_STATE_DONE //4
};

enum {
    MDBEACH_FLOW_INIT, //0
    MDBEACH_FLOW_1, //1
    MDBEACH_FLOW_2, //2
    MDBEACH_FLOW_3, //3
    MDBEACH_FLOW_4, //4
    MDBEACH_FLOW_5, //5
    MDBEACH_FLOW_MAX //6
};

#define MDBEACH_PROC_MAX 13

#define MDBEACH_MDL_MAX 53
#define MDBEACH_MOT_MAX 33
#define MDBEACH_ANIM_MAX 4

#define MDBEACH_SPR_ANIM_MAX 18
#define MDBEACH_SPR_MAX 30
#define MDBEACH_SPR_GRP_MAX 9

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDBEACH_SPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDBEACH_SPR_MAX]; //0x48
    HUSPRGRPID grpId[MDBEACH_SPR_GRP_MAX]; //0x84
} MDSPRITE_WORK;

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDBEACH_MDL_MAX]; //0x00
    HU3DMOTID motId[MDBEACH_MOT_MAX]; //0x6A
    HU3DANIMID animId[MDBEACH_ANIM_MAX]; //0xAC
    HuVecF *posP[MDBEACH_MDL_MAX]; //0xB4
    HuVecF *rotP[MDBEACH_MDL_MAX]; //0x188
    HuVecF *scaleP[MDBEACH_MDL_MAX]; //0x25C
} MDMODEL_WORK;

typedef struct MdModelDebugInfo_s {
    char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_DEBUG_INFO;

typedef struct MdBeachStar_s {
    s16 unk0;
    s16 mode; //0x02
    s16 motNext; //0x04
    char unk6[0xE];
} MDBEACH_STAR;

typedef struct MdBeachChr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
    float speed; //0x14
    float startSpeed; //0x18
    float startRot; //0x1C
} MDBEACH_CHR;

typedef struct MdBeachPlayerSpr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
} MDBEACH_PLAYERSPR;

typedef struct Sys_s {
    int subMode; //0x00
    int unk4;
    int flowTime; //0x08
    int flowMode; //0x0C
    int ovlCallMode; //0x10
    OMOVL nextDll; //0x14
    s8 exitF; //0x18
    s8 skipWipeF; //0x19
    s8 gameType; //0x1A
    s8 playerNum; //0x1B
    s8 prevPlayerNum; //0x1C
    s8 maxPlayerNum; //0x1D
    s8 padConnect[4]; //0x1E
    s8 padEnable[4]; //0x22
    s8 padNoConnect[4]; //0x26
    s8 padNoEnable[4]; //0x2A
    s8 chrSel[4]; //0x2E
    s8 chrSelEnd[4]; //0x32
    s8 comDif[4]; //0x36
    s8 selectF[4]; //0x3A
    s8 teamSel[4]; //0x3E
    s8 comOrder[3]; //0x42
    s8 comIdx; //0x45
    s8 teamCursor; //0x46
    s8 teamPlayer[2][2]; //0x47
    s8 teamGrp[4]; //0x4B
    s8 teamGrpOld[4]; //0x4F
    s8 teamNo[2]; //0x53
    s8 teamOrder[3]; //0x55
    s8 modeSel; //0x58
    s8 modeSelPrev; //0x59
    s8 optSel; //0x5A
    char unk5B;
    OMOBJMAN *objman; //0x5C
    HUPROCESS *mainProc; //0x60
    HUPROCESS *loadProc; //0x64
    HUPROCESS *starProc; //0x68
    HUPROCESS *chrProc; //0x6C
    HUPROCESS *modelProc; //0x70
    HUPROCESS *playerSprProc; //0x74
    HUPROCESS *mainWinProc; //0x78
    HUPROCESS *textWinProc; //0x7C
    HUPROCESS *textWinProc2; //0x80
    OMOBJ *obj[MDBEACH_OBJ_MAX]; //0x84
    OMOVLHIS *ovlHis; //0x94
    s32 evtNo; //0x98
    s16 loadState; //0x9C
    s16 loadAsyncStat; //0x9E
    unsigned int loadDir; //0xA0
    s16 loadProcReady; //0xA4
    char unkA6[2];
    MDDEBUGFONT_WORK *debugFont; //0xA8
    MDPAD_WORK *pad; //0xAC
    MDCAMERA_WORK *camera; //0xB0
    MDLIGHT_WORK *light; //0xB4
    MDSPRITE_WORK *sprite; //0xB8
    MDMODEL_WORK *model; //0xBC
    MDBEACH_STAR *star; //0xC0
    MDBEACH_CHR chr[10]; //0xC4
    MDBEACH_PLAYERSPR playerSpr[4]; //0x204
    MDBEACH_PLAYERSPR playerSprFx[4]; //0x254
    MDMESS_WORK *mess; //0x2A4
    s32 procInit[6]; //0x2A8
    int cursorDir; //0x2C0
    int unk2C4; //0x2C4
    int unk2C8; //0x2C8
    float procTime[5]; //0x2CC
    float procT[5]; //0x2E0
    int unk2F4; //0x2F4
} SYS;

extern SYS *sys;
extern SYS *sysP;
extern SYS sysWork;
extern MD_FUNC MdFlowTbl[MDBEACH_FLOW_MAX];
extern MD_PROC MdProcTbl[MDBEACH_PROC_MAX];


void MdMain(void);
void MdPosAdjustMode(void);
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
void MdMessWinKill(MDMESS_WORK *mess, int winNo);
void MdMessWinPosSet(MDMESS_WORK *mess, int winNo, float posX, float posY);
void MdMessWinScaleSet(MDMESS_WORK *mess, int winNo, float scaleX, float scaleY);
void MdMessWinCenterPosSet(MDMESS_WORK *mess, int winNo, float posX, float posY);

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

void MdSpriteGrpDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF);
HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo);
void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF);
void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera);
void MdToueiMdlInit(void);

#endif

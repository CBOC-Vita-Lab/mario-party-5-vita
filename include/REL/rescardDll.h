#ifndef REL_RESCARDDLL_H
#define REL_RESCARDDLL_H

#include "msm_se.h"
#include "msm_stream.h"
#include "msm.h"
#include "game/audio.h"
#include "game/mg/timer.h"

#include "game/object.h"
#include "game/printfunc.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/pad.h"
#include "game/disp.h"
#include "datadir_enum.h"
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







#define MDLIGHT_MAX 2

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
    MDMESS_WIN_MAX //4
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
typedef BOOL (*MD_PROC)(void);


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

#define RESCARD_DATA(n) DATANUM(DATA_rescard, n)
#define RESCARD_MES(n) MESSNUM(MESS_MPCARD_SYS, n)

// ---- rescard sprite/model work (layout from stage.s) ----
enum { MDSPR_ANIM_MAX = 5, MDSPR_MAX = 18, MDSPR_GRP_MAX = 7 };
enum { MDMODEL_MAX = 0x59, MDMODEL_MOT_MAX = 15, MDMODEL_AMB_MAX = 16 };
enum { MDMODEL_MOT_STAR = 0, MDMODEL_MOT_PIN_A = 2, MDMODEL_MOT_PIN_B = 6, MDMODEL_MOT_PIN_C = 10 };

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDSPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDSPR_MAX]; //0x14
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0x38
    float tpLvl; //0x48
} MDSPRITE_WORK;

enum {
    MDMODEL_STAR = 0,
    MDMODEL_STAGE = 1, // 6 models: base, side, obj1-4
    MDMODEL_STAGE_NUM = 6,
    MDMODEL_PIN = 7, // 4 models
    MDMODEL_CUR = 11, // 4 models
    MDMODEL_PEDESTAL = 15, // 4 models
    MDMODEL_POP_STAR = 19,
    MDMODEL_POP_ZTAR = 20,
    MDMODEL_WIN_STAR = 21, // 22 models
    MDMODEL_WIN_STAR_NUM = 22,
    MDMODEL_WIN_ZTAR = 43, // 11 models
    MDMODEL_WIN_ZTAR_NUM = 11,
    MDMODEL_CARD_STAR = 54, // 4 models
    MDMODEL_CARD_ZTAR = 58, // 4 models
    MDMODEL_CARD_SZTAR = 62, // 4 models
    MDMODEL_DRAW = 66, // 8 models: star + 7 ztar
    MDMODEL_DRAW_NUM = 8,
    MDMODEL_EFF_STARFLASH = 74,
    MDMODEL_EFF_DICEFLASH = 75, // 4 models
    MDMODEL_EFF_CARDFLASH = 79, // 4 models
    MDMODEL_RING = 83,
    MDMODEL_SPOT = 84, // 4 models
    MDMODEL_FONTBGFILTER = 88
};

typedef struct MdSprInfo_s {
    s16 animNo; //0x00
    s16 pri; //0x02
    HuVec2f pos; //0x04
    HuVec2f scale; //0x0C
    float tpLvl; //0x14
} MDSPR_INFO;

typedef struct MdSprGrpInfo_s {
    s16 start; //0x00
    s16 end; //0x02
    float posX; //0x04
    float posY; //0x08
} MDSPR_GRP_INFO;

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0xB2
    HuVecF *posP[MDMODEL_MAX]; //0xD0
    HuVecF *rotP[MDMODEL_MAX]; //0x234
    HuVecF *scaleP[MDMODEL_MAX]; //0x398
    float ambLevel; //0x4FC
    HU3DMODELID ambMdl[MDMODEL_AMB_MAX]; //0x500
} MDMODEL_WORK;

typedef struct MdMessWin_s {
    s16 winId; //0x00
    float unk4; //0x04
    float unk8; //0x08
    float unkC; //0x0C
} MDMESS_WIN;

enum {
    MDMESS_MODE_NONE, //0
    MDMESS_MODE_CREATE, //1
    MDMESS_MODE_CREATE_INSERT, //2
    MDMESS_MODE_WAIT, //3
    MDMESS_MODE_WAIT_CHOICE, //4
    MDMESS_MODE_DONE, //5
    MDMESS_MODE_CHOICE, //6
    MDMESS_MODE_KILL //7
};

typedef struct MdMessInsert_s {
    s32 num; //0x00
    s32 mes[16]; //0x04
    s16 size[16]; //0x44
} MDMESS_INSERT;

typedef struct MdMess_s {
    BOOL createF; //0x00
    u32 mode; //0x04
    s16 winId; //0x08
    s16 unkA; //0x0A
    s16 insertF; //0x0C
    s16 choice; //0x0E
    u32 mesNo; //0x10
    MDMESS_INSERT insert; //0x14
    MDMESS_WIN win[2]; //0x78
} MDMESS_WORK;


// ---- module-specific part ----
// TODO(rescard): SYS fields are filled in as rescard.c is decompiled.
enum {
    RESCARD_OBJ_DEBUGFONT, //0
    RESCARD_OBJ_PAD, //1
    RESCARD_OBJ_CAMERA, //2
    RESCARD_OBJ_LIGHT, //3
    RESCARD_OBJ_MESS, //4
    RESCARD_OBJ_MAX //5
};

typedef struct ResCardScorePlayer_s {
    s8 charNo; //0x00
    s8 padNo; //0x01 (-1 for CPU)
    s8 starNum; //0x02
    s8 ztarNum; //0x03
    s8 type; //0x04
    s8 pedestalF; //0x05
    u8 unk6[2]; //0x06
    int mode; //0x08
    float time; //0x0C
    float t; //0x10
    int unk14; //0x14
} RESCARD_SCORE_PLAYER; // size 0x18

typedef struct ResCardDrawStar_s {
    s8 unk0; //0x00 (0 = star, 1 = ztar)
    s8 unk1; //0x01 (state)
    s8 unk2; //0x02 (model no)
    u8 unk3; //0x03
    float time; //0x04
    float t; //0x08
} RESCARD_DRAWSTAR; // size 0xC

typedef struct ResCardDraw_s {
    int mode; //0x00
    int timer; //0x04
    int maxTime; //0x08
    int playerNo; //0x0C
    int cursor; //0x10
    int starLeft; //0x14
    int revealNo; //0x18
    int revealWait; //0x1C
    RESCARD_DRAWSTAR star[8]; //0x20
} RESCARD_DRAW; // size 0x80

typedef struct ResCardScore_s {
    RESCARD_SCORE_PLAYER player[4]; //0x00
    RESCARD_DRAW draw; //0x60
    int unkE0; //0xE0
    int unkE4; //0xE4 (message mode)
    s16 gameMesId; //0xE8
    s8 unkEA; //0xEA
    s8 firstNum; //0xEB (number of players ranked 1st)
    s8 rankMax; //0xEC (lowest rank)
    s8 rank[4]; //0xED
    u8 unkF1[3]; //0xF1
} RESCARD_SCORE; // size 0xF4

typedef struct ResCardPinStar_s {
    s8 unk0; //0x00
    s8 unk1; //0x01
    s16 mdlNo; //0x02 (model number, -1 if unused)
    float angle; //0x04
    float t; //0x08
} RESCARD_PINSTAR; // size 0xC

typedef struct ResCardFocus_s {
    HuVecF center; //0x00 (camera center at start)
    HuVecF hvr; //0x0C (camera hvr at start)
    HuVecF centerEnd; //0x18
    HuVecF hvrEnd; //0x24
} RESCARD_FOCUS;

typedef struct ResCardPlayer_s {
    int mode; //0x00
    HuVecF pos; //0x04 (spot light position)
    HuVecF target; //0x10 (spot light aim point)
    HuVecF targetBase; //0x1C
    float scaleXY; //0x28
    float time; //0x2C
    float t; //0x30
    float radius; //0x34
    float phase1; //0x38
    float angle; //0x3C
    float phase2; //0x40
    float saveScale; //0x44
    float savePhase1; //0x48
    float savePhase2; //0x4C
} RESCARD_PLAYER; // size 0x50

typedef struct Sys_s {
    int subMode; //0x00
    int unk4; //0x04
    int unk8; //0x08
    int flowTime; //0x0C
    int flowMode; //0x10
    int ovlCallMode; //0x14
    OMOVL nextDll; //0x18
    s8 exitF; //0x1C
    s8 skipWipeF; //0x1D
    u8 unk1E[2]; //0x1E
    OMOBJMAN *objman; //0x20
    HUPROCESS *mainProc; //0x24
    HUPROCESS *starProc; //0x28
    HUPROCESS *pinProc; //0x2C
    HUPROCESS *bgmProc; //0x30
    HUPROCESS *voiceProc; //0x34
    HUPROCESS *loadProc; //0x38
    OMOBJ *obj[RESCARD_OBJ_MAX]; //0x3C
    s16 loadState; //0x50
    s16 loadAsyncStat; //0x52
    unsigned int loadDir; //0x54
    MDDEBUGFONT_WORK *debugFont; //0x58
    MDPAD_WORK *pad; //0x5C
    MDCAMERA_WORK *camera; //0x60
    MDLIGHT_WORK *light; //0x64
    MDMESS_WORK *mess; //0x68
    MDSPRITE_WORK *sprite; //0x6C
    MDMODEL_WORK *model; //0x70
    RESCARD_SCORE *score; //0x74
    RESCARD_PLAYER player[4]; //0x78
    int procState; //0x1B8
    int procState2; //0x1BC
    u8 unk1C0[8]; //0x1C0
    float procTime; //0x1C8
    float procTime2; //0x1CC
    float procT; //0x1D0
    float procT2; //0x1D4
    MGTIMER *timer; //0x1D8
    u8 unk1DC[4]; //0x1DC
} SYS; // size 0x1E0

enum {
    RESCARD_FLOW_INIT, //0
    RESCARD_FLOW_SCORE, //1
    RESCARD_FLOW_DRAW, //2
    RESCARD_FLOW_WIN, //3
    RESCARD_FLOW_MAX //4
};

enum {
    RESCARD_PROC_RESET, //0
    RESCARD_PROC_DARKEN, //1
    RESCARD_PROC_PLAYER_FOCUS, //2
    RESCARD_PROC_STAGE_FOCUS, //3
    RESCARD_PROC_MAX //4
};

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
void MdObjMessCreate(OMOBJ *obj);
void MdObjMessMain(OMOBJ *obj);
void MdLightSetupModel(MDLIGHT_WORK *lightWork);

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
void MdMessMain(MDMESS_WORK *mess);
void MdMessKill(MDMESS_WORK *mess);
void MdMessDlgMesSet(MDMESS_WORK *mess, int mode, u32 mesNo);
void MdMessDlgInsertMesReset(MDMESS_WORK *mess);
void MdMessDlgInsertMesAdd(MDMESS_WORK *mess, int mesNo, s16 size);
void MdMessDlgWinCreateInsert(MDMESS_WORK *mess, u32 mesNo);
void MdMessDlgWinKill(MDMESS_WORK *mess);
void MdMessHelpWinCreate(MDMESS_WORK *mess, int winNo, u32 mesNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo);
void MdMessWinOpen(MDMESS_WORK *mess, int winNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo);
void MdMessWinClose(MDMESS_WORK *mess, int winNo);
void MdMessWinKill(MDMESS_WORK *mess, int winNo);
void MdMessWinPosSet(MDMESS_WORK *mess, int winNo, float posX, float posY);
void MdMessWinHomeClear(MDMESS_WORK *mess, int winNo);
void MdMessWinMesSet(MDMESS_WORK *mess, int winNo, u32 mesNo);
void MdMessWinInsertMesSet(MDMESS_WORK *mess, int winNo, u32 mesNo, u32 insertNo);
BOOL MdMessWinCheck(MDMESS_WORK *mess, int winNo);
s16 MdMessWinChoiceGet(MDMESS_WORK *mess, int winNo);
s16 MdMessWinChoiceNowGet(MDMESS_WORK *mess, int winNo);
void MdMessWinChoiceSet(MDMESS_WORK *mess, int winNo, s16 choice);
s16 MdMessWinStatGet(MDMESS_WORK *mess, int winNo);
void MdMessWinAttrSet(MDMESS_WORK *mess, int winNo, u32 attr);
void MdMessWinAttrReset(MDMESS_WORK *mess, int winNo, u32 attr);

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

void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, int dispF);
HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo);


void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera);

void MdModelAddAmb(MDMODEL_WORK *model, s16 mdlId);
void MdModelRemoveAmb(MDMODEL_WORK *model, s16 mdlId);
void MdModelUpdateAmb(MDMODEL_WORK *model);



#endif

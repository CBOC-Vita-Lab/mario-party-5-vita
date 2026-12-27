#ifndef _MDCARDDLL_H
#define _MDCARDDLL_H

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

#define MDMATH_OSC_0 0
#define MDMATH_OSC_90 1
#define MDMATH_OSC_90_REV 2
#define MDMATH_OSC_180 3
#define MDMATH_OSC_360 4
#define MDMATH_OSC_540 5
#define MDMATH_OSC_720 6

#define MDMATH_CURVE_SAMPLE_MAX 8

#define MDPARTY_TEXBUF_MIRROR 0
#define MDPARTY_TEXBUF_MAX 10

#define MDPARTY_TEXBUF_W 64
#define MDPARTY_TEXBUF_H 64


#define MdProcCall(idx, arg) MdProcTbl[idx](arg)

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
    MD_DEBUGFONT_CTRL_SHADOW, //3
    MD_DEBUGFONT_CTRL_MODEL, //4
    MD_DEBUGFONT_CTRL_MAX //5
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
    MDLIGHT_TYPE_NOP, //0
    MDLIGHT_TYPE_G_DIRECT, //1
    MDLIGHT_TYPE_L_DIRECT, //2
    MDLIGHT_TYPE_G_POINT, //3
    MDLIGHT_TYPE_L_POINT, //4
    MDLIGHT_TYPE_G_SPOT, //5
    MDLIGHT_TYPE_L_SPOT, //6
    MDLIGHT_TYPE_MAX
};

#define MDLIGHT_MAX 1

typedef void (*MD_FUNC)(void);
typedef BOOL (*MD_PROC)(int param);

enum {
    MDMODEL_STAR, //0
    MDMODEL_STAGE, //1
    MDMODEL_BOX, //2
    MDMODEL_PIN_START, //3
    MDMODEL_PIN_END = MDMODEL_PIN_START+20, //23
    MDMODEL_MAN_START, //24 (first is the original, rest are links)
    MDMODEL_MAN_END = MDMODEL_MAN_START+3, //27
    MDMODEL_COM_START, //28 (first is the original, rest are links)
    MDMODEL_COM_END = MDMODEL_COM_START+3, //31
    MDMODEL_FINGER, //32 (also the projection-texture model, see MdToueiMdlInit)
    MDMODEL_CARD_START, //33
    MDMODEL_CARD_END = MDMODEL_CARD_START+4, //37
    MDMODEL_FONTBGFILTER, //38
    MDMODEL_MAX //39
};

#define MDMODEL_PIN_NUM (MDMODEL_PIN_END-MDMODEL_PIN_START+1)
#define MDMODEL_MAN_NUM 4
#define MDMODEL_COM_NUM 4
#define MDMODEL_CARD_NUM (MDMODEL_CARD_END-MDMODEL_CARD_START+1)
#define MDMODEL_AMB_MAX 16
#define MDMODEL_PIN_CHR_NUM 7
#define MDMODEL_PIN_PER_CHR 3
#define MDMODEL_CARD_ROOT MDMODEL_CARD_START
#define MDMODEL_CARD_ITEM (MDMODEL_CARD_START+1)
#define MDMODEL_CARD_EVENT (MDMODEL_CARD_START+2)
#define MDMODEL_CARD_KOOPA (MDMODEL_CARD_START+3)
#define MDMODEL_CARD_STAR (MDMODEL_CARD_START+4)

enum {
    MDMODEL_MOT_STAR_0, //0
    MDMODEL_MOT_STAR_1, //1
    MDMODEL_MOT_PIN_A_START, //2
    MDMODEL_MOT_PIN_B_START = MDMODEL_MOT_PIN_A_START+MDMODEL_PIN_NUM, //23
    MDMODEL_MOT_MAX = MDMODEL_MOT_PIN_B_START+MDMODEL_PIN_NUM //44
};

enum {
    MDMODEL_ANIM_TOUEI, //0
    MDMODEL_ANIM_MAX //1
};

enum {
    MDSPR_ANIM_MAX = 6
};

enum {
    MDSPR_MAX = 13
};

enum {
    MDSPR_GRP_0, //0
    MDSPR_GRP_1, //1
    MDSPR_GRP_2, //2
    MDSPR_GRP_3, //3
    MDSPR_GRP_MAX //4
};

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
    int unk4; //0x04 (unused)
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
    HUSPRID sprId[MDSPR_MAX]; //0x18
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0x32
    float unk3C; //0x3C
} MDSPRITE_WORK;

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0x4E
    HU3DANIMID animId[MDMODEL_ANIM_MAX]; //0xA6
    HuVecF *posP[MDMODEL_MAX]; //0xA8
    HuVecF *rotP[MDMODEL_MAX]; //0x144
    HuVecF *scaleP[MDMODEL_MAX]; //0x1E0
    float ambLvl; //0x27C
    HU3DMODELID ambMdlId[MDMODEL_AMB_MAX]; //0x280
} MDMODEL_WORK;

typedef struct MdShadow_s {
    int cameraBit; //0x00
    float tpLvl; //0x04
    HuVecF hvr; //0x08
    HuVecF center; //0x14
    HuVecF pos; //0x20
    HuVecF target; //0x2C
    HuVecF cross; //0x38
    HuVecF up; //0x44
    HuVecF dir; //0x50
} MDSHADOW;

#define MDSHADOW_MAX 1

typedef struct MdShadowWork_s {
    BOOL createF; //0x00
    int shadowSel; //0x04
    MDDEBUGFONT_WORK *debugFont; //0x08
    MDSHADOW shadow[MDSHADOW_MAX]; //0x0C
} MDSHADOW_WORK;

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

#define MDMESS_WIN_MAX 3

typedef struct MdMessSpr_s {
    int mode; //0x00
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
} MDMESS_SPR;

typedef struct MdMess_s {
    BOOL createF; //0x00
    u32 mode; //0x04
    s16 winId; //0x08
    s16 insertF; //0x0A
    s16 choice; //0x0C
    s16 unkE; //0x0E
    u32 mesNo; //0x10
    MDMESS_INSERT insert; //0x14
    MDMESS_WIN win[MDMESS_WIN_MAX]; //0x78
    MDMESS_SPR spr; //0xA8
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

#define MDCARD_OBJ_MAX 6

enum {
    MDCARD_OBJ_DEBUGFONT, //0
    MDCARD_OBJ_PAD, //1
    MDCARD_OBJ_CAMERA, //2
    MDCARD_OBJ_LIGHT, //3
    MDCARD_OBJ_SHADOW, //4
    MDCARD_OBJ_MESS //5
};

enum {
    MDCARD_LOAD_NONE, //0
    MDCARD_LOAD_LOAD, //1
    MDCARD_LOAD_DONE //2
};

#define MDCARD_CARD_MAX 7

typedef struct MdCardCard_s {
    int unk0; //0x00 (state, see fn_1_84AC)
    int unk4; //0x04
    float oscTime[2]; //0x08
    float oscT[2]; //0x10
    HuVecF pos; //0x18
    HuVecF rot; //0x24
    HuVecF posStart; //0x30
    HuVecF posEnd; //0x3C
    HuVecF rotStart; //0x48
    HuVecF rotEnd; //0x54
} MDCARD_CARD;

typedef struct MdCardPlayer_s {
    int unk0; //0x00 (state, see fn_1_9100)
    float oscTime[2]; //0x04
    float oscT[2]; //0x0C
} MDCARD_PLAYER;

#define MDCARD_MESS(n) MESSNUM(MESS_MPCARD_SYS, (n))
#define MDCARD_TUT(n) MESSNUM(MESS_MPCARD_TUTORIAL, (n))

typedef struct MdCardStar_s {
    int mode; //0x00
    int motNext; //0x04
    float lerpTime; //0x08
    float lerpT; //0x0C
} MDCARD_STAR;

typedef struct MdCardSub_s {
    s16 mode; //0x00
    s16 choice; //0x02
} MDCARD_SUB;

// Fields below are named as the functions using them are decompiled (see mdcard.c)
typedef struct Sys_s {
    int unk0; //0x00
    int unk4; //0x04
    int unk8; //0x08
    int flowTime; //0x0C
    int flowMode; //0x10
    int ovlCallMode; //0x14
    OMOVL nextDll; //0x18
    s8 exitF; //0x1C
    s8 skipWipeF; //0x1D
    s8 unk1E; //0x1E
    s8 unk1F; //0x1F
    s8 unk20; //0x20
    s8 unk21; //0x21
    s8 unk22[4]; //0x22 (pad present flags)
    s8 unk26[4]; //0x26
    s8 unk2A[4]; //0x2A (pad numbers of connected pads, -1 = none)
    s8 unk2E[4]; //0x2E
    s8 unk32[4]; //0x32
    s8 unk36[4]; //0x36
    s8 unk3A; //0x3A
    s8 unk3B[4]; //0x3B
    u8 unk3F; //0x3F
    s16 loadState; //0x40
    s16 loadAsyncStat; //0x42
    unsigned int loadDir; //0x44
    OMOBJMAN *objman; //0x48
    HUPROCESS *mainProc; //0x4C
    HUPROCESS *subProc; //0x50 (proc: fn_1_9A0)
    HUPROCESS *loadProc; //0x54
    HUPROCESS *unk58; //0x58 (proc: fn_1_9100)
    HUPROCESS *unk5C; //0x5C (proc: fn_1_7DA0)
    OMOBJ *obj[MDCARD_OBJ_MAX]; //0x60
    MDDEBUGFONT_WORK *debugFont; //0x78
    MDPAD_WORK *pad; //0x7C
    MDCAMERA_WORK *camera; //0x80
    MDLIGHT_WORK *light; //0x84
    MDSHADOW_WORK *shadow; //0x88
    MDMESS_WORK *mess; //0x8C
    MDSPRITE_WORK *sprite; //0x90
    MDMODEL_WORK *model; //0x94
    MDCARD_SUB sub; //0x98
    MDCARD_CARD card[MDCARD_CARD_MAX]; //0x9C
    MDCARD_PLAYER player[4]; //0x33C
    MDCARD_STAR star; //0x38C
    int procInit; //0x39C (set to 1 once a MdProcTbl proc has started)
    int unk3A0; //0x3A0
    int unk3A4; //0x3A4
    int unk3A8; //0x3A8
    int unk3AC; //0x3AC
    float oscTime[4]; //0x3B0 (MdMathOscillate time)
    float oscT[4]; //0x3C0 (MdMathOscillate output)
    int unk3D0; //0x3D0 (never referenced)
} SYS;

extern SYS *sys;
extern SYS *sysP;
extern SYS sysWork;

void MdMain(void);
void MdInit(void);
void MdPosAdjustMode(void);
void MdClose(void);

void MdObjDebugFontCreate(OMOBJ *obj);
void MdObjDebugFontMain(OMOBJ *obj);
void MdObjPadMain(OMOBJ *obj);
void MdObjCameraCreate(OMOBJ *obj);
void MdObjCameraMain(OMOBJ *obj);
void MdObjLightCreate(OMOBJ *obj);
void MdObjLightMain(OMOBJ *obj);
void MdObjShadowCreate(OMOBJ *obj);
void MdObjShadowMain(OMOBJ *obj);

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

void MdShadowCreate(MDSHADOW_WORK *shadowWork);
void MdShadowUpdate(MDSHADOW_WORK *shadowWork);
void MdShadowDebug(MDSHADOW_WORK *shadowWork);
void MdShadowPrint(MDSHADOW_WORK *shadowWork);

Mtx *MdMathMatrixDir(HuVecF *start, HuVecF *end);
void MdMathMatrixRot(Mtx *matrix, HuVecF *rot);
void MdMathMatrixRotRPY(Mtx *matrix, HuVecF *rot);
void MdMathMtxTrans(Mtx *src, Mtx *dst, HuVecF *trans);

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

void MdObjMessCreate(OMOBJ *obj);
void MdObjMessMain(OMOBJ *obj);

void MdMessCreate(MDMESS_WORK *mess);
void MdMessMain(MDMESS_WORK *mess);
void MdMessKill(MDMESS_WORK *mess);
void MdMessDlgMesSet(MDMESS_WORK *mess, int mode, u32 mesNo);
void MdMessDlgInsertMesReset(MDMESS_WORK *mess);
void MdMessDlgInsertMesAdd(MDMESS_WORK *mess, int mesNo, s16 size);
void MdMessDlgWinCreateInsert(MDMESS_WORK *mess, u32 mesNo);
void MdMessDlgWinKill(MDMESS_WORK *mess);
void MdMessWinCreate(MDMESS_WORK *mess, int winNo, u32 mesNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo);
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
void MdMessWinChoiceNowSet(MDMESS_WORK *mess, int winNo, s16 choice);
s16 MdMessWinStatGet(MDMESS_WORK *mess, int winNo);
void MdMessWinAttrSet(MDMESS_WORK *mess, int winNo, u32 attr);
void MdMessWinAttrReset(MDMESS_WORK *mess, int winNo, u32 attr);
void MdMessWinSprUpdate(MDMESS_WORK *mess);

void MdSpriteCreate(MDSPRITE_WORK *sprite);
void MdSpriteDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF);
HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpritePosGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
HuVec2f *MdSpriteScaleGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
float *MdSpriteAlphaGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);

void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera);
void MdModelAddAmb(MDMODEL_WORK *model, HU3DMODELID mdlId);
void MdModelRemoveAmb(MDMODEL_WORK *model, HU3DMODELID mdlId);
void MdToueiMdlInit(void);

#endif

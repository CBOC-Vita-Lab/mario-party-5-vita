#ifndef _MDOPTIONDLL_H
#define _MDOPTIONDLL_H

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

#define MDMATH_OSC_0 0
#define MDMATH_OSC_90 1
#define MDMATH_OSC_90_REV 2
#define MDMATH_OSC_180 3
#define MDMATH_OSC_360 4
#define MDMATH_OSC_540 5
#define MDMATH_OSC_720 6
#define MDMATH_OSC_COS_180 7
#define MDMATH_OSC_COS_360 8
#define MDMATH_OSC_COS_540 9
#define MDMATH_OSC_COS_720 10

#define MD_LOAD_STATE_NONE 0
#define MD_LOAD_STATE_LOADING 1
#define MD_LOAD_STATE_DONE 2

#define MD_OVLCALL_GOTO 0
#define MD_OVLCALL_CALL 1
#define MD_OVLCALL_RETURN 2

#define MDMESS_WIN_SPEAKER 0
#define MDMESS_WIN_NOSPEAKER 1
#define MDMESS_LIST_END -1

#define MDMATH_CURVE_SAMPLE_MAX 8

#define MDLIGHT_MAX 1
#define MDSHADOW_MAX 1
#define MDPARTICLE_MAX 768

#define MdProcCall(idx, arg) MdProcTbl[idx](arg)
#define MdProcWait(idx, arg) do { \
    while(!MdProcCall(idx, arg)) { \
        HuPrcVSleep(); \
    } \
} while(0)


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
    MDCAMERA_MAIN, //0
    MDCAMERA_GUIDE, //1
    MDCAMERA_MAX //2
};

enum {
    MDCAMERA_FOCUS_TARGET, // 0
    MDCAMERA_FOCUS_POS, //1
    MDCAMERA_FOCUS_MAX //2
};

#define MDMESS_WIN_MAX 18
#define MDMESS_INSERT_MAX 16

enum {
    MDMESS_DLG_NONE, //0
    MDMESS_DLG_START_MES, //1
    MDMESS_DLG_START_CHOICE, //2
    MDMESS_DLG_WAIT_MES, //3
    MDMESS_DLG_WAIT_CHOICE, //4
    MDMESS_DLG_DONE, //5
    MDMESS_DLG_GET_CHOICE, //6
    MDMESS_DLG_KILL //7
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


#define MDOPTION_FLOW_MAX 6
#define MDOPTION_PROC_MAX 5

enum {
    MDOPTION_OBJ_DEBUGFONT, // 0
    MDOPTION_OBJ_PAD, //1
    MDOPTION_OBJ_CAMERA, //2
    MDOPTION_OBJ_LIGHT, //3
    MDOPTION_OBJ_SHADOW, //4
    MDOPTION_OBJ_MESS, //5
    MDOPTION_OBJ_MAX //6
};

#define MDMODEL_MAX 0x85
#define MDMODEL_MOT_MAX 2
#define MDMODEL_AMB_MAX 16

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

typedef struct MdShadow_s {
    int bit; //0x00
    float tpLvl; //0x04
    HuVecF hvr; //0x08
    HuVecF center; //0x14
    HuVecF pos; //0x20
    HuVecF target; //0x2C
    HuVecF cross; //0x38
    HuVecF up; //0x44
    HuVecF dir; //0x50
} MDSHADOW; // size 0x5C

typedef struct MdShadowWork_s {
    BOOL createF; //0x00
    int shadowSel; //0x04
    MDDEBUGFONT_WORK *debugFont; //0x08
    MDSHADOW shadow[MDSHADOW_MAX]; //0x0C
} MDSHADOW_WORK; // size 0x68

#define MDSPR_ANIM_MAX 40
#define MDSPR_MAX 247
#define MDSPR_GRP_MAX 8

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDSPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDSPR_MAX]; //0xA0
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0x28E
    s16 unk29E; //0x29E
    float unk2A0; //0x2A0
} MDSPRITE_WORK; // size 0x2A4

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0x10A
    s16 unk10E; //0x10E
    HuVecF *posP[MDMODEL_MAX]; //0x110
    HuVecF *rotP[MDMODEL_MAX]; //0x324
    HuVecF *scaleP[MDMODEL_MAX]; //0x538
    s32 ambMode[MDMODEL_MAX]; //0x74C
    float ambLvl[MDMODEL_MAX]; //0x960
    float unkB74; //0xB74
    s16 unkB78[MDMODEL_AMB_MAX]; //0xB78
} MDMODEL_WORK; // size 0xB98

typedef struct MdMessWin_s {
    HUWINID winId; //0x00
    float unk4; //0x04
    float unk8; //0x08
    float unkC; //0x0C
} MDMESS_WIN; // size 0x10

typedef struct MdMessEffect_s {
    s32 mode; //0x00
    s32 unk4;
    float unk8; //0x08
    float unkC; //0x0C
    float unk10; //0x10
    float unk14; //0x14
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} MDMESS_EFFECT; // size 0x24

typedef struct MdMessInsert_s {
    s32 num; //0x00
    u32 mes[MDMESS_INSERT_MAX]; //0x04
    s16 no[MDMESS_INSERT_MAX]; //0x44
} MDMESS_INSERT; // size 0x64

typedef struct MdMess_s {
    s32 createF; //0x00
    s32 dlgMode; //0x04
    HUWINID dlgWinId; //0x08
    s16 insertF; //0x0A
    s16 choice; //0x0C
    u32 mesNo; //0x10
    MDMESS_INSERT insert; //0x14
    MDMESS_WIN win[MDMESS_WIN_MAX]; //0x78
    MDMESS_EFFECT effect; //0x198
} MDMESS; // size 0x1BC

typedef struct MdSprInfo_s {
    s16 animNo; //0x00
    s16 pri; //0x02
    HuVec2f pos; //0x04
    HuVec2f scale; //0xC
    float tpLvl; //0x14
    s32 bank; //0x18
} MDSPR_INFO; // size 0x1C

typedef struct MdSprGrpInfo_s {
    s16 start; //0x00
    s16 end; //0x02
    float posX; //0x04
    float posY; //0x08
} MDSPR_GRP_INFO;

typedef struct Sys_s {
    s32 unk0; //0x00
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 optionMode; //0x18
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 flowMode; //0x28
    s8 exitF; //0x2C
    s8 skipWipeF; //0x2D
    s8 unk2E;
    s8 unk2F;
    u8 unk30[0x1C]; //0x30
    s16 loadState; //0x4C
    s16 loadAsyncStat; //0x4E
    unsigned int loadDir; //0x50
    OMOBJMAN *objman; //0x54
    HUPROCESS *mainProc; //0x58
    u8 unk5C[0xC]; //0x5C
    HUPROCESS *unk68; //0x68
    OMOBJ *obj[MDOPTION_OBJ_MAX]; //0x6C
    MDDEBUGFONT_WORK *debugFont; //0x84
    MDPAD_WORK *pad; //0x88
    MDCAMERA_WORK *camera; //0x8C
    MDLIGHT_WORK *light; //0x90
    MDSHADOW_WORK *shadow; //0x94
    MDMESS *mess; //0x98
    MDSPRITE_WORK *sprite; //0x9C
    MDMODEL_WORK *model; //0xA0
    u8 unkA4[0x398-0xA4]; //0xA4
    s32 unk398;
    s32 unk39C;
    u8 unk3A0[0x3A8-0x3A0];
    void *waveTex; //0x3A8
    ANIMDATA *waveAnim[2]; //0x3AC
    float waveScroll; //0x3B4
    float waveSpeed; //0x3B8
    float waveIndMtx[2][3]; //0x3BC
    GXColor waveColor; //0x3D4
    s32 unk3D8; //0x3D8
    s32 unk3DC; //0x3DC
    float unk3E0; //0x3E0
    u8 unk3E4[0x464-0x3E4];
    s32 cursorMode; //0x464
    float cursorT; //0x468
    float cursorOsc; //0x46C
    s32 rankStep; //0x470
    s32 rankTime; //0x474
    s32 starStep; //0x478
    s32 starTime; //0x47C
    s32 trigMode; //0x480
    s32 trigTime; //0x484
    s32 waveMdlNo; //0x488
    s32 waveActiveF; //0x48C
    s32 waveType; //0x490
    s32 waveTime; //0x494
    s32 orbitStep[2]; //0x498
    s32 orbitTime[2]; //0x4A0
    s32 orbitWait[2]; //0x4A8
    s32 orbitOutF; //0x4B0
    s32 orbitOutNo; //0x4B4
    s32 unk4B8; //0x4B8
    s32 rumbleMode; //0x4BC
    float rumbleT[2]; //0x4C0
    float rumbleOsc[2]; //0x4C8
    s32 titleMode; //0x4D0
    float titleT; //0x4D4
    float titleOsc; //0x4D8
    u8 unk4DC[0x510-0x4DC];
} SYS; // size 0x510

extern SYS *sys;
extern SYS *sysP;
extern SYS sysWork;
extern MD_FUNC MdFlowTbl[MDOPTION_FLOW_MAX];
extern MD_PROC MdProcTbl[MDOPTION_PROC_MAX];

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

void MdObjShadowCreate(OMOBJ *obj);
void MdObjShadowMain(OMOBJ *obj);
void MdObjMessCreate(OMOBJ *obj);
void MdObjMessMain(OMOBJ *obj);

void MdShadowCreate(MDSHADOW_WORK *shadowWork);
void MdShadowUpdate(MDSHADOW_WORK *shadowWork);
void MdShadowDebug(MDSHADOW_WORK *shadowWork);
void MdShadowPrint(MDSHADOW_WORK *shadowWork);

void MdMessCreate(MDMESS *mess);
void MdMessUpdate(MDMESS *mess);
void MdMessKill(MDMESS *mess);
void MdMessDlgMesSet(MDMESS *mess, int type, u32 mesNo);
void MdMessDlgInsertMesReset(MDMESS *mess);
void MdMessDlgInsertMesAdd(MDMESS *mess, u32 mesNo, s16 insertNo);
void MdMessDlgWinCreateInsert(MDMESS *mess, u32 mesNo);
void MdMessDlgWinKill(MDMESS *mess);
void MdMessHelpWinCreate(MDMESS *mess, int winNo, u32 mesNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo);
void MdMessWinOpen(MDMESS *mess, int winNo, float posX, float posY, s16 w, s16 h, float bgTPLvl, s16 drawNo);
void MdMessWinClose(MDMESS *mess, int winNo);
void MdMessWinKill(MDMESS *mess, int winNo);
void MdMessWinPosSet(MDMESS *mess, int winNo, float posX, float posY);
void MdMessWinSpeedSet(MDMESS *mess, int winNo, s16 speed);
void MdMessWinScaleSet(MDMESS *mess, int winNo, float scaleX, float scaleY);
void MdMessWinHomeClear(MDMESS *mess, int winNo);
void MdMessWinMesSet(MDMESS *mess, int winNo, u32 mesNo);
void MdMessWinInsertMesSet(MDMESS *mess, int winNo, u32 mesNo, u32 insertMes);
void MdMessWinInsertMultiMesSet(MDMESS *mess, int winNo, u32 mesNo, u32 *insertMes);
BOOL MdMessWinCheck(MDMESS *mess, int winNo);
s16 MdMessWinChoiceGet(MDMESS *mess, int winNo);
s16 MdMessWinChoiceNowGet(MDMESS *mess, int winNo);
void MdMessWinChoiceSet(MDMESS *mess, int winNo, s16 choice);
s16 MdMessWinStatGet(MDMESS *mess, int winNo);
void MdMessWinAttrSet(MDMESS *mess, int winNo, u32 attr);
void MdMessWinPad1Set(MDMESS *mess, int winNo);
void MdMessWinAttrReset(MDMESS *mess, int winNo, u32 attr);

void fn_1_F980(void);
void MdMathPolarCoord(HuVecF *out, HuVecF *center, float a, float b, double c, double d);
void MdMathMtxRotGet(Mtx *matrix, HuVecF *rot);
void MdMathMtxRotCalc(HuVecF *dir, HuVecF *up, Mtx matrix, float roll);
void MdMath3Dto2D(HuVecF *pos, s16 camBit, HuVecF *out);
void ObjSelectUpdate(HuVecF *unused);
void fn_1_A930(s32 arg0);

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
void MdMathCurveSample(float *out, int sampleNum, float *sampleT, float *sample, float *sampleSlope, float t);
void MdMathStdCurveInit(void);

void MdSpriteCreate(MDSPRITE_WORK *sprite);
void MdSpriteFadeDispSet(BOOL dispF);
void MdOptionModeSpriteKill(MDSPRITE_WORK *sprite);
void MdOptionSprGrpCreate(MDSPRITE_WORK *sprite, int grpNo);
void MdOptionSprGrpKill(MDSPRITE_WORK *sprite, int grpNo);
void MdOptionTitlePosSet(MDSPRITE_WORK *sprite, HuVec2f *pos);
void MdOptionBoardRecordUpdate(MDSPRITE_WORK *sprite, int boardNo);
void MdOptionBoardTotalRecordUpdate(MDSPRITE_WORK *sprite);
int MdOptionStoryRankCalc(int charNo);
void MdOptionTextListUpdate(u32 list, u32 mes, u32 value);
HuVec2f *MdSpritePosGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
HuVec2f *MdSpriteScaleGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);
float *MdSpriteAlphaGet(MDSPRITE_WORK *sprite, int grpNo, int memberNo);

void MdSpriteGrpDispSet(MDSPRITE_WORK *sprite, int grpNo, BOOL dispF);
HuVec2f *MdSpriteGrpPosGet(MDSPRITE_WORK *sprite, int grpNo);
HuVec2f *MdSpriteGrpScaleGet(MDSPRITE_WORK *sprite, int grpNo);


void MdModelCreate(MDMODEL_WORK *model, MDCAMERA_WORK *camera);

void MdOptionStoryRecordUpdate(MDSPRITE_WORK *sprite);
void MdOptionStoryTotalRecordUpdate(MDSPRITE_WORK *sprite, int charNo);
int MdOptionDecaGetBestRecord(int no);
void MdOptionDecaRecordUpdate(MDSPRITE_WORK *sprite);
void MdOptionDecaTotalRecordUpdate(MDSPRITE_WORK *sprite, int no);
void MdOptionSdRecordUpdate(MDSPRITE_WORK *sprite);
void MdOptionMgListInit(void);
int MdOptionTextListNameGet(int i, int j, int k);
void MdOptionMgCopyName(u32 mes, u8 *name);
void MdOptionMgListUpdate(MDSPRITE_WORK *sprite);
void MdOptionMgListWinUpdate(MDSPRITE_WORK *sprite, int i, int j, int ofs);
void fn_1_1A7C0(void);
void fn_1_1AD88(void);
void MdOptionListCursorPosSet(int listNo, int pageNo, int cursor);
void MdOptionRecordCursorPosSet(int cursor);
void MdOptionListCursorClamp(int listNo, int pageNo, int *cursor);
void MdOptionRecordCursorClamp(int *cursor);
void MdOptionCursorReset(void);
void MdOptionCursorSet(int *cursor, int dir, int listNo, int pageNo);
void MdOptionCursorUpdate(void);
void MdModelSoundTypeSet(int type);
void MdModelRumbleSet(int mode);
void MdModelRumbleUpdate(void);
void LayerHook(s16 layerNo);
void MdModelAddAmb(MDMODEL_WORK *model, s16 mdlId);
void MdModelRemoveAmb(MDMODEL_WORK *model, s16 mdlId);
void MdModelUpdateAmb(MDMODEL_WORK *model);
void fn_1_17C54(void);
void MdOptionStoryRankUpdate(void);
void MdOptionStoryRankStarUpdate(void);
void MdOptionTrigSprReset(void);
void MdOptionTrigSprSet(int mode);
void MdOptionTrigSprUpdate(void);
void MdOptionWaveEffectSet(int mdlNo, int type);
void MdOptionWaveEffectUpdate(void);
void MdOptionWaveEffectModelCreate(void);
void MdOptionWaveEffectModelKill(void);
void MdOptionCapsuleOrbitUpdate(void);
void MdOptionCapsuleOrbitOutSet(int mdlNo);
void MdOptionCapsuleOrbitHideSet(void);
void MdOptionCapsuleOrbitOutUpdate(void);
void MdOptionSpriteTitleUpdate(void);

#endif
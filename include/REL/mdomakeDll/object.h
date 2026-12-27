#ifndef _MDOMAKEDLL_OBJECT_H
#define _MDOMAKEDLL_OBJECT_H
// Copy of mdminiDll.h for mdomakeDll/object (header owner has include/REL/mdomakeDll.h)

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


#define MD_OVLCALL_GOTO 0
#define MD_OVLCALL_CALL 1
#define MD_OVLCALL_RETURN 2

#define MDMESS_WIN_SPEAKER 0
#define MDMESS_WIN_NOSPEAKER 1
#define MDMESS_WIN_LIST_END -1

#define MDMATH_CURVE_SAMPLE_MAX 8

#define MDMINI_TEXBUF_MIRROR 0
#define MDMINI_TEXBUF_MAX 10

#define MDMINI_TEXBUF_W 64
#define MDMINI_TEXBUF_H 64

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
    MDMINI_OBJ_DEBUGFONT, //0
    MDMINI_OBJ_PAD, //1
    MDMINI_OBJ_CAMERA, //2
    MDMINI_OBJ_LIGHT, //3
    MDMINI_OBJ_MAX //4
};

enum {
    MDMINI_PLAYERSPR_NONE, //0
    MDMINI_PLAYERSPR_GROW_START, //1
    MDMINI_PLAYERSPR_GROW, //2
    MDMINI_PLAYERSPR_GROW_END, //3
    MDMINI_PLAYERSPR_SHRINK_START, //4
    MDMINI_PLAYERSPR_SHRINK, //5
    MDMINI_PLAYERSPR_SHRINK_END //6
};

enum {
    MDMINI_CHR_NONE, //0
    MDMINI_CHR_INIT, //1
    MDMINI_CHR_SELECT, //2
    MDMINI_CHR_SELECT_WAIT, //3
    MDMINI_CHR_SELECT_MOVE, //4
    MDMINI_CHR_SELECT_MOVE_WAIT //5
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

enum {
    MDSPR_ANIM_WIN_FRAME, //0
    MDSPR_ANIM_WIN_BG, //1
    MDSPR_ANIM_CURSOR, //2
    MDSPR_ANIM_CURSOR_GLOW, //3 (unused by the sprite unit)
    MDSPR_ANIM_UNK39, //4
    MDSPR_ANIM_UNK3A, //5
    MDSPR_ANIM_UNK3B, //6
    MDSPR_ANIM_UNK36, //7
    MDSPR_ANIM_UNK3C, //8
    MDSPR_ANIM_UNK37, //9
    MDSPR_ANIM_UNK38, //10
    MDSPR_ANIM_UNK3D, //11
    MDSPR_ANIM_MAX //12
};
#define MDSPR_ANIM_EFFECT_DOT MDSPR_ANIM_UNK37
#define MDSPR_ANIM_EFFECT_GLOW MDSPR_ANIM_UNK38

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
    MDSPR_GRP3_1P, //13
    MDSPR_GRP3_2P, //14
    MDSPR_GRP3_3P, //15
    MDSPR_GRP3_4P, //16
    MDSPR_GRP4_1P, //17
    MDSPR_GRP4_2P, //18
    MDSPR_GRP4_3P, //19
    MDSPR_GRP4_4P, //20
    MDSPR_GRP5_0, //21
    MDSPR_MAX //22
};

enum {
    MDSPR_GRP_WIN, //0
    MDSPR_GRP_CURSOR_LR, //1
    MDSPR_GRP_CURSOR_UDLR, //2
    MDSPR_GRP_3, //3
    MDSPR_GRP_4, //4
    MDSPR_GRP_5, //5
    MDSPR_GRP_MAX //6
};

enum {
    MDSPR_GRP_WIN_START = MDSPR_WIN_FRAME_TOP,
    MDSPR_GRP_WIN_END = MDSPR_WIN_BG,
    MDSPR_GRP_CURSOR_LR_START = MDSPR_CURSOR_LR_R,
    MDSPR_GRP_CURSOR_LR_END = MDSPR_CURSOR_LR_L,
    MDSPR_GRP_CURSOR_UDLR_START = MDSPR_CURSOR_UDLR_R,
    MDSPR_GRP_CURSOR_UDLR_END = MDSPR_CURSOR_GLOW_UDLR_D,
    MDSPR_GRP_3_START = MDSPR_GRP3_1P,
    MDSPR_GRP_3_END = MDSPR_GRP3_4P,
    MDSPR_GRP_4_START = MDSPR_GRP4_1P,
    MDSPR_GRP_4_END = MDSPR_GRP4_4P,
    MDSPR_GRP_5_START = MDSPR_GRP5_0,
    MDSPR_GRP_5_END = MDSPR_GRP5_0,
};

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDSPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDSPR_MAX]; //0x30
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0x5C
} MDSPRITE_WORK;

enum {
    MDMODEL_STAR, //0
    MDMODEL_UNK1F, //1 (file 0x1F, MAIN camera)
    MDMODEL_STAGE, //2
    MDMODEL_CHAR_START, //3
    MDMODEL_CHAR_END = MDMODEL_CHAR_START+10, //13
    MDMODEL_CAP_A_START = MDMODEL_CHAR_END, //13
    MDMODEL_CAP_B_START = MDMODEL_CAP_A_START+4, //17
    MDMODEL_TOUEI_START = MDMODEL_CAP_B_START+4, //21
    MDMODEL_CAPMODE_START = MDMODEL_TOUEI_START+10, //31
    MDMODEL_UNK37 = MDMODEL_CAPMODE_START+6, //37
    MDMODEL_UNK38, //38
    MDMODEL_RINGBASE_START, //39
    MDMODEL_RING_START = MDMODEL_RINGBASE_START+4, //43
    MDMODEL_UNK47 = MDMODEL_RING_START+4, //47
    MDMODEL_FONTBG, //48
    MDMODEL_END
};

typedef struct MdModelDebugInfo_s {
    char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_DEBUG_INFO;

#define MDMODEL_MARIO MDMODEL_CHAR_START
#define MDMODEL_FINGER_1P MDMODEL_RINGBASE_START
#define MDMODEL_CAP_CHR_00 MDMODEL_TOUEI_START
#define MDMODEL_MOT_MARIO_IDLE 3
#define MDMODEL_MOT_MARIO_WIN 4
#define MDMODEL_ANIM_FINGER_1P 0

#define MDSPR_GRP_PLAYERNO MDSPR_GRP_3
#define MDSPR_GRP_COMDIF MDSPR_GRP_4

enum {
    MDMINI_AUD_MUS_START, //0
    MDMINI_AUD_MUS_STOP, //1
    MDMINI_AUD_SE_CMN_MOVE, //2
    MDMINI_AUD_SE_CMN_CONFIRM, //3
    MDMINI_AUD_SE_CMN_CHRSEL, //4
    MDMINI_AUD_SE_CMN_CANCEL, //5
    MDMINI_AUD_SE_MENU_MOVE, //6
    MDMINI_AUD_SE_BOARD_START, //7
    MDMINI_AUD_SE_BOARD_ENTER1, //8
    MDMINI_AUD_UNK9, //9
    MDMINI_AUD_UNK10, //10
    MDMINI_AUD_SE_STAR_ENTER, //11
    MDMINI_AUD_SE_STAR_CONFIRM, //12
    MDMINI_AUD_SE_CHR_MARIO, //13
    MDMINI_AUD_SE_CHR_MINIKOOPA = MDMINI_AUD_SE_CHR_MARIO+9, //22
    MDMINI_AUD_SE_ALL_STOP //23
};

#define MDMODEL_MAX 49
#define MDMODEL_MOT_MAX 23
#define MDMODEL_ANIM_MAX 6

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0x62
    HU3DANIMID animId[MDMODEL_ANIM_MAX]; //0x90
    HuVecF *posP[MDMODEL_MAX]; //0x9C
    HuVecF *rotP[MDMODEL_MAX]; //0x160
    HuVecF *scaleP[MDMODEL_MAX]; //0x224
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
    MDTEXBUF_UNIT unit[MDMINI_TEXBUF_MAX]; //0x00
    int unk1E0;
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
    MDRING ring[4]; //0x00
    float scale; //0x110
} MDRING_WORK;



typedef struct MdMiniPlayerSpr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
} MDMINI_PLAYERSPR;

typedef struct MdMiniChr_s {
    int mode; //0x00
    float time; //0x04
    float ofsTime; //0x08
    float t; //0x0C
    float ofsT; //0x10
    HuVecF pos; //0x14
    HuVecF dstPos; //0x20
    HuVecF rot; //0x2C
    HuVecF dstRot; //0x38
} MDMINI_CHR;

typedef struct MdMiniStar_s {
    s16 unk0;
    s16 mode; //0x02
    s16 motNext; //0x04
} MDMINI_STAR;

typedef struct Sys_s {
    int subMode; //0x00
    int unk4;
    int flowTime; //0x08
    int flowMode; //0x0C
    int ovlCallMode; //0x10
    OMOVL nextDll; //0x14
    s8 exitF; //0x18
    s8 skipWipeF; //0x19
    s8 playerNum; //0x1A
    s8 prevPlayerNum; //0x1B
    s8 maxPlayerNum; //0x1C
    s8 padConnect[4]; //0x1D
    s8 padEnable[4]; //0x21
    s8 padNoConnect[4]; //0x25
    s8 padNoEnable[4]; //0x29
    s8 chrSel[4]; //0x2D
    s8 chrSelEnd[4]; //0x31
    s8 comDif[4]; //0x35
    s8 comPlayerNo[3]; //0x39
    s8 selComNo; //0x3C
    s8 selGenre; //0x3D
    s8 prevSelGenre; //0x3E
    s8 genreEnable[6]; //0x3F
    s8 selMatchMode; //0x45
    s8 selTourMode; //0x46
    s8 teamOrderNo; //0x47
    s8 teamPlayer[2][2]; //0x48
    s8 teamOrder[4]; //0x4C
    s8 teamOrderBackup[4]; //0x50
    s8 teamNo[2]; //0x54
    s8 teamComPlayerNo[3]; //0x56
    s8 tourOrderNo; //0x59
    s8 tourOrder[4]; //0x5A
    s8 tourOrderBackup[4]; //0x5E
    s8 tourComPlayerNo[3]; //0x62
    s8 pad65[3]; //0x65
    OMOBJMAN *objman; //0x68
    HUPROCESS *mainProc; //0x6C
    HUPROCESS *loadProc; //0x70
    HUPROCESS *starProc; //0x74
    HUPROCESS *playerSprProc; //0x78
    HUPROCESS *chrProc; //0x7C
    HUPROCESS *ringProc; //0x80
    HUPROCESS *mainWinProc; //0x84
    HUPROCESS *helpWinProc; //0x88
    OMOBJ *obj[MDMINI_OBJ_MAX]; //0x8C
    OMOVLHIS *ovlHis; //0x9C
    s32 evtNo; //0xA0
    s16 loadState; //0xA4
    s16 loadAsyncStat; //0xA6
    unsigned int loadDir; //0xA8
    MDDEBUGFONT_WORK *debugFont; //0xAC
    MDPAD_WORK *pad; //0xB0
    MDCAMERA_WORK *camera; //0xB4
    MDLIGHT_WORK *light; //0xB8
    MDSPRITE_WORK *sprite; //0xBC
    MDMODEL_WORK *model; //0xC0
    MDTEXBUF_WORK *texbuf; //0xC4
    MDMINI_STAR *star; //0xC8
    MDMINI_PLAYERSPR playerSpr[4]; //0xCC
    MDMINI_CHR chr[10]; //0x11C
    MDMESS_WORK *mess; //0x3C4
    MDRING_WORK *ring; //0x3C8
    int unk3CC;
    int unk3D0;
    int unk3D4;
    int unk3D8;
    int unk3DC;
    int unk3E0;
    int cursorDir; //0x3E4
    int unk3E8;
    float procTime; //0x3EC
    float procOfsTime; //0x3F0
    float cameraTime; //0x3F4
    float cameraTotalTime; //0x3F8
    float time3FC;
    float time400;
    float time404;
    float procT; //0x408
    float procOfsT; //0x40C
    float cameraT; //0x410
    float cameraTotalT; //0x414
    float t418;
    float t41C;
    float t420;
    float curveTime[8]; //0x424
    float curveSlope[24]; //0x444 (sysWork is 0x4A4 bytes)
} SYS;

extern SYS *sys;
extern SYS *sysP;
extern SYS sysWork;

void MdMain(void);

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

void MdToueiLayerHook(s16 layerNo);
void MdToueiMdlInit(void);
void MdToueiTexBufInit(void);
void MdTexBufObjPosSet(MDTEXBUF_UNIT *unit, HU3DMODELID modelId, char *objName, u16 cameraBit, HuVecF *ofsP);
void MdTexBufPosSet(MDTEXBUF_UNIT *unit, HuVecF *posP, u16 cameraBit);

void MdRingCreate(void);
void MdRingMain(void);
void MdRingModeSet(int no, int mode);
void MdRingDispSet(int no, BOOL dispF);
void MdRingMdlSet(int no, int mdlNo);
void MdRingOfsSet(int no, float x, float y, float z);
void MdRingColorReset(int no);

#endif

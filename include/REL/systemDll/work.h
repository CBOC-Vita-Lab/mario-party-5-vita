#ifndef _SYSTEMDLL_WORK_H
#define _SYSTEMDLL_WORK_H

// Shared work structs for the systemDll units object/camera/math/window/stage.
// TODO(shared header): if include/REL/systemDll.h defines the same types, merge them.

// math.h's inline sqrtf would add weak rodata the originals do not have: declare what is needed by hand.
#ifndef _MATH_H
#define _MATH_H
#endif
#ifndef M_PI
#define M_PI 3.141592653589793
#endif
double sin(double x);
double cos(double x);
double tan(double x);
double atan2(double y, double x);
double sqrt(double x);
float sqrtf(float x);

#include "game/object.h"
#include "game/printfunc.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/pad.h"
#include "game/disp.h"

typedef struct MdDebugFontWork_s {
    BOOL createF; //0x00
    BOOL printF; //0x04
    int color; //0x08
    s16 posX; //0x0C
    s16 posY; //0x0E
    s16 ofsY; //0x10
    s16 rowOfsY; //0x12
    s16 rowH; //0x14
    s16 maxLen; //0x16
    float size; //0x18
} MDDEBUGFONT_WORK;

typedef struct MdPadWork_s {
    u16 DStkDown[4];
    u16 DStk[4];
} MDPAD_WORK;

#define MDCAMERA_MAX 3

typedef struct MdCamera_s {
    u16 bit; //0x00
    HuVecF pos; //0x04
    HuVecF target; //0x10
    HuVecF cross; //0x1C
    HuVecF up; //0x28
    HuVecF dir; //0x34
    HuVecF hvr; //0x40
    float unk4C; //0x4C
    HuVecF center; //0x50
    u8 pad5C[0x24]; //0x5C
    float fovy; //0x80
} MDCAMERA;

typedef struct MdCameraWork_s {
    BOOL createF; //0x00
    MDCAMERA camera[MDCAMERA_MAX]; //0x04
    int selCamera; //0x190
} MDCAMERA_WORK;

typedef struct MdLight_s {
    BOOL createF; //0x00
    HU3DLIGHTID gLightId; //0x04
    HuVecF hvr; //0x08
    HuVecF center; //0x14
    HuVecF pos; //0x20
    HuVecF target; //0x2C
    HuVecF lightPos; //0x38
    HuVecF lightDir; //0x44
    GXColor rgb; //0x50
} MDLIGHT;

#define MDTEXBUF_TOUEI_MAX 10
#define MDTEXBUF_WARPFILTER 10
#define MDTEXBUF_MAX 11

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
    MDTEXBUF_UNIT unit[MDTEXBUF_MAX]; //0x00
    s16 unk210; //0x210
} MDTEXBUF_WORK;

#define MDPARTICLE_MAX 768

typedef struct MdParticleBuffer_s MDPARTICLE_BUFFER;
typedef void (*MDPARTICLE_UPDATE_HOOK)(MDPARTICLE_BUFFER *buffer);

typedef struct MdParticle_s {
    int mode; //0x00
    int delay; //0x04
    float angle; //0x08
    float radius; //0x0C
    float tpLvl; //0x10
    float radiusSpeed; //0x14
    float angleSpeed; //0x18
    float velY; //0x1C
    float scale; //0x20
    float zRot; //0x24
    HuVecF pos; //0x28
    GXColor color; //0x34
} MDPARTICLE;

typedef struct MdParticleParam_s {
    float baseAlpha; //0x00
    float fadeInSpeed2; //0x04
    float fadeOutSpeed1; //0x08
    float fadeInSpeed1; //0x0C
    float fadeOutSpeed2; //0x10
    float unk14;
    float scaleSpeed1; //0x18
    float scaleSpeed2; //0x1C
    float unk20;
    GXColor color; //0x24
} MDPARTICLE_PARAM;

struct MdParticleBuffer_s {
    BOOL pauseF; //0x00
    ANIMDATA *animP; //0x04
    HU3DMODELID mdlId; //0x08
    s16 num; //0x0A
    MDPARTICLE *particle; //0x0C
    MDPARTICLE_PARAM *param; //0x10
    HU3DPARTICLE *hookWork; //0x14
    HU3DPARTICLEDATA *dataBuf; //0x18
    HU3DPARTICLEHOOK hook; //0x1C
    MDPARTICLE_UPDATE_HOOK updateHook; //0x20
};

typedef struct MdParticleWork_s {
    MDPARTICLE data[MDPARTICLE_MAX]; //0x0
    MDPARTICLE_BUFFER buffer[2]; //0xA800
    MDPARTICLE_PARAM param; //0xA848
} MDPARTICLE_WORK;

#define MDRING_MAX 11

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
    MDRING ring[MDRING_MAX]; //0x00
    float scale; //0x2EC
} MDRING_WORK;
#define MDFUKI_MAX 4

typedef struct MdFuki_s {
    int mode; //0x00
    int grpNo; //0x04
    int memberNo; //0x08
    float time; //0x0C
    float ofsTime; //0x10
    float t; //0x14
    float ofsT; //0x18
    void (*hook)(struct SysWork_s *sys, int no); //0x1C
} MDFUKI;

typedef struct MdFukiWork_s {
    MDFUKI fuki[MDFUKI_MAX]; //0x00
} MDFUKI_WORK;

#define MDMATH_OSC_0 0
#define MDMATH_OSC_90 1
#define MDMATH_OSC_90_REV 2
#define MDMATH_OSC_180 3
#define MDMATH_OSC_360 4
#define MDMATH_OSC_540 5
#define MDMATH_OSC_720 6

void MdMathOscillate(int type, float *in, float *out, float t);
void MdMathLerp(float *out, float a, float b, float t);
void MdMathLerpScale(HuVecF *out, float a, float b, float t);
void MathLerpColor(u8 *out, float a, float b, float t);
void MdMathLerpOfs(float *out, float a, float b, float t, float ofs);

#define MDMESS_WIN_MAX 3
#define MDMESS_INSERT_MAX 16

typedef struct MdMessWin_s {
    HUWINID winId; //0x00
    float unk4; //0x04
    float unk8; //0x08
    float unkC; //0x0C
} MDMESS_WIN;

typedef struct MdMessSpr_s {
    int mode; //0x00
    int step; //0x04
    float time; //0x08
    float ofsTime; //0x0C
    float t; //0x10
    float ofsT; //0x14
    float posY1; //0x18
    float posY2; //0x1C
    float scaleY0; //0x20
} MDMESS_SPR;

typedef struct MdMessInsert_s {
    int num; //0x00
    u32 mes[MDMESS_INSERT_MAX]; //0x04
    s16 no[MDMESS_INSERT_MAX]; //0x44
} MDMESS_INSERT;

typedef struct MdMessWork_s {
    BOOL createF; //0x00
    u32 mode; //0x04
    HUWINID winId; //0x08
    HUWINID exWinId; //0x0A
    s16 insertF; //0x0C
    s16 choice; //0x0E
    u32 mesId; //0x10
    MDMESS_INSERT insert; //0x14
    MDMESS_WIN win[MDMESS_WIN_MAX]; //0x78
    MDMESS_SPR spr; //0xA8
    s16 debugSel; //0xCC
    u8 debugCol; //0xCE
} MDMESS_WORK;

#define MDSPR_ANIM_MAX 31
#define MDSPR_MAX 48
#define MDSPR_GRP_MAX 10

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

typedef struct MdSpriteWork_s {
    ANIMDATA *animP[MDSPR_ANIM_MAX]; //0x00
    HUSPRID sprId[MDSPR_MAX]; //0x7C
    HUSPRGRPID grpId[MDSPR_GRP_MAX]; //0xDC
    float tpLvl; //0xF0
} MDSPRITE_WORK;

#define MDMODEL_MAX 77
#define MDMODEL_MOT_MAX 22
#define MDMODEL_ANIM_MAX 7

// slot numbers in MDMODEL_WORK.mdlId (and posP/rotP/scaleP)
enum {
    MDMDL_BG = 0,
    MDMDL_1 = 1,
    MDMDL_CHAR = 2, //10 slots
    MDMDL_12 = 12,
    MDMDL_PARTICLE = 13, //2 slots
    MDMDL_MIRROR = 15,
    MDMDL_TOUEI = 16, //10 slots
    MDMDL_STAR = 26, //6 slots
    MDMDL_MAP = 32, //7 slots
    MDMDL_RING = 39, //11 slots
    MDMDL_50 = 50,
    MDMDL_51 = 51,
    MDMDL_52 = 52, //4 slots
    MDMDL_56 = 56, //3 slots
    MDMDL_59 = 59,
    MDMDL_PACK = 60, //5 slots
    MDMDL_65 = 65,
    MDMDL_66 = 66, //4 slots
    MDMDL_70 = 70,
    MDMDL_71 = 71,
    MDMDL_72 = 72,
    MDMDL_73 = 73,
    MDMDL_74 = 74,
    MDMDL_TONEDOWN = 75,
    MDMDL_FONTBG = 76
};

typedef struct MdModelWork_s {
    HU3DMODELID mdlId[MDMODEL_MAX]; //0x00
    HU3DMOTID motId[MDMODEL_MOT_MAX]; //0x9A (char motions at 0x9A+4*n, star motions at 0xC2/0xC4)
    HU3DANIMID animId[MDMODEL_ANIM_MAX]; //0xC6
    HuVecF *posP[MDMODEL_MAX]; //0xD4
    HuVecF *rotP[MDMODEL_MAX]; //0x208
    HuVecF *scaleP[MDMODEL_MAX]; //0x33C
} MDMODEL_WORK;

// Layout of sysWork (bss 0xF0, size 0x290). Only the fields the object/camera/math/window/stage units use are named.
typedef struct MdCtrl_s {
    int sel; //0x00
    BOOL filterF; //0x04
    GXColor color; //0x08
    GXBlendMode blendType; //0x0C
    GXBlendFactor blendSrc; //0x10
    GXBlendFactor blendDst; //0x14
    GXLogicOp blendOp; //0x18
} MDCTRL;

typedef struct SysWork_s {
    int subMode; //0x00
    int unk4; //0x04
    int flowTime; //0x08
    float unkC; //0x0C
    int unk10; //0x10
    int unk14; //0x14
    int unk18; //0x18
    int unk1C; //0x1C
    int unk20; //0x20
    int unk24; //0x24
    float unk28; //0x28 oscillate time
    float unk2C[5]; //0x2C oscillate in (MdMathOscillate)
    float unk40[5]; //0x40 oscillate out
    float unk54[5]; //0x54
    u8 pad68[4]; //0x68
    float unk6C; //0x6C
    float unk70; //0x70
    float unk74; //0x74
    float unk78; //0x78
    float unk7C; //0x7C
    u8 pad80[4]; //0x80
    float unk84; //0x84
    float unk88; //0x88
    float unk8C; //0x8C
    u8 pad90[0xB4 - 0x90]; //0x90
    float unkB4[8]; //0xB4 curve sample times
    float unkD4[8]; //0xD4 curve slopes
    u8 padF4[0x134 - 0xF4]; //0xF4
    float unk134; //0x134
    float unk138; //0x138
    float unk13C; //0x13C
    MDPAD_WORK pad; //0x140
    OMOBJMAN *objman; //0x150
    HUPROCESS *mainProc; //0x154
    HUPROCESS *unk158; //0x158
    HUPROCESS *messProc; //0x15C
    HUPROCESS *unk160; //0x160
    OMOBJ *obj[4]; //0x164
    OMOVLHIS *ovlHis; //0x174
    s32 evtNo; //0x178
    MDDEBUGFONT_WORK *debugFont; //0x17C
    MDCAMERA_WORK *camera; //0x180
    MDLIGHT *light; //0x184
    MDSPRITE_WORK *sprite; //0x188
    MDMODEL_WORK *model; //0x18C
    MDTEXBUF_WORK *texbuf; //0x190
    MDMESS_WORK *mess; //0x194
    MDPARTICLE_WORK *particle; //0x198
    MDRING_WORK *ring; //0x19C
    MDFUKI_WORK *fuki; //0x1A0
    MDCTRL ctrl; //0x1A4
    u8 pad1C0[0x30]; //0x1C0
    float unk1F0; //0x1F0
    float unk1F4; //0x1F4
    float unk1F8; //0x1F8
    float unk1FC; //0x1FC
    u8 pad200[0x24]; //0x200
    int unk224; //0x224
    int unk228; //0x228
    s16 loadState; //0x22C
    s16 loadAsyncStat; //0x22E
    unsigned int loadDir; //0x230
    int mode; //0x234
    int flowMode; //0x238
    s8 exitF; //0x23C
    s8 unk23D; //0x23D
    s8 unk23E; //0x23E
    s8 unk23F; //0x23F
    s8 unk240; //0x240
    s8 unk241; //0x241
    s8 unk242; //0x242
    s8 unk243[4]; //0x243
    s8 unk247[4]; //0x247
    s8 unk24B[4]; //0x24B per-player model/motion index
    s8 unk24F[4]; //0x24F per-player state
    s8 unk253[4]; //0x253
    s8 unk257[4]; //0x257
    s8 unk25B[3]; //0x25B player order
    s8 unk25E; //0x25E current order index
    s8 unk25F; //0x25F
    s8 unk260[2][2]; //0x260
    s8 unk264[4]; //0x264
    s8 unk268[4]; //0x268
    s8 unk26C[2]; //0x26C
    s8 unk26E[3]; //0x26E
    s8 unk271; //0x271
    s8 unk272; //0x272
    u8 pad273; //0x273
    float unk274; //0x274
    u8 pad278[4]; //0x278
    float unk27C; //0x27C
    s8 unk280; //0x280
    s8 unk281; //0x281
    s8 unk282; //0x282
    s8 unk283[4]; //0x283
    s8 unk287; //0x287
    s8 unk288; //0x288
    u8 unk289[7]; //0x289
} SYS;

extern SYS sysWork;

#endif

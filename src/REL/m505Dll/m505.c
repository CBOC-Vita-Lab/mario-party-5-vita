#include <math.h>
#ifdef TARGET_PC
/* PORT (readback1): the photo buffers (EFB copies, RGB5A3) are post-processed by the CPU (fn_1_4FB4).
 * M505_GPUKEY=0 (DEFAULT, readback2): the copies the CPU reads are marked (port_gx_cpu_copy before GXCopyTex) and read back into guest memory; port_gx_cpu_sync before the
 * CPU pass runs the picture's commands up to the copy and reads it back (see port/reports/readback2.md). The original CPU keying then works unchanged.
 * M505_GPUKEY=1 (the m505fx2 workaround): RGBA6 EFB + alpha-0 camera-1 fill key the photo on the GPU; the dust puffs are missing. */
#ifndef M505_GPUKEY
#define M505_GPUKEY 0
#endif
// texel of a GX texture image in memory: big-endian halfword (the port's texture upload reads GX byte order)
#define M505_TEXEL_RD(p) ((u16)((((const u8 *)(p))[0] << 8) | ((const u8 *)(p))[1]))
#define M505_TEXEL_WR(p, v) (((u8 *)(p))[0] = (u8)((v) >> 8), ((u8 *)(p))[1] = (u8)(v))
#endif
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/skip_draw.h"
#include "port/game_main.h"
#endif
#include "game/printfunc.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"
#include "game/charman.h"
#include "game/init.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/armem.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/object.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/wipe.h"
#include "game/hsfex.h"
#include "string.h"
#include "humath.h"
#include "REL/m505Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

typedef struct M505Esprite_s {
    s16 memberNo;
    s16 animNo;
} M505ESPRITE;
typedef struct M505Espanim_s {
    u32 dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M505ESPANIM;
extern M505ESPRITE esprite[];
extern M505ESPANIM espanim[];
// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
extern int rand8(void);
// TODO(shared header): include/stdlib.h (abs is a macro there; the original calls the function)
int abs(int x);

// bss (see asm for order)
float lbl_1_bss_1150;
float lbl_1_bss_1154;
M505Effect lbl_1_bss_1F7C[0x280];
float lbl_1_bss_0;
s32 lbl_1_bss_4;
float lbl_1_bss_10;
s32 lbl_1_bss_14;
float lbl_1_bss_1120[12];
s32 lbl_1_bss_2ED20;
s16 lbl_1_bss_2ED24;
M505Snd lbl_1_bss_2ED50[11];
#ifdef TARGET_PC
GXTexObj lbl_1_bss_18[0x60]; /* 0x60 pieces ask for one */
#else
GXTexObj lbl_1_bss_18[0x48];
#endif
GXTexObj lbl_1_bss_918[0x40];
M505Splash lbl_1_bss_11FC[0x60];
M505Dust lbl_1_bss_977C[0x48];
M505Obj lbl_1_bss_9D1C[0x40];
GXColor lbl_1_bss_1118;
GXColor lbl_1_bss_111C;
void *lbl_1_bss_1158[4][4];
u32 lbl_1_bss_1198;
void *lbl_1_bss_119C[4];
void *lbl_1_bss_11AC[4][4];
u32 lbl_1_bss_11EC[4];
OMOBJ *lbl_1_bss_2ED34;
OMOBJMAN *lbl_1_bss_2ED28;
s32 lbl_1_bss_2ED1C;
s16 lbl_1_bss_2ED26;
OMOBJ *lbl_1_bss_2ED38[4];
OMOBJ *lbl_1_bss_2ED48;
OMOBJ *lbl_1_bss_2ED4C;
OMOBJ *lbl_1_bss_2ED30;
s32 lbl_1_bss_2ED2C;
s32 lbl_1_bss_8;

// data

// data
s32 lbl_1_data_0[15] = { 0, 0, 0x890000, 0x300000, 0xB40000, 0xEA0000, 0xE30000, 0x140000, 0xDD0000, 0x2A0000, 0xC60000, 0xAD0000, 0, 0, 0 };
s32 lbl_1_data_3C[12] = { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0003, 0x8C001D, 0x8C0006, 0, 0, 0, 0, 0, 0 };
u8 lbl_1_data_6C[6] = { 0, 0, 0, 1, 0, 1 };
u8 lbl_1_data_72[6] = { 8, 8, 8, 0x10, 6, 8 };
s32 lbl_1_data_78 = -1;
s32 lbl_1_data_7C = 0x708;
s32 lbl_1_data_80 = -1;
s32 lbl_1_data_84 = -1;
s32 lbl_1_data_88 = -1;
s32 lbl_1_data_8C = 1;
float lbl_1_data_90[4][4] = {
    { -240.0f, 0.0f, -250.0f, 0.0f },
    { -80.0f, 0.0f, -250.0f, 0.0f },
    { 80.0f, 0.0f, -250.0f, 0.0f },
    { 240.0f, 0.0f, -250.0f, 0.0f },
};
s32 lbl_1_data_D0[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
u8 lbl_1_data_F0[6][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0x60 }, { 0x3F, 0x80, 0, 0 } };
#ifdef TARGET_PC /* six rows, asked for more: the original read the variables behind them */
#define M505_F0(i) (((i) < 6) ? lbl_1_data_F0[i][0] : 0)
#else
#define M505_F0(i) lbl_1_data_F0[i][0]
#endif

void fn_1_0(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_A90(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_1284(void);
void fn_1_1828(OMOBJ *obj);
void fn_1_4FB4(OMOBJ *obj);
void fn_1_B694(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_BD58(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_C0BC(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_D9E0(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_EF6C(OMOBJ *obj);
void fn_1_FADC(OMOBJ *obj);
void fn_1_11650(OMOBJ *obj);
void fn_1_119A0(OMOBJ *obj);
void fn_1_12078(OMOBJ *obj);
void fn_1_120D0(OMOBJ *obj);

void fn_1_0(HU3DMODEL *modelP, Mtx *mtx)
{
    void *(*colorP)[4] = lbl_1_bss_11AC;
    GXColor colorBlack = { 0, 0, 0, 0xFF };
    GXColor colorWhite = { 0xFF, 0xFF, 0xFF, 0xFF };
    float z;
    Mtx posMtx;
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXOrtho writes 4x4 (the decomp's Mtx overflows the stack frame on the host: stack smashing) */
#else
    Mtx proj; // ORIGINAL BUG: only a 3x4 buffer, C_MTXOrtho writes 4x4
#endif
    float v1, v0, v3, v2, v5, v4;

    z = 0.0f;
    if (modelP->rot.x > 255.0f) {
        v1 = 255.0f;
    } else {
        if (modelP->rot.x < 0.0f) {
            v0 = 0.0f;
        } else {
            v0 = modelP->rot.x;
        }
        v1 = v0;
    }
    lbl_1_bss_111C.r = v1;
    if (modelP->rot.y > 255.0f) {
        v3 = 255.0f;
    } else {
        if (modelP->rot.y < 0.0f) {
            v2 = 0.0f;
        } else {
            v2 = modelP->rot.y;
        }
        v3 = v2;
    }
    lbl_1_bss_111C.g = v3;
    if (modelP->rot.z > 255.0f) {
        v5 = 255.0f;
    } else {
        if (modelP->rot.z < 0.0f) {
            v4 = 0.0f;
        } else {
            v4 = modelP->rot.z;
        }
        v5 = v4;
    }
    lbl_1_bss_111C.b = v5;
    lbl_1_bss_111C.a = 0xFF;
#if defined(TARGET_PC) && M505_GPUKEY
    /* PORT (m505fx2): the penguin photos (fn_1_B694 copies, RGB5A3) are keyed by a CPU pass over the copied texels (fn_1_4FB4:
     * opaque black 0x8000 -> 0x0002 = transparent; the dust photos get a white/black matte the same way). The port's EFB copies stay
     * on the GPU and never reach guest memory, so that pass sees stale heap bytes and every photo showed as an opaque box. Key the
     * photo on the GPU instead: the camera-1 fill writes alpha 0 (the models write 0xFF) into an RGBA6 EFB (see ObjectSetup), so the
     * copy's RGB5A3 alpha is 0 outside the penguin and the draws' alpha compare drops the box. */
    if (modelP->pos.z == 0.0f) {
        lbl_1_bss_111C.a = 0;
    }
#endif
    C_MTXOrtho((void *)proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection((void *)proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(posMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetTevColor(GX_TEVREG0, lbl_1_bss_111C);
    if (modelP->pos.z == 0.0f) {
        GXSetColorUpdate(GX_TRUE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    } else if (modelP->pos.z == -1.0f) {
        GXSetColorUpdate(GX_TRUE);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetTevColor(GX_TEVREG0, colorBlack);
        z = 0.999969f;
    } else {
        GXSetColorUpdate(GX_FALSE);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord2f32(0.0f, 1.0f);
    if (modelP->pos.z == -1.0f) {
        GXSetZMode(GX_TRUE, GX_GREATER, GX_TRUE);
        GXSetTevColor(GX_TEVREG0, colorWhite);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(1.0f, 0.0f, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(1.0f, 1.0f, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.0f, 1.0f, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 1.0f);
    }
    GXSetColorUpdate(GX_TRUE);
}

void fn_1_A90(HU3DMODEL *modelP, Mtx *mtx)
{
    void *(*colorP)[4] = lbl_1_bss_11AC;
    Mtx posMtx;
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXOrtho writes 4x4 (the decomp's Mtx overflows the stack frame on the host: stack smashing) */
#else
    Mtx proj; // ORIGINAL BUG: only a 3x4 buffer, C_MTXOrtho writes 4x4
#endif
    float v1, v0, v3, v2, v5, v4;
    s32 i;

    if (modelP->rot.x > 255.0f) {
        v1 = 255.0f;
    } else {
        if (modelP->rot.x < 0.0f) {
            v0 = 0.0f;
        } else {
            v0 = modelP->rot.x;
        }
        v1 = v0;
    }
    lbl_1_bss_1118.r = v1;
    if (modelP->rot.y > 255.0f) {
        v3 = 255.0f;
    } else {
        if (modelP->rot.y < 0.0f) {
            v2 = 0.0f;
        } else {
            v2 = modelP->rot.y;
        }
        v3 = v2;
    }
    lbl_1_bss_1118.g = v3;
    if (modelP->rot.z > 255.0f) {
        v5 = 255.0f;
    } else {
        if (modelP->rot.z < 0.0f) {
            v4 = 0.0f;
        } else {
            v4 = modelP->rot.z;
        }
        v5 = v4;
    }
    lbl_1_bss_1118.b = v5;
    lbl_1_bss_1118.a = 0xFF;
    C_MTXOrtho((void *)proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection((void *)proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(posMtx);
    GXLoadPosMtxImm(posMtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ONE, GX_LO_NOOP);
    GXSetTevColor(GX_TEVREG0, lbl_1_bss_1118);
    GXSetColorUpdate(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    for (i = 0; i < modelP->rot.x; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(1.0f, 0.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(1.0f, 1.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.0f, 1.0f, 0.0f);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_1284(void)
{
    float rotZ;
    Vec eye;
    Vec target;
    Vec up;
    float rotY;
    float rotX;
    s32 i = 1;

    CenterM[i].x += 5.0 * (((HuPadBtn[0] & 2) != 0) - ((HuPadBtn[0] & 1) != 0));
    CenterM[i].y += 20.0 * ((HuPadTrigL[0] - HuPadTrigR[0]) / 128.0);
    CZoomM[i] += 25.0 * (((HuPadBtn[0] & 0x400) != 0) - ((HuPadBtn[0] & 0x800) != 0));
    CRotM[i].y += HuPadSubStkX[0] / 32.0;
    CRotM[i].x += HuPadSubStkY[0] / -32.0;
    fontcolor = 0;
    rotX = CRotM[i].x;
    rotY = CRotM[i].y;
    rotZ = CRotM[i].z;
    eye.x = CenterM[i].x + (CZoomM[i] * (HuSin(rotY) * HuCos(rotX)));
    eye.y = CenterM[i].y + (CZoomM[i] * -HuSin(rotX));
    eye.z = CenterM[i].z + (CZoomM[i] * (HuCos(rotY) * HuCos(rotX)));
    target.x = CenterM[i].x;
    target.y = CenterM[i].y;
    target.z = CenterM[i].z;
    up.x = HuSin(rotY) * HuSin(rotX);
    up.y = HuCos(rotX);
    up.z = HuCos(rotY) * HuSin(rotX);
}

// NONMATCHING: logic complete; stack frame is 0x20 smaller than the original and several float locals are spilled differently (declaration order / extra temporaries not recovered)
// VERIFIED 19 Dec: structdiff BRANCH TARGET reports are false positives caused by the original spilling bool/counter
// temps to the stack (stw/lwz) where this version keeps them in registers; control flow is identical.
void fn_1_1828(OMOBJ *obj)
{
    M505Player *player = obj->data;
    float speed = 0.0f;
    float stkX = 0.0f;
    float stkY = 0.0f;
    float prevX = obj->trans.x;
    float prevZ = obj->trans.z;
    float prevRotY = obj->rot.y;
    s16 motReq = -1;
    float groundOfs[10] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float tgtX;
    float tgtY;
    Mtx rotMtx;
    s32 i;
    s32 j;
    s32 k;

    player->prevX = prevX;
    player->velX = player->velZ = 0.0f;
    if (player->state == 1) {
        if (lbl_1_bss_2ED2C == 0x3EB) {
            if (player->padNo != -1) {
                stkX = HuPadStkX[player->padNo];
                stkY = HuPadStkY[player->padNo];
            } else {
                if (lbl_1_data_7C <= (0x6CC - player->aiTime)) {
                    s32 hit = 0;
                    s32 aiParam[12] = { 0x28, 0x1E, 0xC, 6, 6, 6, 5, 3, 0x78, 0x46, 0x14, 5 };
                    float laneDist[12];
                    s32 lane;
                    s32 half;
                    s32 reach;
                    s32 reachMax;

                    for (j = 0; j < 12; j++) {
                        laneDist[j] = 2000.0f;
                    }
                    for (i = 0; i < 0x40; i++) {
                        if (lbl_1_bss_9D1C[i].no >= 0) {
                            lane = (s32)((600.0f + lbl_1_bss_9D1C[i].z) / 100.0f);
                            for (k = lane + ((lbl_1_bss_9D1C[i].kind == 0) ? 0 : -1); k <= lane + ((lbl_1_bss_9D1C[i].kind == 0) ? 0 : 1); k++) {
                                half = (lbl_1_bss_9D1C[i].kind == 0) ? 0x32 : ((k == lane) ? 0x96 : 0x32);
                                {
                                s32 range[4] = { 0x64, 0x12C, 0x320, 0x7D0 };

                                reach = (s32)(obj->trans.x + (float)range[player->dif]);
                                reachMax = (reach > 0x2BC) ? 0x2BC : reach;
                                if (k >= 0 && k < 0xC) {
                                    if (lbl_1_bss_9D1C[i].x < (float)(reachMax + ((lbl_1_bss_9D1C[i].kind == 0) ? 0x32 : 0x96))) {
                                        if (lbl_1_bss_9D1C[i].x >= 20.0f + (obj->trans.x - (float)half) && (lbl_1_bss_9D1C[i].x - (float)half) < laneDist[k]) {
                                            laneDist[k] = lbl_1_bss_9D1C[i].x - (float)half;
                                            hit = 1;
                                        }
                                    }
                                }
                            }
                                }
                        }
                    }
                    for (i = 0; i < 4; i++) {
                        lane = (s32)((600.0f + lbl_1_bss_2ED38[i]->trans.z) / 100.0f);
#ifdef TARGET_PC /* beyond the 12 lanes: that compared and wrote beside the array */
                        if (lane < 0 || lane >= 12) {
                            continue;
                        }
#endif
                        if (i != player->no && lbl_1_bss_2ED38[i]->trans.x < 700.0f) {
                            if (lbl_1_bss_2ED38[i]->trans.x >= obj->trans.x && lbl_1_bss_2ED38[i]->trans.x < laneDist[lane]) {
                                laneDist[lane] = lbl_1_bss_2ED38[i]->trans.x;
                            }
                        }
                    }
                    lane = (s32)((600.0f + obj->trans.z) / 100.0f);
                    if (player->moveTime > 0) {
                        s32 arrived;

                        if (player->moveDir == 1) {
                            arrived = obj->trans.z < -570.0f;
                        } else {
                            if (player->moveDir == -1) {
                                arrived = obj->trans.z > 570.0f;
                            } else {
                                arrived = 0;
                            }
                        }
                        if (arrived != 0) {
                            player->moveTime = 0;
                        }
                    }
                    if (player->moveTime > 0) {
                        tgtX = 100.0f;
                        tgtY = (float)(player->moveDir * 0x64);
                        player->moveTime--;
                    } else if (hit == 0) {
                        tgtX = 0.0f;
                        tgtY = 0.0f;
                        player->moveDir = 0;
                        player->moveTime = 0;
                    } else if (player->dif >= 2 && obj->trans.x >= 600.0f && laneDist[lane] == 2000.0f) {
                        tgtX = 0.0f;
                        tgtY = 0.0f;
                        player->moveDir = 0;
                        player->moveTime = 0;
                    } else if (player->aiDir == -1 && (lane - 1) >= 0 && laneDist[lane - 1] > laneDist[lane] && ((lane + 1) >= 0xC || laneDist[lane - 1] >= laneDist[lane + 1])) {
                        tgtX = 100.0f;
                        tgtY = 100.0f;
                        player->moveDir = 1;
                        player->moveTime = aiParam[player->dif];
                    } else if ((lane + 1) < 0xC && laneDist[lane + 1] > laneDist[lane] && ((lane - 1) < 0 || laneDist[lane + 1] >= laneDist[lane - 1])) {
                        tgtX = 100.0f;
                        tgtY = -100.0f;
                        player->moveDir = -1;
                        player->moveTime = aiParam[player->dif];
                    } else if ((lane - 1) >= 0 && laneDist[lane - 1] > laneDist[lane] && ((lane + 1) >= 0xC || laneDist[lane - 1] >= laneDist[lane + 1])) {
                        tgtX = 100.0f;
                        tgtY = 100.0f;
                        player->moveDir = 1;
                        player->moveTime = aiParam[player->dif];
                    } else if (((s32)(700.0f + obj->trans.z) % 100) < 0x1E) {
                        tgtX = 100.0f;
                        tgtY = -100.0f;
                        player->moveDir = -1;
                        player->moveTime = aiParam[player->dif + 4];
                    } else if (((s32)(700.0f + obj->trans.z) % 100) > 0x46) {
                        tgtX = 100.0f;
                        tgtY = 100.0f;
                        player->moveDir = 1;
                        player->moveTime = aiParam[player->dif + 4];
                    } else {
                        tgtX = 100.0f;
                        tgtY = 0.0f;
                        player->moveDir = 0;
                        player->moveTime = aiParam[player->dif + 8];
                    }
                    stkX = (0.5 * player->stkX) + (0.5 * tgtX);
                    player->stkX = stkX;
                    stkY = (0.5 * player->stkY) + (0.5 * tgtY);
                    player->stkY = stkY;
                } else {
                    stkX = 0.0f;
                    player->stkX = stkX;
                    stkY = 0.0f;
                    player->stkY = stkY;
                }
                if ((lbl_1_data_7C % 60) == 0 && player->dif >= 2) {
                    player->aiDir = (obj->trans.z < -400.0f) ? 1 : ((obj->trans.z > 400.0f) ? -1 : ((obj->trans.z < ((2.0f * obj->trans.z) + (400.0f * ((2.0f * ((float)rand8() / 255.0f)) - 1.0f)))) ? -1 : 1));
                }
            }
        }
    } else if (player->state == 2) {
        if (player->unk2C < 0.0f) {
            stkX = player->unk2C / 0.25f;
        } else {
            s32 t;

            if (player->stateTime < 0x14) {
                t = 0;
            } else if (player->stateTime < 0x3C) {
                t = ((player->stateTime - 0x14) << 8) / 40;
            } else {
                t = 0x100;
            }
            stkX = (float)((t * 0x18) / 256);
            stkY = (float)((t * 6) / 256);
        }
    }
    {
    float mx = 0.25 * stkX;
    float mz = 0.25 * -stkY;
    Vec move = { 0.0f, 0.0f, 0.0f };

    move.x = mx;
    move.z = mz;
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * CRotM[1].y);
    PSMTXMultVec(rotMtx, &move, &move);
    mx = move.x;
    mz = move.z;
    speed = sqrtf((mx * mx) + (mz * mz));
    if (speed >= 0.5f) {
        if (speed < 10.0f) {
            player->velX = mx;
            player->velZ = player->velZ + mz;
        } else {
            mx = mx / speed;
            mz = mz / speed;
            speed = 10.0f;
            player->velX = mx * speed;
            player->velZ = mz * speed;
        }
        player->speed = speed;
        if (player->state == 1) {
            obj->rot.y = 180.0 * (atan2(player->velX, player->velZ) / 3.141592653589793);
        }
        if (player->state == 1) {
            if (player->speed >= 8.0f) {
                motReq = 2;
            } else {
                motReq = 1;
            }
        }
    } else if (player->state == 1) {
        motReq = 0;
    }
    }
    obj->trans.x += player->velX;
    obj->trans.z += player->velZ;
    for (i = 0; i < 4; i++) {
        float dx = lbl_1_bss_2ED38[i]->trans.x - obj->trans.x;
        float dz = lbl_1_bss_2ED38[i]->trans.z - obj->trans.z;
        float dist;

        if (i != player->no) {
            if (dx == 0.0f && dz == 0.0f) {
                dz = -1.0f;
            }
            dist = sqrtf((dx * dx) + (dz * dz));
            if (dist < 100.0f) {
                obj->trans.x = lbl_1_bss_2ED38[i]->trans.x - (dx * (100.0f / dist));
                obj->trans.z = lbl_1_bss_2ED38[i]->trans.z - (dz * (100.0f / dist));
            }
        }
    }
    if (player->state == 1 && obj->trans.x > 700.0f) {
        obj->trans.x = 700.0f;
    }
    if (lbl_1_bss_2ED2C < 0x3EC || (lbl_1_bss_2ED2C == 0x3EC && lbl_1_bss_0 == 0.0f)) {
        for (i = 0; i < 0x40; i++) {
            if (lbl_1_bss_9D1C[i].no >= 0) {
                float reach = 50.0f + ((lbl_1_bss_9D1C[i].kind == 0) ? 0x28 : 0x96);

                if (fabs(lbl_1_bss_9D1C[i].x - obj->trans.x) <= reach) {
                    if (fabs(lbl_1_bss_9D1C[i].z - obj->trans.z) <= reach) {
                        if (lbl_1_bss_9D1C[i].kind == 0) {
                            s32 iter = 0;

                            while (iter < 4) {
                                float rangeF[2] = { 38.0f, 0.0f };
                                float dx = lbl_1_bss_9D1C[i].x - obj->trans.x;
                                float dz = lbl_1_bss_9D1C[i].z - obj->trans.z;
                                float d2;
                                float rad;
                                float dist;

                                dz *= 1.125f;
                                if (dx == 0.0f && dz == 0.0f) {
                                    dx = -1.0f;
                                }
                                d2 = (dx * dx) + (dz * dz);
                                rad = 50.0f + rangeF[lbl_1_bss_9D1C[i].kind];
                                if (d2 < (rad * rad)) {
                                    dist = sqrtf(d2);
                                    dx *= (50.0f + rangeF[lbl_1_bss_9D1C[i].kind]) / dist;
                                    dz *= (50.0f + rangeF[lbl_1_bss_9D1C[i].kind]) / dist;
                                    obj->trans.x = lbl_1_bss_9D1C[i].x - dx;
                                    if (obj->trans.x > lbl_1_bss_9D1C[i].x) {
                                        obj->trans.z = lbl_1_bss_9D1C[i].z - (dz / 1.125f);
                                    }
                                    iter++;
                                } else {
                                    break;
                                }
                            }
                        } else {
                            float dx = lbl_1_bss_9D1C[i].x - obj->trans.x;
                            float dz = lbl_1_bss_9D1C[i].z - obj->trans.z;
                            float d2;
                            float rad;
                            float dist;

                            if (dx == 0.0f && dz == 0.0f) {
                                dx = -1.0f;
                            }
                            d2 = (dx * dx) + (dz * dz);
                            rad = 198.0f;
                            if (d2 < (rad * rad)) {
                                dist = sqrtf(d2);
                                dx *= 198.0f / dist;
                                dz *= 198.0f / dist;
                                obj->trans.x = lbl_1_bss_9D1C[i].x - dx;
                                obj->trans.z = lbl_1_bss_9D1C[i].z - dz;
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        float dx = obj->trans.x - lbl_1_bss_2ED38[i]->trans.x;
        float dz = obj->trans.z - lbl_1_bss_2ED38[i]->trans.z;
        float dist;

        if (i != player->no) {
            if (dx == 0.0f && dz == 0.0f) {
                dz = -1.0f;
            }
            dist = sqrtf((dx * dx) + (dz * dz));
            if (dist < 100.0f) {
                lbl_1_bss_2ED38[i]->trans.x = obj->trans.x - (dx * (100.0f / dist));
                lbl_1_bss_2ED38[i]->trans.z = obj->trans.z - (dz * (100.0f / dist));
            }
        }
    }
    switch (player->state) {
        case 1:
            if (obj->trans.x <= -710.0f || obj->trans.z <= -610.0f || obj->trans.z >= 610.0f) {
                s32 fell;

                player->state = 2;
                Hu3DModelShadowReset(obj->mdlId[0]);
                player->stateTime = 0;
                fell = (obj->trans.z <= -610.0f || obj->trans.z >= 610.0f);
                player->unk2C = (fell != 0) ? 0.0f : (((obj->trans.x - prevX) < -0.1f) ? (obj->trans.x - prevX) : -0.1f);
            } else {
                break;
            }
        case 2:
            player->stateTime++;
            if (obj->trans.y > (-194.0f + groundOfs[player->charIdx])) {
                motReq = 3;
                player->velY += -1.6333333f;
                obj->trans.y += player->velY;
                if (obj->trans.y <= (-194.0f + groundOfs[player->charIdx])) {
                    for (i = 0; i < 0x48; i++) {
                        if (lbl_1_bss_977C[i].time == -1) {
                            break;
                        }
                    }
                    if (i < 0x48) {
                        lbl_1_bss_977C[i].time = 0xB;
                        lbl_1_bss_977C[i].x = obj->trans.x;
                        lbl_1_bss_977C[i].z = obj->trans.z;
                        lbl_1_bss_977C[i].type = 2;
                    }
                    // ORIGINAL BUG: dead expression left in the original code (computed, never stored)
                    -0.5 * player->velY;
                    if (player->padNo != -1) {
                        omVibrate(player->playerNo, 0xC, 0xC, 0);
                    }
                    player->unk2C *= 0.375f;
                    {
                        s32 clampF = 0;

                        if (player->unk2C < 0.0f && player->unk2C > -1.25f) {
                            clampF = 1;
                        }
                        player->unk2C = (clampF != 0) ? -1.25f : player->unk2C;
                    }
                    if (lbl_1_bss_2ED50[10].count < 3) {
                        lbl_1_bss_2ED50[10].x[lbl_1_bss_2ED50[10].count] = obj->trans.x;
                        lbl_1_bss_2ED50[10].pan[lbl_1_bss_2ED50[10].count] = 1;
                        lbl_1_bss_2ED50[10].count++;
                    }
                    HuAudFXPanning(CharFXPlay(player->charNo, 0x1F9), 64.0f + (32.0f * ((obj->trans.x - CenterM[1].x) / 700.0f)));
                }
            } else {
                motReq = 4;
                player->velY += -0.33333334f * ((obj->trans.y < -215.0f) ? -1 : 1);
                player->velY *= 0.95;
                if (obj->trans.y > (-194.0f + groundOfs[player->charIdx])) {
                    obj->trans.y = -194.0f + groundOfs[player->charIdx];
                }
                if (obj->trans.x < -1110.0f) {
                    if (player->no != 0) {
                        Hu3DModelAttrSet(obj->mdlId[0], 1);
                    }
                    obj->trans.x = 2000.0f;
                    obj->trans.z = -0x3E8 - (player->no * 0xC8);
                    player->unk2C = 0.0f;
                }
            }
            if (obj->trans.x > -710.0f && obj->trans.z > -610.0f && obj->trans.z < 610.0f) {
                if ((-obj->trans.x - 100.0f) > fabs(obj->trans.z)) {
                    obj->trans.x = -710.0f;
                } else {
                    obj->trans.z = (obj->trans.z < 0.0f) ? -0x262 : 0x262;
                }
            }
            {
                float cx;
                float cz;
                float dx;
                float dz;
                float d2;
                float rad;
                float dist;

                cx = (obj->trans.x <= -709.0f) ? -709.0f : obj->trans.x;
                if (obj->trans.z <= -609.0f) {
                    cz = -609.0f;
                } else {
                    cz = (obj->trans.z >= 609.0f) ? 609.0f : obj->trans.z;
                }
                dx = obj->trans.x - cx;
                dz = obj->trans.z - cz;
                d2 = (dx * dx) + (dz * dz);
                rad = 1.0f + ((player->stateTime >= 0xC) ? 100.0f : ((100.0f * (float)player->stateTime) / 12.0f));
                if (d2 <= (rad * rad)) {
                    dist = sqrtf(d2);
                    obj->trans.x = cx + (rad * (dx / dist));
                    obj->trans.z = cz + (rad * (dz / dist));
                }
            }
            break;
    }
    if (lbl_1_data_78 != -1 && player->state == 3) {
        motReq = 0;
        if (lbl_1_bss_2ED2C == 0x3ED) {
            motReq = 5;
            obj->rot.y *= 0.8f;
        }
    }
    if (player->forceMotNo >= 0) {
        motReq = player->forceMotNo;
    }
    if (motReq >= 0 && motReq != player->motNo) {
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[motReq], 0.0f, lbl_1_data_72[motReq], (lbl_1_data_6C[motReq] != 0) ? 0 : 0x40000001);
        player->motNo = motReq;
    }
    if (player->charIdx != 8) {
        s32 tblIdx;
        s32 curMot;
        float curTime;
        float effTbl[8][5][9] = {
            {
                { 0.0f, 10.0f, 0.125f, 0.3125f, 0.6875f, 1.0f, 5.0f, 26.0f, 0.0f },
                { 1.0f, 33.0f, -0.109375f, 0.21875f, 0.6875f, 1.125f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 9.0f, 0.125f, 0.109375f, 0.6875f, 1.125f, 0.0f, 0.0f, 0.0f },
                { 2.0f, 29.0f, 0.0625f, 0.09375f, 0.6875f, 1.125f, 0.0f, 3.0f, -0.234375f },
                { 2.0f, 13.0f, 0.125f, 0.234375f, 0.6875f, 1.125f, 0.0f, 8.0f, -0.171875f },
            },
            {
                { 0.0f, 0.0f, 0.203125f, 0.25f, 0.6875f, 1.125f, 4.0f, 17.0f, -0.09375f },
                { 1.0f, 8.0f, 0.0f, 0.328125f, 0.6875f, 1.125f, 4.0f, 13.0f, -0.1875f },
                { 1.0f, 30.0f, 0.0f, 0.328125f, 0.6875f, 1.125f, 4.0f, 13.0f, -0.1875f },
                { 2.0f, 3.0f, 0.0f, 0.90625f, 0.6875f, 1.125f, 4.0f, 13.0f, -0.328125f },
                { 2.0f, 20.0f, 0.0f, 1.046875f, 0.6875f, 1.125f, 4.0f, 9.0f, -0.359375f },
            },
            {
                { 0.0f, 10.0f, 0.0f, 0.25f, 0.4375f, 0.9375f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 32.0f, 0.0f, 0.25f, 0.4375f, 0.9375f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 8.0f, 0.0f, 0.25f, 0.4375f, 0.9375f, 0.0f, 0.0f, 0.0f },
                { 2.0f, 18.0f, 0.0f, 0.359375f, 0.4375f, 0.9375f, 0.0f, 0.0f, 0.0f },
                { 2.0f, 3.0f, 0.0f, 0.359375f, 0.4375f, 0.9375f, 0.0f, 0.0f, 0.0f },
            },
            {
                { 0.0f, 10.0f, 0.0f, 0.390625f, 0.796875f, 1.359375f, 0.0f, 0.0f, 0.09375f },
                { 1.0f, 31.0f, 0.0f, 0.390625f, 0.796875f, 1.359375f, 0.0f, 0.0f, 0.09375f },
                { 1.0f, 8.0f, 0.0f, 0.390625f, 0.796875f, 1.359375f, 0.0f, 0.0f, 0.09375f },
                { 2.0f, 29.0f, 0.0f, 0.015625f, 0.796875f, 1.359375f, 0.0f, 0.0f, 0.09375f },
                { 2.0f, 12.0f, 0.0f, 0.015625f, 0.796875f, 1.359375f, 0.0f, 0.0f, 0.09375f },
            },
            {
                { 0.0f, 10.0f, 0.0f, 1.046875f, 0.84375f, 1.34375f, 0.0f, 23.0f, 0.453125f },
                { 1.0f, 36.0f, 0.0f, 1.046875f, 0.8125f, 1.34375f, 0.0f, 26.0f, 0.203125f },
                { 1.0f, 9.0f, 0.0f, 1.046875f, 0.8125f, 1.34375f, 0.0f, 26.0f, 0.203125f },
                { 2.0f, 4.0f, 0.0f, 1.25f, 0.8125f, 1.34375f, 0.0f, 26.0f, 0.140625f },
                { 2.0f, 22.0f, 0.0f, 1.25f, 0.8125f, 1.34375f, 0.0f, 26.0f, 0.140625f },
            },
            {
                { 0.0f, 10.0f, -0.015625f, 1.40625f, 0.46875f, 1.34375f, 0.0f, 33.0f, 0.984375f },
                { 1.0f, 21.0f, 0.0f, 2.796875f, 0.46875f, 1.25f, 0.0f, 22.0f, -0.46875f },
                { 1.0f, 1.0f, 0.0f, 2.796875f, 0.46875f, 1.25f, 0.0f, 22.0f, -0.46875f },
                { 2.0f, 29.0f, 0.0f, 2.3125f, 0.46875f, 1.25f, 0.0f, 32.0f, -0.84375f },
                { 2.0f, 13.0f, 0.0f, 2.9375f, 0.46875f, 1.25f, 0.0f, 29.0f, -0.9375f },
            },
            {
                { 0.0f, 0.0f, 0.0f, 0.359375f, 0.625f, 0.828125f, 4.0f, 19.0f, 0.109375f },
                { 1.0f, 19.0f, 0.0f, 0.203125f, 0.625f, 0.828125f, 0.0f, 2.0f, -0.171875f },
                { 1.0f, 41.0f, 0.0f, 0.203125f, 0.625f, 0.828125f, 0.0f, 2.0f, -0.171875f },
                { 2.0f, 15.0f, 0.0f, 0.0f, 0.625f, 0.828125f, 0.0f, 0.0f, -0.171875f },
                { 2.0f, 1.0f, 0.0f, 0.0f, 0.625f, 0.828125f, 0.0f, 0.0f, -0.171875f },
            },
            {
                { 0.0f, 0.0f, 0.0f, -0.734375f, 1.3125f, 1.390625f, 0.0f, 15.0f, 0.21875f },
                { 1.0f, 1.0f, 0.0f, -1.078125f, 1.3125f, 1.390625f, 0.0f, 0.0f, -0.328125f },
                { 1.0f, 22.0f, 0.0f, -1.078125f, 1.3125f, 1.390625f, 0.0f, 0.0f, -0.328125f },
                { 2.0f, 1.0f, 0.0f, -1.171875f, 1.3125f, 1.390625f, 0.0f, 0.0f, -0.28125f },
                { 2.0f, 17.0f, 0.0f, -1.171875f, 1.3125f, 1.390625f, 0.0f, 0.0f, -0.28125f },
            },
        };

        if (player->charIdx < 5) {
            tblIdx = player->charIdx;
        } else {
            if (player->charIdx == 5) {
                tblIdx = 2;
            } else {
                tblIdx = (player->charIdx < 9) ? player->charIdx - 1 : player->charIdx - 2;
            }
        }
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) == -1) {
            curMot = Hu3DMotionIDGet(obj->mdlId[0]);
        } else {
            curMot = Hu3DMotionShiftIDGet(obj->mdlId[0]);
        }
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) == -1) {
            curTime = Hu3DMotionTimeGet(obj->mdlId[0]);
        } else {
            curTime = Hu3DMotionShiftTimeGet(obj->mdlId[0]);
        }
        if (lbl_1_bss_2ED2C >= 0x3EA) {
            if (player->prevMotId == obj->mtnId[0] && curMot != obj->mtnId[0]) {
                for (k = 0; k < 2; k++) {
                    for (i = 0; i < 0x280; i++) {
                        if (lbl_1_bss_1F7C[i].time == -1) {
                            break;
                        }
                    }
                    if (i < 0x280) {
                        lbl_1_bss_1F7C[i].time = 0xB;
                        lbl_1_bss_1F7C[i].x = obj->trans.x + ((lbl_1_bss_9D1C[k].kind == 1) ? -0x28 : 0);
                        lbl_1_bss_1F7C[i].z = (obj->trans.z + (float)((rand8() * 0x10) / 255)) - 8.0f;
                        lbl_1_bss_1F7C[i].unk18 = effTbl[tblIdx][0][2];
                        lbl_1_bss_1F7C[i].unk1C = effTbl[tblIdx][0][3];
                        lbl_1_bss_1F7C[i].scaleZ = effTbl[tblIdx][0][4];
                        lbl_1_bss_1F7C[i].scaleX = effTbl[tblIdx][0][5];
                        lbl_1_bss_1F7C[i].rotA = (-obj->rot.y - 90.0f) + effTbl[tblIdx][0][6];
                        lbl_1_bss_1F7C[i].rotB = effTbl[tblIdx][0][7];
                        lbl_1_bss_1F7C[i].zOfs = effTbl[tblIdx][0][8] * 0.015625f;
                        lbl_1_bss_1F7C[i].type = player->charIdx + 2;
                        lbl_1_bss_1F7C[i].side = k;
                    }
                }
            }
            for (k = 1; k < 5; k++) {
                if (curMot == player->prevMotId) {
                    s16 motSel = (k < 3) ? obj->mtnId[1] : obj->mtnId[2];

                    if (curMot == motSel && player->prevMotTime < effTbl[tblIdx][k][1] && curTime >= effTbl[tblIdx][k][1]) {
                        for (i = 0; i < 0x280; i++) {
                            if (lbl_1_bss_1F7C[i].time == -1) {
                                break;
                            }
                        }
                        if (i < 0x280) {
                            lbl_1_bss_1F7C[i].time = 0xB;
                            lbl_1_bss_1F7C[i].x = obj->trans.x + ((lbl_1_bss_9D1C[k].kind == 1) ? -0x28 : 0);
                            lbl_1_bss_1F7C[i].z = (obj->trans.z + (float)((rand8() * 0x10) / 255)) - 8.0f;
                            lbl_1_bss_1F7C[i].unk18 = effTbl[tblIdx][k][2];
                            lbl_1_bss_1F7C[i].unk1C = effTbl[tblIdx][k][3];
                            lbl_1_bss_1F7C[i].scaleZ = effTbl[tblIdx][k][4];
                            lbl_1_bss_1F7C[i].scaleX = effTbl[tblIdx][k][5];
                            lbl_1_bss_1F7C[i].rotA = (-obj->rot.y - 90.0f) + effTbl[tblIdx][k][6];
                            lbl_1_bss_1F7C[i].rotB = effTbl[tblIdx][k][7];
                            lbl_1_bss_1F7C[i].zOfs = effTbl[tblIdx][k][8] * 0.015625f;
                            lbl_1_bss_1F7C[i].type = player->charIdx + 2;
                            lbl_1_bss_1F7C[i].side = 1 - ((k - 1) % 2);
                        }
                    }
                }
            }
        }
        player->prevMotId = curMot;
        player->prevMotTime = curTime;
    }
    {
        s32 headFlip[10] = { 1, 1, 0, 0, 0, 0, 0, 1, 1, 1 };

        if (lbl_1_bss_2ED2C == 0x3E9) {
            float sideA;
            float toX;
            float toZ;
            float ang;
            float headArg;
            s32 headAttr;

            sideA = (obj->rot.y > 0.0f) ? -0xB4 : 0xB4;
            toX = lbl_1_bss_9D1C[0].x;
            toZ = lbl_1_bss_9D1C[0].z;
            ang = 180.0 * (atan2(obj->trans.x - toX, obj->trans.z - toZ) / 3.141592653589793);
            ang += 360.0f;
            ang -= (ang >= 360.0f) ? 0x168 : 0;
            ang = 180.0 + (0.5 * (ang - 180.0f));
            player->headRot = ang;
            if (headFlip[player->charIdx] != 0) {
                headArg = 180.0f + -player->headRot;
            } else {
                headArg = 180.0f + player->headRot;
            }
            if (headFlip[player->charIdx] != 0) {
                headAttr = 0x100;
            } else {
                headAttr = 0x80;
            }
            Hu3DMotionForceSet(obj->mdlId[0], "ske_head", headAttr, headArg);
        } else if (lbl_1_bss_2ED2C == 0x3EA) {
            s32 near = 0;
            float headArg;
            s32 headAttr;

            player->headRot = 180.0 + (0.96875 * (player->headRot - 180.0f));
            if (player->headRot > 179.0f && player->headRot < 181.0f) {
                near = 1;
            }
            player->headRot = (near != 0) ? 180.0f : player->headRot;
            if (player->headRot != 180.0f) {
                if (headFlip[player->charIdx] != 0) {
                    headArg = 180.0f + -player->headRot;
                } else {
                    headArg = 180.0f + player->headRot;
                }
                if (headFlip[player->charIdx] != 0) {
                    headAttr = 0x100;
                } else {
                    headAttr = 0x80;
                }
                Hu3DMotionForceSet(obj->mdlId[0], "ske_head", headAttr, headArg);
            } else {
                if (headFlip[player->charIdx] != 0) {
                    headAttr = 0x100;
                } else {
                    headAttr = 0x80;
                }
                Hu3DMotionNoMotReset(obj->mdlId[0], "ske_head", headAttr);
            }
        }
    }
    if (player->unk2C < 0.0f && obj->trans.y <= (-194.0f + groundOfs[player->charIdx]) && (0.75f * (obj->trans.x - prevX)) < player->unk2C) {
        player->unk2C = 0.75f * (obj->trans.x - prevX);
    } else if (player->unk2C < 0.0f && (obj->trans.x - prevX) > player->unk2C) {
        obj->trans.x = prevX + player->unk2C;
    }
    if (player->no == 3) {
        for (i = 0; i < 4; i++) {
            M505Player *other = lbl_1_bss_2ED38[i]->data;

            if (other->state == 1) {
                if (lbl_1_bss_2ED38[i]->trans.x <= -710.0f || lbl_1_bss_2ED38[i]->trans.z <= -610.0f || lbl_1_bss_2ED38[i]->trans.z >= 610.0f) {
                    s32 fell;

                    other->state = 2;
                    Hu3DModelShadowReset(lbl_1_bss_2ED38[i]->mdlId[0]);
                    other->stateTime = 0;
                    fell = (lbl_1_bss_2ED38[i]->trans.z <= -610.0f || lbl_1_bss_2ED38[i]->trans.z >= 610.0f);
                    other->unk2C = (fell != 0) ? 0.0f : (((lbl_1_bss_2ED38[i]->trans.x - other->prevX) < -0.1f) ? (lbl_1_bss_2ED38[i]->trans.x - other->prevX) : -0.1f);
                }
            }
        }
    }
    CharModelVoicePanSet(player->charNo, 64.0f + (32.0f * ((obj->trans.x - CenterM[1].x) / 700.0f)));
}

s8 lbl_1_data_111[4] = { 4, -1, 4, 4 };
s8 lbl_1_data_115[4] = { 0, 0, 0, 0 };
s8 lbl_1_data_119 = 1;
s32 lbl_1_data_11C[2] = { -1, -1 };
s32 lbl_1_data_124 = 0x3C;
s32 lbl_1_data_128 = 0x78;
s32 lbl_1_data_12C[2] = { 0, 0 };

// NONMATCHING: logic complete; original keeps 0.0625f and other constants in float locals and has a 0x90-byte larger frame; locals/temporaries not recovered
// VERIFIED 19 Dec (structdiff review): remaining DIFFs are harmless: the lerp constants are pre-folded here
// (x*(1-t)+c*t with t=1/16: 0.9375f, -2.5f, 268.75f ... all exact in float, bit-identical results), bool temps live in
// registers instead of stack slots, array elements are addressed through a cached pointer instead of re-indexed
// (add/mulli), a dead zero-initialised local is omitted, and a switch compare chain is biased differently.
void fn_1_4FB4(OMOBJ *obj)
{
    M505Player *playerP[4];
    s32 motBase[4] = { 0, 2, 4, 6 };
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    s32 lim;
    s32 flag;
    s32 freeSlot;
    s32 selA;
    float rate;
    float limit[12];
    s32 cnt2[2];
    s32 anySnd;
    s32 selB;
    s32 selC;
    s32 selD;
    s32 selE;
    s32 selF;

    for (i = 0; i < 4; i++) {
        playerP[i] = lbl_1_bss_2ED38[i]->data;
    }
    if (lbl_1_bss_2ED2C >= 0x3EB) {
        Hu3DModelAttrSet(obj->mdlId[1], 1);
        Hu3DModelAttrSet(obj->mdlId[2], 1);
    }
    if (lbl_1_bss_2ED2C >= 0x3EC && lbl_1_bss_0 > 0.0f) {
        rate = 1.0f - 0.0625f;
        CRotM[1].x = (-40.0f * 0.0625f) + (CRotM[1].x * rate);
    }
    if (lbl_1_bss_2ED2C == 0x3EC && lbl_1_bss_0 == 0.0f) {
        for (i = 0; i < 0x40; i++) {
            if (lbl_1_bss_9D1C[i].no >= 0 && lbl_1_bss_9D1C[i].pic != 1) {
                lbl_1_bss_9D1C[i].pic = 3;
                lbl_1_bss_9D1C[i].unk30 = 0;
                lbl_1_bss_9D1C[i].unk32 = 0x100;
                lbl_1_bss_9D1C[i].unk14 = 0.0f;
                lbl_1_bss_9D1C[i].unk10 = 0.0f;
                lbl_1_bss_9D1C[i].unkC = 0.0f;
                lbl_1_bss_9D1C[i].unk37 = 0;
                if (lbl_1_bss_9D1C[i].unk36 >= 0) {
                    if (lbl_1_bss_9D1C[i].kind == 0) {
                        selA = 0xC;
                    } else {
                        selA = lbl_1_bss_9D1C[i].unk36 + 0x12;
                    }
                    Hu3DMotionSet(obj->mdlId[selA], obj->mtnId[lbl_1_bss_9D1C[i].kind + motBase[lbl_1_bss_9D1C[i].pic]]);
                    Hu3DMotionTimeSet(obj->mdlId[selA], 0.0f);
                    Hu3DMotionSpeedSet(obj->mdlId[selA], 0.29411766f);
                    Hu3DModelAttrReset(obj->mdlId[selA], 0x40000001);
                }
            }
        }
    }
    lbl_1_bss_10 += 0.0009765625f;
    Hu3DWaterTexPosSet(2.0f * -lbl_1_bss_10, lbl_1_bss_10, -lbl_1_bss_10);
    for (i = 0; i < 4; i++) {
        if (lbl_1_data_119 == 0 && i == 0 && lbl_1_data_111[i] != -1 && lbl_1_data_115[i] != -1) {
#if defined(TARGET_PC) && !M505_GPUKEY
            port_gx_cpu_sync((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]), lbl_1_bss_11EC[i]); /* PORT (readback1) */
#endif
            for (j = 0; j < 0x38; j++) {
                for (k = 0; k < 0x3C; k++) {
                    u16 *px = (u16 *)((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]) + ((j + (k * 0x38)) * 2));

                    // ENDIAN: px points into a GX texture image (RGB5A3, big-endian halfwords): the port's texture path keeps
                    // texture memory in GX byte order, so read and write the texel byte-swapped on little-endian
#ifdef TARGET_PC
                    if (M505_TEXEL_RD(px) == 0x8000) {
                        M505_TEXEL_WR(px, 2);
                    }
#else
                    if (*px == 0x8000) {
                        *px = 2;
                    }
#endif
                }
            }
#if defined(TARGET_PC) && !M505_GPUKEY
            DCFlushRange((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]), lbl_1_bss_11EC[i]); /* PORT: the keyed texels are new bytes for the port's texture cache (the console reads them from memory) */
#endif
        }
        if (lbl_1_data_119 == 0 && i == 1 && lbl_1_data_111[i] == 0) {
#if defined(TARGET_PC) && !M505_GPUKEY
            port_gx_cpu_sync((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]), lbl_1_bss_11EC[i]); /* PORT (readback1) */
            port_gx_cpu_sync(lbl_1_bss_119C[i], lbl_1_bss_11EC[i]);
#endif
            for (j = 0; j < 0x50; j++) {
                for (k = 0; k < 0x44; k++) {
                    u16 *px = (u16 *)((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]) + ((j + (k * 0x50)) * 2));
                    u16 src;
                    u16 base;
                    s32 bR;
                    s32 sR;
                    s32 sG;
                    s32 sB;
                    s32 a;
                    s32 aRaw;
                    s32 mul;
                    s32 r;
                    s32 g;
                    s32 b;
                    s32 t;
                    u16 out;

                    // ENDIAN: src/base/out are texels of GX texture images (big-endian halfwords, GX byte order in memory)
#ifdef TARGET_PC
                    src = M505_TEXEL_RD(px);
                    base = M505_TEXEL_RD((u16 *)lbl_1_bss_119C[i] + (j + (k * 0x50)));
#else
                    src = *px;
                    base = *((u16 *)lbl_1_bss_119C[i] + (j + (k * 0x50)));
#endif
                    bR = (base & 0x7C00) >> 7;
                    sR = (src & 0x7C00) >> 7;
                    sG = (src & 0x3E0) >> 2;
                    sB = (src & 0x1F) * 8;
                    aRaw = 0xFF - (sR - bR);
                    if (aRaw >= 0xFF) {
                        a = 0xFF;
                    } else {
                        if (aRaw <= 0) {
                            t = 0;
                        } else {
                            t = aRaw;
                        }
                        a = t;
                    }
                    mul = 0xFF00 / a;
                    t = (bR * (u16)mul) / 256;
                    if (t >= 0xFF) {
                        r = 0xFF;
                    } else {
                        if (t <= 0) {
                            r = 0;
                        } else {
                            r = t;
                        }
                    }
                    t = (((base & 0x3E0) >> 2) * (u16)mul) / 256;
                    if (t >= 0xFF) {
                        g = 0xFF;
                    } else {
                        if (t <= 0) {
                            g = 0;
                        } else {
                            g = t;
                        }
                    }
                    t = (((base & 0x1F) * 8) * (u16)mul) / 256;
                    if (t >= 0xFF) {
                        b = 0xFF;
                    } else {
                        if (t <= 0) {
                            b = 0;
                        } else {
                            b = t;
                        }
                    }
                    if (a >= 0xE0) {
                        out = ((b & 0xF8) >> 3) | (((r & 0xF8) << 7) | ((g & 0xF8) * 4)) | 0x8000;
                    } else {
                        out = ((a & 0xE0) << 7) | (((b & 0xF0) >> 4) | (((r & 0xF0) * 0x10) | (g & 0xF0)));
                    }
#ifdef TARGET_PC
                    M505_TEXEL_WR(px, out);
#else
                    *px = out;
#endif
                }
            }
            DCFlushRange((u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + (lbl_1_data_115[i] * lbl_1_bss_11EC[i]), lbl_1_bss_11EC[i]);
        }
    }
    if (lbl_1_data_119 == 1 && lbl_1_bss_1154 == 0.0f && lbl_1_bss_1150 == 0.0f) {
        Vec pts[2] = { { 0.0f, 0.0f, 0.0f }, { -256.0f, 256.0f, 0.0f } };
        Vec scr[2];
        Mtx lookMtx;
        Mtx lookInv;

        for (i = 0; i < 2; i++) {
            pts[i].x += Hu3DCamera[1].target.x;
            pts[i].y += Hu3DCamera[1].target.y;
            pts[i].z += Hu3DCamera[1].target.z;
            MTXLookAt(lookMtx, &Hu3DCamera[1].pos, &Hu3DCamera[1].up, &Hu3DCamera[1].target);
            PSMTXTranspose(lookMtx, lookInv);
            PSMTXMultVec(lookInv, &pts[i], &scr[i]);
            Hu3D3Dto2D(&scr[i], 1, &pts[i]);
            pts[i].x = 320.0f + (640.0f * ((pts[i].x - 288.0f) / 576.0f));
            pts[i].y = 240.0f + (480.0f * ((pts[i].y - 240.0f) / 480.0f));
        }
        lbl_1_bss_1154 = fabs(pts[0].x - pts[1].x) * 0.00390625;
        lbl_1_bss_1154 = 1.0f / lbl_1_bss_1154;
        lbl_1_bss_1150 = fabs(pts[0].y - pts[1].y) * 0.00390625;
        lbl_1_bss_1150 = 1.0f / lbl_1_bss_1150;
    }
    if (!WipeCheckEnd()) {
        cnt = 0;
        for (i = 0; i < 4; i++) {
            if (i == 0) {
                lim = (lbl_1_data_119 >= 2) ? 4 : 4;
            } else {
                lim = 1;
            }
            if (lbl_1_data_111[i] < lim) {
                cnt++;
                lbl_1_data_115[i]++;
                if (lbl_1_data_119 == 0 && i == 0 && lbl_1_data_111[3] < 1 && lbl_1_data_111[0] == 2) {
                    lbl_1_data_115[i] = 0;
                }
                if (lbl_1_data_111[i] == -1 || lbl_1_data_F0[i][lbl_1_data_111[i]] <= lbl_1_data_115[i]) {
                    if (lbl_1_data_119 == 4 && i == 0) {
                        if (lbl_1_data_111[i] == 5) {
                            lbl_1_data_111[i] = 3;
                        } else if (lbl_1_data_111[i] == 3) {
                            lbl_1_data_111[i] = 2;
                        } else if (lbl_1_data_111[i] == 2) {
                            lbl_1_data_111[i] = 4;
                        } else {
                            lbl_1_data_111[i] = 0;
                        }
                    } else if (lbl_1_data_119 == 2 && i == 0) {
                        if (lbl_1_data_111[i] == 1) {
                            lbl_1_data_111[i] = 3;
                        } else if (lbl_1_data_111[i] == 3) {
                            lbl_1_data_111[i] = 2;
                        } else if (lbl_1_data_111[i] == 2) {
                            lbl_1_data_111[i] = 4;
                        } else {
                            lbl_1_data_111[i] = lbl_1_data_111[i] + 1;
                        }
                    } else {
                        lbl_1_data_111[i]++;
                    }
                    lbl_1_data_115[i] = 0;
                    if (i == 0) {
                        lim = (lbl_1_data_119 >= 2) ? 4 : 4;
                    } else {
                        lim = 1;
                    }
                    if (lbl_1_data_111[i] >= lim) {
                        Hu3DModelAttrSet(obj->mdlId[i + 0xD], 1);
                    }
                }
                if (i == 0) {
                    lim = (lbl_1_data_119 >= 2) ? 4 : 4;
                } else {
                    lim = 1;
                }
                if (lbl_1_data_111[i] < lim) {
                    if (i == 0) {
                        if (i != 0 || lbl_1_data_111[i] != 3 || lbl_1_data_115[i] < 0x36) {
                            Hu3DMotionSet(obj->mdlId[i + 0xD], obj->mtnId[i + motBase[lbl_1_data_111[i]]]);
                        }
                        if (lbl_1_data_111[i] >= 2) {
                            float yRot;

                            flag = 0;
                            if (lbl_1_data_111[i] == 3 && lbl_1_data_115[i] < 0x3C) {
                                flag = 1;
                            }
                            if (flag != 0) {
                                yRot = -90.0 + (1.5 * (double)lbl_1_data_115[i]);
                            } else {
                                yRot = 0.0;
                            }
                            Hu3DModelRotSet(obj->mdlId[i + 0xD], 0.0f, yRot, 0.0f);
                        } else {
                            Hu3DModelRotSet(obj->mdlId[i + 0xD], 0.0f, -90.0f, 0.0f);
                        }
                    }
                    if (i == 0 && lbl_1_data_111[i] == 3 && lbl_1_data_115[i] >= 0x36) {
                        if (i == 0 && lbl_1_data_111[i] == 3 && lbl_1_data_115[i] == 0x36) {
                            Hu3DMotionShiftSet(obj->mdlId[i + 0xD], obj->mtnId[4], 40.0f, 6.0f, 0);
                        }
                    } else {
                        float divT;

                        flag = 0;
                        if (i == 0 && lbl_1_data_111[i] == 3) {
                            flag = 1;
                        }
                        if (flag != 0) {
                            divT = 2.0f;
                        } else {
                            divT = 1.0f;
                        }
                        Hu3DMotionTimeSet(obj->mdlId[i + 0xD], (float)lbl_1_data_115[i] / divT);
                    }
                    Hu3DModelAttrReset(obj->mdlId[i + 0xD], 1);
                }
            }
        }
        if (lbl_1_data_119 == 0 && lbl_1_data_111[3] >= 1 && lbl_1_data_111[0] >= 2 && lbl_1_data_111[0] <= 3) {
            rate = 1.0f - 0.0625f;
            if (lbl_1_data_111[0] == 2 || (lbl_1_data_111[0] == 2 && lbl_1_data_115[0] == 0)) {
                CRotM[0].x = -40.0f;
            } else {
                CRotM[0].x = (-40.0f * 0.0625f) + (CRotM[0].x * rate);
            }
        } else {
            CRotM[0].x = -63.0f;
        }
        if (lbl_1_data_119 == 2) {
            CRotM[0].x = -90.0f;
        }
        if (cnt == 0 && lbl_1_data_119 == 1) {
            lbl_1_data_119 = 0;
            lbl_1_data_111[3] = -1;
            lbl_1_data_111[2] = -1;
            lbl_1_data_111[1] = -1;
            lbl_1_data_111[0] = -1;
            lbl_1_data_115[3] = 0;
            lbl_1_data_115[2] = 0;
            lbl_1_data_115[1] = 0;
            lbl_1_data_115[0] = 0;
            Hu3DModelRotSet(obj->mdlId[3], 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(obj->mdlId[7], 1);
        } else if (cnt == 0 && lbl_1_data_119 == 0) {
            float vec7D8[6] = { -1.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f };

            lbl_1_data_119 = 2;
            lbl_1_data_111[3] = 4;
            lbl_1_data_111[2] = 4;
            lbl_1_data_111[1] = 4;
            lbl_1_data_111[0] = 4;
            lbl_1_data_111[0] = -1;
            lbl_1_data_115[3] = 0;
            lbl_1_data_115[2] = 0;
            lbl_1_data_115[1] = 0;
            lbl_1_data_115[0] = 0;
            CRotM[0].x = -90.0f;
            Hu3DModelPosSet(obj->mdlId[3], 0.0f, 0.0f, -1.0f);
            Hu3DModelLayerSet(obj->mdlId[3], 2);
            Hu3DModelRotSet(obj->mdlId[3], 255.0f, 255.0f, 255.0f);
        } else if (cnt == 0 && lbl_1_data_119 == 2) {
            lbl_1_data_119++;
#ifdef TARGET_PC
            gPortPhotos = 0; /* the last one was copied on the step before this: from here on a late step may go undrawn */
#endif
#if defined(TARGET_PC) && !M505_GPUKEY
            /* PORT: all photos are taken: once more over every one of them.  On the console one penguin photo still had its black background (idx 4). */
            for (i = 0; i < 4; i++) {
                for (j = 0; j < lbl_1_data_F0[0][i]; j++) {
                    u8 *photo = (u8 *)lbl_1_bss_11AC[0][i] + j * lbl_1_bss_11EC[0];
                    s32 left = 0;
                    port_gx_cpu_sync(photo, lbl_1_bss_11EC[0]);
                    for (k = 0; k < 0x38 * 0x3C; k++) {
                        if (M505_TEXEL_RD(photo + k * 2) == 0x8000) {
                            M505_TEXEL_WR(photo + k * 2, 2);
                            left++;
                        }
                    }
                    if (left) {
                        fprintf(stderr, "[m505] photo %d/%d: %d texels keyed late\n", i, j, left);
                    }
                    DCFlushRange(photo, lbl_1_bss_11EC[0]);
                    port_gx_cpu_drop(photo, lbl_1_bss_11EC[0]); /* whatever happened before: from here on the keyed bytes are what is drawn, not the screen copy */
                }
            }
#endif
            for (i = 0; i < 4; i++) {
                if (i == 0) {
                    Hu3DModelShadowSet(obj->mdlId[i + 0xD]);
                }
                Hu3DModelLayerSet(obj->mdlId[i + 0xD], 1);
                Hu3DModelCameraSet(obj->mdlId[i + 0xD], 2);
                Hu3DModelAttrSet(obj->mdlId[i + 0xD], 1);
            }
            Hu3DModelPosSet(obj->mdlId[3], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(obj->mdlId[3], 0);
            Hu3DModelAttrSet(obj->mdlId[3], 1);
            Hu3DModelAttrSet(obj->mdlId[4], 1);
        } else if (cnt == 0 && lbl_1_data_119 == 4) {
            lbl_1_data_119 = 3;
            Hu3DModelAttrSet(obj->mdlId[4], 1);
        }
    }
    if (omSysExitReq != 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrSet(obj->mdlId[i + 0xD], 1);
        }
    }
    flag = 0;
    if (lbl_1_data_7C > 0 && lbl_1_bss_2ED2C >= 0x3EB) {
        flag = 1;
    }
    lbl_1_data_7C -= flag;
    flag = 0;
    if (lbl_1_bss_4 > 0 && lbl_1_bss_2ED2C >= 0x3E9) {
        flag = 1;
    }
    lbl_1_bss_4 += flag;
    lbl_1_bss_14 -= lbl_1_bss_14 > 0;
    if (lbl_1_bss_14 == 0) {
        if ((rand8() % 2) == 0) {
            for (i = 0; i < 0x60; i++) {
                if (lbl_1_bss_11FC[i].time == -1) {
                    break;
                }
            }
            if (i < 0x60) {
                s32 col;
                s32 hold;

                if (lbl_1_bss_4 > 0x1E0) {
                    hold = 0;
                } else {
                    hold = ((0x1E0 - lbl_1_bss_4) * 0xE) / 480;
                }
                lbl_1_bss_14 = hold + 0xC;
                do {
                    col = rand8() % 4;
                } while (col == lbl_1_data_11C[0] || col == lbl_1_data_11C[1]);
                lbl_1_data_11C[1] = lbl_1_data_11C[0];
                lbl_1_data_11C[0] = col;
                lbl_1_bss_11FC[i].time = 0;
                lbl_1_bss_11FC[i].x = ((float)(col * 0x1C2) + (450.0f * ((float)rand8() / 255.0f))) - 900.0f;
                lbl_1_bss_11FC[i].y = 2400.0f;
                lbl_1_bss_11FC[i].z = (1800.0f * ((float)rand8() / 255.0f)) - 900.0f;
                lbl_1_bss_11FC[i].unkC = 0.0f;
                lbl_1_bss_11FC[i].unk10 = ((rand8() % 2) * 2) - 1;
                lbl_1_bss_11FC[i].unk14 = -4.0f;
                lbl_1_bss_11FC[i].alpha = 0;
                lbl_1_bss_11FC[i].type = rand8() % 2;
                lbl_1_bss_11FC[i].frame = (s8)((float)lbl_1_data_F0[lbl_1_bss_11FC[i].type + 2][0] * ((float)rand8() / 255.0f));
                lbl_1_bss_11FC[i].flag = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(obj->mdlId[i + 8], 1);
    }
    for (i = 0; i < 0x60; i++) {
        if (lbl_1_bss_11FC[i].time >= 0) {
            if (lbl_1_bss_11FC[i].y < 20.0f) {
                lbl_1_bss_11FC[i].time = -1;
            } else {
                float aVal;
                float aTmp;

                lbl_1_bss_11FC[i].time++;
                lbl_1_bss_11FC[i].x += lbl_1_bss_11FC[i].unkC;
                lbl_1_bss_11FC[i].y += lbl_1_bss_11FC[i].unk14;
                lbl_1_bss_11FC[i].unkC = (float)((double)lbl_1_bss_11FC[i].unkC + (0.0078125 * (double)lbl_1_bss_11FC[i].unk10));
                if ((lbl_1_bss_11FC[i].unk10 == 1 && lbl_1_bss_11FC[i].unkC >= 0.25f) || (lbl_1_bss_11FC[i].unk10 == -1 && lbl_1_bss_11FC[i].unkC <= -0.25f)) {
                    lbl_1_bss_11FC[i].unk10 = -lbl_1_bss_11FC[i].unk10;
                }
                if (lbl_1_bss_11FC[i].y < 20.0f) {
                    aVal = 0.0f;
                } else {
                    if (lbl_1_bss_11FC[i].y < 300.0f) {
                        aTmp = (255.0f * (lbl_1_bss_11FC[i].y - 20.0f)) / 280.0f;
                    } else {
                        aTmp = 255.0f;
                    }
                    aVal = aTmp;
                }
                lbl_1_bss_11FC[i].alpha = (s8)aVal;
                lbl_1_bss_11FC[i].frame = lbl_1_bss_11FC[i].frame + 1;
                lbl_1_bss_11FC[i].frame = lbl_1_bss_11FC[i].frame % lbl_1_data_F0[lbl_1_bss_11FC[i].type + 2][0];
                if (lbl_1_bss_11FC[i].flag >= 0 && lbl_1_bss_2ED2C == 0x3EA) {
                    lbl_1_bss_11FC[i].flag = -1;
                }
                if (lbl_1_bss_11FC[i].flag >= 0) {
                    Hu3DModelRotSet(obj->mdlId[lbl_1_bss_11FC[i].flag + 8], CRotM[1].x, 0.0f, 0.0f);
                    Hu3DModelPosSet(obj->mdlId[lbl_1_bss_11FC[i].flag + 8], lbl_1_bss_11FC[i].x, lbl_1_bss_11FC[i].y, lbl_1_bss_11FC[i].z);
                    Hu3DMotionTimeSet(obj->mdlId[lbl_1_bss_11FC[i].flag + 8], (float)lbl_1_bss_11FC[i].frame);
                    Hu3DModelAttrReset(obj->mdlId[lbl_1_bss_11FC[i].flag + 8], 1);
                }
            }
        }
    }
    if (lbl_1_bss_2ED2C <= 0x3E9) {
        if (lbl_1_data_124 < 0x78) {
            lbl_1_data_124++;
            CenterM[1].x -= 8.0f * ((float)lbl_1_data_124 / 120.0f);
        } else if (CenterM[1].x >= 434.0f) {
            CenterM[1].x -= 8.0f;
        } else if (lbl_1_data_128 > 0) {
            CenterM[1].x -= 8.0f * ((float)lbl_1_data_128 / 120.0f);
            lbl_1_data_128--;
        }
    }
    if (lbl_1_bss_2ED2C == 0x3EA) {
        rate = 1.0f - 0.0625f;
        CZoomM[1] = (4300.0f * 0.0625f) + (CZoomM[1] * rate);
        CenterM[1].x = (-50.0f * 0.0625f) + (CenterM[1].x * rate);
        CenterM[1].y = (-150.0f * 0.0625f) + (CenterM[1].y * rate);
        CenterM[1].z *= rate;
        CRotM[1].x = (-63.0f * 0.0625f) + (CRotM[1].x * rate);
        CRotM[1].y *= rate;
        CRotM[1].z *= rate;
    }
    anySnd = 0;
    cnt2[0] = 0;
    cnt2[1] = 0;
    freeSlot = -1;
    for (i = 0; i < 0xC; i++) {
        limit[i] = -2000.0f;
        lbl_1_bss_1120[i] = 2000.0f;
    }
    for (i = 0; i < 0x40; i++) {
        lbl_1_bss_9D1C[i].unk18 = lbl_1_bss_9D1C[i].x;
        lbl_1_bss_9D1C[i].unk1C = lbl_1_bss_9D1C[i].y;
        lbl_1_bss_9D1C[i].unk20 = lbl_1_bss_9D1C[i].z;
    }
    for (i = 0; i < 0x48; i++) {
        if (lbl_1_bss_977C[i].time != -1) {
            lbl_1_bss_977C[i].time++;
            if (lbl_1_bss_977C[i].time >= 0x39) {
                lbl_1_bss_977C[i].time = -1;
            }
        }
    }
    for (i = 0; i < 0x280; i++) {
        if (lbl_1_bss_1F7C[i].time != -1) {
            lbl_1_bss_1F7C[i].time++;
            if (lbl_1_bss_1F7C[i].time >= 0xC0) {
                lbl_1_bss_1F7C[i].time = -1;
            }
        }
    }
    for (i = 0; i < 0x40; i++) {
        M505Obj *o = &lbl_1_bss_9D1C[i];

        if (o->no >= 0 && o->x < -1200.0f) {
            if (o->kind == 1) {
                Hu3DModelAttrSet(obj->mdlId[o->unk36 + 0x12], 1);
                lbl_1_data_D0[o->unk36] = 0;
            } else if (o->unk36 == 0) {
                Hu3DModelAttrSet(obj->mdlId[0xC], 1);
            }
            o->no = -1;
        }
        if (o->no < 0) {
            if (freeSlot != -1) {
                selA = freeSlot;
            } else {
                selA = i;
            }
            freeSlot = selA;
        } else {
            o->no++;
            if (o->pic == 0 && o->kind == 0 && lbl_1_bss_2ED2C == 0x3EB) {
                anySnd = 1;
            }
            if (i == 0 && lbl_1_bss_2ED2C <= 0x3E9) {
                switch (o->no) {
                    case 0x21:
                        Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
                        if (lbl_1_bss_2ED50[0].count < 3) {
                            lbl_1_bss_2ED50[0].pan[lbl_1_bss_2ED50[0].count] = 0;
                            lbl_1_bss_2ED50[0].count++;
                        }
                        break;
                    case 0x3E:
                        Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
                        break;
                    case 0x80:
                        Hu3DModelAttrReset(obj->mdlId[2], 0x40000002);
                        break;
                    case 0x88:
                        if (lbl_1_bss_2ED50[1].count < 3) {
                            lbl_1_bss_2ED50[1].pan[lbl_1_bss_2ED50[1].count] = 0;
                            lbl_1_bss_2ED50[1].count++;
                        }
                        break;
                }
            }
            if (o->pic == 1 && o->unk30 >= 0) {
                if (o->kind == 0) {
                    if (o->unk30 / 16 == 0) {
                        o->unk10 = 15.0;
                    } else if (o->unk30 / 16 == 0xA) {
                        o->unk10 = o->unk10 - 14.0f;
                    } else if (o->unk30 / 16 == 0xD) {
                        o->unk10 = o->unk10 - 12.0f;
                    } else if (o->y < -250.0f) {
                        o->unk10 = 0.75 * o->unk10;
                    } else {
                        o->unk10 = o->unk10 - 2.0f;
                    }
                } else {
                    if (o->unk30 / 16 == 0) {
                        o->unk10 = 20.0;
                    } else if (o->unk30 / 16 == 0xD) {
                        o->unk10 = o->unk10 - 20.0f;
                    } else if (o->unk30 / 16 == 0xE) {
                        o->unk10 = o->unk10 - 15.0f;
                    } else if (o->y < -250.0f) {
                        o->unk10 = 0.75 * o->unk10;
                    } else if (o->unk30 / 16 == 0xF) {
                        o->unk10 = o->unk10 - 10.0f;
                    } else if (o->unk30 / 16 >= 0xA) {
                        o->unk10 = o->unk10 - 3.0f;
                    } else {
                        o->unk10 = o->unk10 - 2.0f;
                    }
                }
                if (o->unk30 / 16 == 9) {
                    o->unkC = o->unkC - 3.0f;
                }
            }
            if (lbl_1_bss_2ED2C <= 0x3EB || o->pic == 1) {
                if (o->unk24 == 0.0f) {
                    o->x += o->unkC;
                    o->z += o->unk14;
                } else if (o->no >= 0x3F) {
                    double fy = o->unk14 * HuSin(o->unk24);

                    o->x = (float)(o->x + ((o->unkC * HuCos(o->unk24)) - fy));
                    fy = o->unk14 * HuCos(o->unk24);
                    o->z = (float)(o->z + (0.75 * ((o->unkC * HuSin(o->unk24)) + fy)));
                    o->unk32 = 0x200;
                    if (o->no == 0x3F) {
                        Hu3DModelAttrReset(obj->mdlId[5], 1);
                    }
                    if (o->no >= 0x57) {
                        flag = 0;
                        if (o->unk24 <= 2.0f) {
                            if (o->unk24 >= -2.0f) {
                                flag = 1;
                            }
                        }
                        if (flag != 0) {
                            o->unk24 = 0.0f;
                        } else if (o->unk24 < 0.0f) {
                            o->unk24 = 2.0f + o->unk24;
                        } else {
                            o->unk24 = o->unk24 - 2.0f;
                        }
                    }
                }
                o->y += o->unk10;
                if (o->y < -250.0f) {
                    if (o->unk1C >= -250.0f) {
                        for (j = 0; j < 0x48; j++) {
                            if (lbl_1_bss_977C[j].time == -1) {
                                break;
                            }
                        }
                        if (j < 0x48) {
                            lbl_1_bss_977C[j].time = 0xB;
                            lbl_1_bss_977C[j].x = o->x;
                            lbl_1_bss_977C[j].z = o->z;
                            lbl_1_bss_977C[j].type = o->kind;
                        }
                        if (lbl_1_bss_2ED2C == 0x3E9) {
                            if (lbl_1_bss_2ED50[6].count < 3) {
                                lbl_1_bss_2ED50[6].x[lbl_1_bss_2ED50[6].count] = lbl_1_bss_977C[j].x;
                                lbl_1_bss_2ED50[6].pan[lbl_1_bss_2ED50[6].count] = 1;
                                lbl_1_bss_2ED50[6].count++;
                            }
                        } else {
                            selA = (o->kind == 0) ? 3 : 5;
                            if (lbl_1_bss_2ED50[selA].count < 3) {
                                lbl_1_bss_2ED50[selA].x[lbl_1_bss_2ED50[selA].count] = lbl_1_bss_977C[j].x;
                                lbl_1_bss_2ED50[selA].pan[lbl_1_bss_2ED50[selA].count] = 1;
                                lbl_1_bss_2ED50[selA].count++;
                            }
                        }
                    }
                }
                for (j = 0; j < 0x40; j++) {
                    M505Obj *p = &lbl_1_bss_9D1C[j];

                    if (i != j && p->no >= 0) {
                        s32 rowP = (s32)((600.0f + p->z) / 100.0f);
                        s32 rowO = (s32)((600.0f + o->z) / 100.0f);

                        if (!((s32)((s32)((o->kind == 1) + p->kind) < abs(rowO - rowP)) == 1)) {
                            float lead;
                            float dx;
                            float sumW;
                            s32 wP;
                            s32 wO;

                            if (i < j) {
                                lead = p->unkC;
                            } else {
                                lead = 0.0f;
                            }
                            dx = o->x - (p->x + lead);
                            wP = (p->kind == 0) ? 0x20 : 0x7D;
                            wO = (o->kind == 0) ? 0x20 : 0x7D;
                            sumW = (float)(wO + wP);
                            if (fabs(dx) < sumW) {
                                if (o->x < p->x) {
                                    float mid;
                                    float tmpA;

                                    if (p->kind == 1 && o->kind == 0) {
                                        o->unkC = p->unkC;
                                        o->unk37 = 1;
                                    } else if (p->kind == o->kind && o->unkC > p->unkC) {
                                        p->unkC = o->unkC;
                                        o->unkC = p->unkC;
                                    }
                                    if (i < j) {
                                        tmpA = p->unkC;
                                    } else {
                                        tmpA = 0.0f;
                                    }
                                    mid = (o->x + (p->x + tmpA)) * 0.5f;
                                    o->x = mid - (sumW * 0.5f);
                                    if (i < j) {
                                        tmpA = p->unkC;
                                    } else {
                                        tmpA = 0.0f;
                                    }
                                    p->x = (mid + (sumW * 0.5f)) - tmpA;
                                    if (p->unk37 == 1 && o->unk37 == 0) {
                                        double v32;

                                        o->unk37 = 1;
                                        if (o->kind == 0) {
                                            v32 = 658.2857142857143;
                                        } else {
                                            v32 = o->unk32;
                                        }
                                        o->unk32 = v32;
                                    }
                                } else {
                                    float mid;
                                    float tmpA;

                                    if (o->kind == 1 && p->kind == 0) {
                                        p->unkC = o->unkC;
                                        p->unk37 = 1;
                                    } else if (o->kind == p->kind && p->unkC > o->unkC) {
                                        p->unkC = o->unkC;
                                        o->unkC = p->unkC;
                                    }
                                    if (i < j) {
                                        tmpA = p->unkC;
                                    } else {
                                        tmpA = 0.0f;
                                    }
                                    mid = (o->x + (p->x + tmpA)) * 0.5f;
                                    if (i < j) {
                                        tmpA = p->unkC;
                                    } else {
                                        tmpA = 0.0f;
                                    }
                                    p->x = (mid - (sumW * 0.5f)) - tmpA;
                                    o->x = mid + (sumW * 0.5f);
                                    if (o->unk37 == 1) {
                                        selA = 1;
                                    } else {
                                        selA = p->unk37;
                                    }
                                    p->unk37 = selA;
                                }
                            }
                        }
                    }
                }
                if (o->pic == 0) {
                    if (o->unk18 >= (float)((o->kind * 0x32) - 0x15E) && o->x < (float)((o->kind * 0x32) - 0x15E) && o->unk37 == 0) {
                        o->unkC = (float)(o->unkC * 1.5);
                        o->unk37 = 1;
                    }
                }
                if (o->pic == 0 && o->x < -640.0f) {
                    o->pic = 1;
                    o->unk30 = -0x10;
                    if (lbl_1_bss_2ED2C == 0x3E9) {
                        o->unkC = (float)(o->unkC * 0.875);
                    }
                    if (o->unk36 >= 0) {
                        if (o->kind == 0) {
                            selB = 0xC;
                        } else {
                            selB = o->unk36 + 0x12;
                        }
                        if (o->pic == 1) {
                            Hu3DModelAttrReset(obj->mdlId[selB], 0x40000001);
                        } else {
                            Hu3DModelAttrSet(obj->mdlId[selB], 0x40000001);
                        }
                        Hu3DMotionSet(obj->mdlId[selB], obj->mtnId[o->kind + motBase[o->pic]]);
                        Hu3DMotionTimeSet(obj->mdlId[selB], (float)(o->unk30 / 16));
                        if (o->kind == 1) {
                            Hu3DMotionSpeedSet(obj->mdlId[selB], 0.75f);
                        }
                    }
                    if (o->kind == 0) {
                        if (lbl_1_bss_2ED50[7].count < 3) {
                            lbl_1_bss_2ED50[7].pan[lbl_1_bss_2ED50[7].count] = 0;
                            lbl_1_bss_2ED50[7].count++;
                        }
                    } else if (lbl_1_bss_2ED50[8].count < 3) {
                        lbl_1_bss_2ED50[8].pan[lbl_1_bss_2ED50[8].count] = 0;
                        lbl_1_bss_2ED50[8].count++;
                    }
                }
            }
            if (o->pic != 1 && (lbl_1_bss_2ED2C != 0x3E9 || (i == 0 && o->no >= 0x3F))) {
                s16 prevT;
                s32 step;
                float mult;

                prevT = o->unk30;
                if (o->unk37 == 1) {
                    step = (o->unk32 * 2) / 16;
                } else {
                    step = o->unk32 / 16;
                }
                o->unk30 += step;
                if (o->pic == 3) {
                    flag = 0;
                    if (o->pic == 3 && o->unk36 >= 0) {
                        flag = 1;
                    }
                    if (flag != 0) {
                        mult = 1.5f;
                    } else {
                        mult = 1.0f;
                    }
                    if (o->unk30 >= (s32)((float)(lbl_1_data_F0[0][o->pic] * 0x10) * mult)) {
                        o->pic = 2;
                        o->unk30 = 0x280;
                        lim = (lbl_1_data_78 == 4) ? 5 : 5;
                        o->unk32 = lim * ((rand8() / 2) + 0xC0);
                        if (o->unk36 >= 0) {
                            HU3DMODEL *mdlP;

                            if (o->kind == 0) {
                                selC = 0xC;
                            } else {
                                selC = o->unk36 + 0x12;
                            }
                            Hu3DMotionShiftSet(obj->mdlId[selC], obj->mtnId[o->kind + motBase[o->pic]], 40.0f, 15.0f, 0x40000001);
                            mdlP = &Hu3DData[obj->mdlId[selC]];
                            mdlP->motShiftWork.speed = 5.0 * (0.3 + (0.3 * rand8() * 0.00390625));
                        }
                    }
                }
                flag = 0;
                if (o->pic == 3 && o->unk36 >= 0) {
                    flag = 1;
                }
                if (flag != 0) {
                    mult = 1.5f;
                } else {
                    mult = 1.0f;
                }
                o->unk30 %= (s32)((float)(lbl_1_data_F0[0][o->pic] * 0x10) * mult);
                if (o->pic == 0) {
                    s32 curH;
                    s32 prevH;

                    if (o->kind == 0) {
                        curH = ((o->unk30 + 0xF0) / 16) / ((lbl_1_data_F0[0][o->pic] + 1) / 2);
                        prevH = ((prevT + 0xF0) / 16) / ((lbl_1_data_F0[0][o->pic] + 1) / 2);
                    } else {
                        HU3DMODEL *mdlP;

                        if (o->kind == 0) {
                            selC = 0xC;
                        } else {
                            selC = o->unk36 + 0x12;
                        }
                        mdlP = &Hu3DData[obj->mdlId[selC]];
                        curH = (s32)(1.65 + (2.0f * (Hu3DMotionTimeGet(obj->mdlId[selC]) / Hu3DMotionMaxTimeGet(obj->mdlId[selC]))));
                        prevH = (s32)(1.65 + (2.0f * ((mdlP->motWork.speed + Hu3DMotionTimeGet(obj->mdlId[selC])) / Hu3DMotionMaxTimeGet(obj->mdlId[selC]))));
                    }
                    curH = curH % 2;
                    prevH = prevH % 2;
                    if (curH != prevH && (lbl_1_bss_2ED2C > 0x3E9 || (i == 0 && o->z > -310.0f))) {
                        for (j = 0; j < 0x280; j++) {
                            if (lbl_1_bss_1F7C[j].time == -1) {
                                break;
                            }
                        }
                        if (j < 0x280) {
                            lbl_1_bss_1F7C[j].time = 0xB;
                            lbl_1_bss_1F7C[j].x = o->x + ((o->kind == 1) ? -0x28 : 0);
                            lbl_1_bss_1F7C[j].z = (o->z + (float)((rand8() * 0x10) / 255)) - 8.0f;
                            lbl_1_bss_1F7C[j].unk18 = 0.0f;
                            lbl_1_bss_1F7C[j].unk1C = 0.0f;
                            lbl_1_bss_1F7C[j].zOfs = 0.0f;
                            lbl_1_bss_1F7C[j].scaleZ = 1.0f;
                            lbl_1_bss_1F7C[j].scaleX = 1.0f;
                            lbl_1_bss_1F7C[j].rotA = o->unk24;
                            lbl_1_bss_1F7C[j].type = o->kind;
                            lbl_1_bss_1F7C[j].side = 1 - prevH;
                            if (lbl_1_bss_1F7C[j].side > 1U) {
                                selA = 1;
                            } else {
                                selA = lbl_1_bss_1F7C[j].side;
                            }
                            lbl_1_bss_1F7C[j].side = selA;
                        }
                        if (lbl_1_bss_2ED2C == 0x3E9) {
                            if (lbl_1_bss_2ED50[9].count < 3) {
                                lbl_1_bss_2ED50[9].x[lbl_1_bss_2ED50[9].count] = o->x;
                                lbl_1_bss_2ED50[9].pan[lbl_1_bss_2ED50[9].count] = 1;
                                lbl_1_bss_2ED50[9].count++;
                            }
                        } else if (o->kind == 1 && lbl_1_bss_2ED50[4].count < 3) {
                            lbl_1_bss_2ED50[4].x[lbl_1_bss_2ED50[4].count] = o->x;
                            lbl_1_bss_2ED50[4].pan[lbl_1_bss_2ED50[4].count] = 1;
                            lbl_1_bss_2ED50[4].count++;
                        }
                    }
                }
            } else {
                o->unk30 += ((o->unk30 / 16) < (lbl_1_data_F0[0][o->pic] - 1)) * 0x10;
            }
            if (o->kind == 1) {
                s32 ph;
                s32 av;

                ph = (o->no + o->unk2D) % 80;
                if (ph < 0x14) {
                    av = 0xFE - (ph * 6);
                } else if (ph < 0x28) {
                    av = 0x86;
                } else if (ph < 0x3C) {
                    av = ((ph - 0x28) * 6) + 0x86;
                } else {
                    av = 0xFE;
                }
                o->alpha = av;
            }
            cnt2[o->kind] += 1;
            for (j = (s32)((600.0f + o->z) / 100.0f) - (o->kind == 1); j <= (s32)((s32)((600.0f + o->z) / 100.0f) + (o->kind == 1)); j++) {
                if (j >= 0 && j < 0xC) {
                    if (o->kind == 0) {
                        lim = 0x32;
                    } else {
                        lim = 0xC8;
                    }
                    if (limit[j] < o->x + (float)lim) {
                        if (o->kind == 0) {
                            lim = 0x32;
                        } else {
                            lim = 0xC8;
                        }
                        limit[j] = o->x + (float)lim;
                    }
                }
                if (j >= 0 && j < 0xC) {
                    if (o->kind == 0) {
                        lim = 0x32;
                    } else {
                        lim = 0xC8;
                    }
                    if (lbl_1_bss_1120[j] > o->x + (float)lim && o->x > -640.0f) {
                        if (o->kind == 0) {
                            lim = 0x32;
                        } else {
                            lim = 0xC8;
                        }
                        lbl_1_bss_1120[j] = o->x + (float)lim;
                    }
                }
            }
            if (o->unk36 >= 0) {
                if (o->kind == 0) {
                    selD = 0xC;
                } else {
                    selD = o->unk36 + 0x12;
                }
                if (o->kind == 0) {
                    if (o->pic == 1) {
                        Hu3DModelAttrReset(obj->mdlId[selD], 0x40000001);
                    } else {
                        Hu3DModelAttrSet(obj->mdlId[selD], 0x40000001);
                    }
                    Hu3DMotionSet(obj->mdlId[selD], obj->mtnId[o->kind + motBase[o->pic]]);
                    Hu3DMotionTimeSet(obj->mdlId[selD], (float)(o->unk30 / 16));
                }
                Hu3DModelAttrReset(obj->mdlId[selD], 1);
                Hu3DModelPosSet(obj->mdlId[selD], o->x, o->y, o->z);
                Hu3DModelLayerSet(obj->mdlId[selD], 1);
                Hu3DModelCameraSet(obj->mdlId[selD], 2);
                if (o->pic >= 2U) {
                    float yAng;

                    flag = 0;
                    if (o->pic == 3 && (((float)o->unk30 / 3.0f) * 0.0625f) < 30.0f) {
                        flag = 1;
                    }
                    if (flag != 0) {
                        yAng = -90.0f + (3.0f * (((float)o->unk30 / 3.0f) * 0.0625f));
                    } else {
                        yAng = 0.0f;
                    }
                    Hu3DModelRotSet(obj->mdlId[selD], 0.0f, yAng, 0.0f);
                } else {
                    Hu3DModelRotSet(obj->mdlId[selD], 0.0f, 270.0f - o->unk24, 0.0f);
                }
            }
        }
    }
    if (freeSlot != -1 && lbl_1_bss_2ED2C == 0x3EB) {
        s32 tbl7F8[10][2] = { { 10, 30 }, { 20, 40 }, { 20, 40 }, { 40, 60 }, { 50, 70 }, { 70, 99 }, { 90, 99 }, { 90, 90 }, { 70, 80 }, { 99, 99 } };
        s32 tbl848[10][2] = { { 0, 0 }, { 0, 0 }, { 0, 3 }, { 1, 2 }, { 0, 1 }, { 0, 2 }, { 4, 6 }, { 6, 8 }, { 8, 8 }, { 8, 8 } };
        s32 rr;
        s32 kindSel;
        s32 slot;
        s32 timer;
        s32 rowA;
        s32 rowB;
        s32 vSlot;
        s32 doSpawn;
        s32 rnd;

        rr = rand8();
        kindSel = (rr % 5) == 4;
        slot = kindSel + (rand8() % (0xC - (kindSel * 2)));
        timer = 0x1E - (lbl_1_data_7C / 60);
        lbl_1_data_12C[0] -= lbl_1_data_12C[0] > 0;
        lbl_1_data_12C[1] -= lbl_1_data_12C[1] > 0;
        if (timer < 0) {
            timer = 0;
        } else if (timer > 0x1D) {
            timer = 0x1D;
        }
        rowA = (timer - 1) / 3;
        rowB = timer / 3;
        vSlot = 0;
        if (kindSel == 1) {
            for (vSlot = 0; vSlot < 8; vSlot++) {
                if (lbl_1_data_D0[vSlot] == 0) {
                    break;
                }
            }
        }
        if (kindSel == 0 || vSlot < 8) {
            double spd;

            if (kindSel == 0) {
                spd = -350.0;
            } else {
                spd = -500.0;
            }
            if (((double)((kindSel * 0x15E) + 0x4B0) + (((double)lbl_1_data_7C * spd) / 60.0)) < -640.0) {
                doSpawn = 0;
                if (kindSel == 0 && lbl_1_data_12C[0] == 0 && tbl7F8[rowB][1] > 0) {
                    if (tbl7F8[rowB][1] - tbl7F8[rowB][0] == 0) {
                        rnd = 0;
                    } else {
                        rnd = rand8() % (tbl7F8[rowB][1] - tbl7F8[rowB][0]);
                    }
                    if (!(cnt2[0] > tbl7F8[rowB][0] + ((rnd << 6) / 100))) {
                        doSpawn = 1;
                    }
                }
                if (doSpawn == 0 && kindSel == 1 && lbl_1_data_12C[1] == 0 && tbl848[rowA][1] > 0) {
                    if (tbl848[rowA][1] - tbl848[rowA][0] == 0) {
                        rnd = 0;
                    } else {
                        rnd = rand8() % (tbl848[rowA][1] - tbl848[rowA][0]);
                    }
                    if (cnt2[1] < tbl848[rowA][0] + rnd) {
                        doSpawn = 1;
                    }
                }
                if (doSpawn != 0) {
                    s32 w;

                    doSpawn = 0;
                    w = (kindSel == 0) ? 0x32 : 0xC8;
                    if (110.0f + limit[slot] <= (float)((kindSel * 0x15E) + w + 0x4B0)) {
                        if (kindSel != 0) {
                            s32 okA = 1;
                            s32 okB = 1;

                            if (slot - 1 >= 0) {
                                w = (kindSel == 0) ? 0x32 : 0xC8;
                                okA = (110.0f + limit[slot - 1] <= (float)(((kindSel * 0x15E) + 0x4B0) - w));
                            }
                            if (slot + 1 < 0xC) {
                                w = (kindSel == 0) ? 0x32 : 0xC8;
                                okB = (110.0f + limit[slot + 1] <= (float)(((kindSel * 0x15E) + 0x4B0) - w));
                            }
                            if (okA != 0 && okB != 0) {
                                doSpawn = 1;
                            }
                        } else {
                            doSpawn = 1;
                        }
                    }
                    if (doSpawn != 0) {
                        M505Obj *o = &lbl_1_bss_9D1C[freeSlot];
                        double spdX;

                        o->no = 0;
                        o->unk2D = rand8();
                        o->kind = kindSel;
                        o->x = (kindSel * 0x15E) + ((rand8() * 0x24) / 255) + 0x4B0;
                        o->y = 0.0f;
                        o->z = (slot * 0x64) - 0x226;
                        if (kindSel == 0) {
                            spdX = (-400.0 + (200.0 * (((double)rand8() / 255.0) - 0.75))) / 60.0;
                        } else {
                            spdX = (-600.0 + (200.0 * (((double)rand8() / 255.0) - 0.5))) / 60.0;
                        }
                        o->unkC = spdX;
                        o->unk10 = 0.0f;
                        o->unk14 = 0.0f;
                        o->unk18 = o->x;
                        o->unk20 = o->z;
                        o->pic = 0;
                        o->unk30 = 0x100;
                        if (kindSel == 0) {
                            o->unk32 = 256.0f * (2.0f * ((60.0f * -o->unkC) / 350.0f));
                        } else {
                            o->unk32 = 256.0 * ((1.25 * (60.0f * -o->unkC)) / 500.0);
                        }
                        o->unk32 &= 0xFFF0;
                        if (o->kind == 0) {
                            selE = -1;
                        } else {
                            selE = vSlot;
                        }
                        o->unk36 = selE;
                        if (o->kind == 1) {
                            lbl_1_data_D0[vSlot] = freeSlot + 0x2710;
                        }
                        o->unk37 = 0;
                        o->alpha = 0xFF;
                        if (kindSel == 0) {
                            selE = (rand8() % 3) + 1;
                        } else {
                            selE = (rand8() % 5) + 5;
                        }
                        lbl_1_data_12C[kindSel] = selE;
                        if (o->unk36 >= 0) {
                            if (o->kind == 0) {
                                selF = 0xC;
                            } else {
                                selF = o->unk36 + 0x12;
                            }
                            if (o->pic == 1) {
                                Hu3DModelAttrReset(obj->mdlId[selF], 0x40000001);
                            } else {
                                Hu3DModelAttrSet(obj->mdlId[selF], 0x40000001);
                            }
                            Hu3DMotionSet(obj->mdlId[selF], obj->mtnId[o->kind + motBase[o->pic]]);
                            Hu3DMotionTimeSet(obj->mdlId[selF], (float)(o->unk30 / 16));
                            Hu3DMotionSpeedSet(obj->mdlId[selF], (float)o->unk32 * 0.00390625f);
                        }
                    }
                }
            }
        }
    }
    if (anySnd != 0 && lbl_1_data_88 == -1) {
        lbl_1_data_88 = HuAudFXPlay(0x662);
        return;
    }
    if (anySnd == 0 && lbl_1_data_88 != -1) {
        HuAudFXStop(lbl_1_data_88);
    }
}

// NONMATCHING: register allocation of the loop locals differs (declaration order not fully recovered)
void fn_1_B694(HU3DMODEL *modelP, Mtx *mtx)
{
    s32 w;
    s32 i;
    HU3DMODEL *camModelP;
    s32 x;
    Vec pos;
    s32 h;
    s32 cw;
    s32 ch;
    float yOfs;
    GXColor colorCopy = { 0x40, 0x40, 0x40, 0x40 };
    Vec pos2d;
    s32 y;
    void *bufP;

    if (!WipeCheckEnd()) {
    if (lbl_1_data_119 == 2) {
        fn_1_BD58(modelP, mtx);
        return;
    }
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    GXPixModeSync();
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    for (i = 0; i < ((lbl_1_data_119 == 4) ? 1 : 4); i++) {
        if (lbl_1_data_111[i] != -1 && lbl_1_data_111[i] < ((i == 0) ? 4 : 1)) {
            if ((lbl_1_data_119 == 0) ? 1 : ((lbl_1_data_119 == 1) ? i == 1 : 0)) {
                s32 useOwn;

                camModelP = &Hu3DData[lbl_1_bss_2ED34->mdlId[i + 0xD]];
                useOwn = 1;
                if (i == 1 && lbl_1_data_119 != 1) {
                    useOwn = 0;
                }
                if (useOwn != 0) {
                    bufP = (u8 *)lbl_1_bss_11AC[i][lbl_1_data_111[i]] + lbl_1_data_115[i] * lbl_1_bss_11EC[i];
                } else {
                    bufP = lbl_1_bss_119C[i];
                }
                w = (i == 0) ? 0x20 : (i == 1) ? 0x28 : (i == 2) ? 0x14 : 0xC;
                h = (i == 0) ? 0x1C : (i == 1) ? 0x22 : (i == 2) ? 0x14 : 0xC;
                cw = (i == 0) ? 0x38 : (i == 1) ? 0x50 : (i == 2) ? 0x28 : 0x18;
                ch = (i == 0) ? 0x3C : (i == 1) ? 0x44 : (i == 2) ? 0x28 : 0x18;
                pos.x = camModelP->pos.x;
                if (i == 0) {
                    yOfs = 55.0f;
                } else {
                    yOfs = (i == 1) ? -90.0f : 0.0f;
                }
                pos.y = camModelP->pos.y + yOfs;
                pos.z = camModelP->pos.z;
                Hu3D3Dto2D(&pos, 1, &pos2d);
#ifdef TARGET_PC
                pos2d.x = PortWsEfbX(pos2d.x);
#else
                pos2d.x = 320.0f + (640.0f * ((pos2d.x - 288.0f) / 576.0f));
#endif
                pos2d.y = 240.0f + (480.0f * ((pos2d.y - 240.0f) / 480.0f));
                x = (s32)(pos2d.x - w);
                y = (s32)(pos2d.y - h);
                x = ((x + 1) / 2) * 2;
                y = ((y + 1) / 2) * 2;
                GXSetTexCopySrc(x, y, cw, ch);
                GXSetTexCopyDst(cw, ch, GX_TF_RGB5A3, GX_FALSE);
                GXSetCopyClear(colorCopy, 0xFFFFFF);
#if defined(TARGET_PC) && !M505_GPUKEY
                if (i < 2) { /* only kinds 0 and 1 are post-processed by fn_1_4FB4 (the small ones are not read back) */
                    port_gx_cpu_copy(bufP, lbl_1_bss_11EC[i]); /* PORT (readback1): fn_1_4FB4 reads these texels on the CPU */
                }
#endif
                GXCopyTex(bufP, GX_TRUE);
                DCFlushRange(bufP, lbl_1_bss_11EC[i]);
                GXPixModeSync();
            }
        }
    }
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
    {
        GXColor colorEnd = { 0, 0, 0, 0 };

        GXSetCopyClear(colorEnd, 0xFFFFFF);
    }
    }
}

void fn_1_BD58(HU3DMODEL *modelP, Mtx *mtx)
{
    GXColor colorCopy = { 0x40, 0x40, 0x40, 0x40 };
    s32 i;
    HU3DMODEL *camModelP;
    void *bufP;
    Vec pos2d;
    s32 x;
    s32 y;

    GXPixModeSync();
    for (i = 0; i < 1; i++) {
        if (lbl_1_data_111[i] != -1 && lbl_1_data_111[i] < 4) {
            camModelP = &Hu3DData[lbl_1_bss_2ED34->mdlId[i + 0xD]];
            {
            Vec pos = { 0.0f, 55.0f, 0.0f };

            bufP = (u8 *)lbl_1_bss_1158[i][lbl_1_data_111[i]] + lbl_1_bss_1198 * lbl_1_data_115[i];
            pos.x += camModelP->pos.x;
            pos.y += camModelP->pos.y;
            pos.z += camModelP->pos.z;
            Hu3D3Dto2D(&pos, 1, &pos2d);
#ifdef TARGET_PC
            pos2d.x = PortWsEfbX(pos2d.x);
#else
            pos2d.x = 320.0f + (640.0f * ((pos2d.x - 288.0f) / 576.0f));
#endif
            pos2d.y = 240.0f + (480.0f * ((pos2d.y - 240.0f) / 480.0f));
            x = (s32)(pos2d.x - 26.0f);
            y = (s32)(pos2d.y - 22.0f);
            x = ((x + 1) / 2) * 2;
            y = ((y + 1) / 2) * 2;
            GXSetTexCopySrc(x, y, 0x34, 0x2C);
            GXSetTexCopyDst(0x1A, 0x16, GX_TF_I8, GX_TRUE);
            GXSetCopyClear(colorCopy, 0xFFFFFF);
            GXCopyTex(bufP, GX_TRUE);
            DCFlushRange(bufP, lbl_1_bss_11EC[i]);
            GXPixModeSync();
            }
        }
    }
    {
        GXColor colorEnd = { 0, 0, 0, 0 };

        GXSetCopyClear(colorEnd, 0xFFFFFF);
    }
}

// NONMATCHING: original has more register locals (parameters spilled to stack) and a 0x20-byte larger frame
void fn_1_C0BC(HU3DMODEL *modelP, Mtx *mtx)
{
    Vec dir[4] = { { -1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f }, { -1.0f, -1.0f, 0.0f } };
    HU3DCAMERA *cameraP;
    Mtx lookMtx;
    Mtx invMtx;
    Vec dirWorld[4];
    s32 pass;
    s32 i;
    s32 texIdx;
    Mtx mtxA;
    Mtx mtxB;
    float size;
    u8 alpha;
    s32 side;
    s32 corner;
    u8 colr;
    s32 shift;
    s32 sel;
    HU3DMODEL *camModelP;
    float scale;

    for (i = 0; i < 16; i++) {
        if ((modelP->cameraBit & (1 << i)) != 0) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    C_MTXLookAt(lookMtx, &cameraP->pos, &cameraP->up, &cameraP->target);
    PSMTXTranspose(lookMtx, invMtx);
    PSMTXMultVecArray(invMtx, dir, dirWorld, 4);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_AND, GX_GEQUAL, 0x80);
    GXSetZCompLoc(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASA, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    for (pass = 0; pass < 2; pass++) {
        HuSprTexLoad(espanim[esprite[lbl_1_data_0[(pass == 0) ? 0 : 1]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        for (i = 0; i < 0x280; i++) {
            Vec corners[4][4] = {
                { { -1.0f, 0.0f, 2.0f }, { 1.0f, 0.0f, 2.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } },
                { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, -2.0f }, { -1.0f, 0.0f, -2.0f } },
                { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
                { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
            };
            float uv[2][4] = { { 0.5f, 0.0f, 1.0f, 0.5f }, { 0.0f, 0.5f, 0.5f, 1.0f } };
            float size = 20.0f;
            float yv = -3.0f;
            Vec pos = { 0.0f, 55.0f, 0.0f };

            if (lbl_1_bss_1F7C[i].time >= 0 && (pass != 0 || lbl_1_bss_1F7C[i].type < 2U) && (pass != 1 || lbl_1_bss_1F7C[i].type >= 2U)) {
                pos.x = lbl_1_bss_1F7C[i].x;
                pos.y = yv;
                pos.z = lbl_1_bss_1F7C[i].z;
                size = (lbl_1_bss_1F7C[i].type != 1) ? 0x14 : 0x41;
                alpha = 0xFF - ((lbl_1_bss_1F7C[i].time * 0xFF) / 192);
                colr = 0;
                side = lbl_1_bss_1F7C[i].side;
                corner = side;
                if (lbl_1_bss_1F7C[i].rotA != 0.0f || lbl_1_bss_1F7C[i].type >= 2U) {
                    Vec axis = { 0.0f, 1.0f, 0.0f };

                    PSMTXScale(mtxA, lbl_1_bss_1F7C[i].scaleX, 1.0f, lbl_1_bss_1F7C[i].scaleZ);
                    PSMTXTrans(mtxB, -lbl_1_bss_1F7C[i].unk1C, 0.0f, -lbl_1_bss_1F7C[i].unk18);
                    PSMTXConcat(mtxB, mtxA, mtxA);
                    PSMTXTrans(mtxB, 0.0f, 0.0f, -lbl_1_bss_1F7C[i].zOfs * (float)((corner * 2) - 1));
                    PSMTXConcat(mtxB, mtxA, mtxA);
                    PSMTXRotAxisRad(mtxB, &axis, 0.017453292f * lbl_1_bss_1F7C[i].rotA);
                    PSMTXConcat(mtxB, mtxA, mtxA);
                    PSMTXRotAxisRad(mtxB, &axis, 0.017453292f * (-lbl_1_bss_1F7C[i].rotB * (float)((corner * 2) - 1)));
                    PSMTXConcat(mtxB, mtxA, mtxA);
                    PSMTXMultVecArray(mtxA, corners[side], corners[side + 2], 4);
                    side += 2;
                }
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(pos.x + (size * corners[side][0].x), yv, pos.z - (size * corners[side][0].z));
                GXColor4u8(colr, colr, 0, alpha);
                GXTexCoord2f32(uv[corner][0], uv[corner][1]);
                GXPosition3f32(pos.x + (size * corners[side][1].x), yv, pos.z - (size * corners[side][1].z));
                GXColor4u8(colr, colr, 0, alpha);
                GXTexCoord2f32(uv[corner][2], uv[corner][1]);
                GXPosition3f32(pos.x + (size * corners[side][2].x), yv, pos.z - (size * corners[side][2].z));
                GXColor4u8(colr, colr, 0, alpha);
                GXTexCoord2f32(uv[corner][2], uv[corner][3]);
                GXPosition3f32(pos.x + (size * corners[side][3].x), yv, pos.z - (size * corners[side][3].z));
                GXColor4u8(colr, colr, 0, alpha);
                GXTexCoord2f32(uv[corner][0], uv[corner][3]);
            }
        }
        GXPixModeSync();
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 1, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    for (i = 0; i < 0x40; i++) {
#ifdef TARGET_PC /* 64 pieces, but far fewer models */
        camModelP = (i + 0xD < lbl_1_bss_2ED34->mdlcnt) ? &Hu3DData[lbl_1_bss_2ED34->mdlId[i + 0xD]] : &Hu3DData[0];
#else
        camModelP = &Hu3DData[lbl_1_bss_2ED34->mdlId[i + 0xD]];
#endif
        scale = 26.0f * lbl_1_bss_1154;
        {
        float yv2 = -3.0f;
        u8 colA = 0x7F;
        Vec base = { 0.0f, 55.0f, 0.0f };

        base.x += lbl_1_bss_9D1C[i].x;
        base.z += lbl_1_bss_9D1C[i].z;
        if (lbl_1_bss_9D1C[i].no >= 0 && lbl_1_bss_9D1C[i].unk36 < 0) {
            texIdx = lbl_1_bss_9D1C[i].unk30 / 16;
            sel = 1;
            if (lbl_1_bss_9D1C[i].pic == 2 && lbl_1_data_119 != 3) {
                sel = 0;
            }
            if (sel != 0) {
                shift = texIdx;
            } else {
                sel = 0;
                if (lbl_1_data_119 == 2 && lbl_1_data_111[0] == 2) {
                    sel = 1;
                }
                if (sel != 0) {
                    shift = (lbl_1_data_115[0] > texIdx) ? texIdx : lbl_1_data_115[0];
                } else {
                    shift = 0;
                }
            }
            GXInitTexObj(&lbl_1_bss_918[i], (u8 *)lbl_1_bss_1158[lbl_1_bss_9D1C[i].kind][lbl_1_bss_9D1C[i].pic] + (lbl_1_bss_1198 * shift), 0x1A, 0x16, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&lbl_1_bss_918[i], GX_TEXMAP0);
            GXSetAlphaCompare(GX_GEQUAL, (u8)(s32)((12.5f * (float)lbl_1_bss_9D1C[i].alpha) / 255.0f), GX_AOP_AND, GX_ALWAYS, 0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(base.x + (dir[0].x * scale), yv2, base.z - (dir[0].y * scale));
            GXColor4u8(0x3C, 0x5A, 0x96, colA);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(base.x + (dir[1].x * scale), yv2, base.z - (dir[1].y * scale));
            GXColor4u8(0x3C, 0x5A, 0x96, colA);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(base.x + (dir[2].x * scale), yv2, base.z - (dir[2].y * scale));
            GXColor4u8(0x3C, 0x5A, 0x96, colA);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(base.x + (dir[3].x * scale), yv2, base.z - (dir[3].y * scale));
            GXColor4u8(0x3C, 0x5A, 0x96, colA);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPixModeSync();
        }
        }
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 0xC0, GX_AOP_AND, GX_GEQUAL, 0xC0);
    GXSetZCompLoc(GX_FALSE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    for (i = 0; i < 0x40; i++) {
        camModelP = &Hu3DData[lbl_1_bss_2ED34->mdlId[0xD]];
        {
        Vec base = { 0.0f, 0.0f, 0.0f };

        if (lbl_1_bss_9D1C[i].no >= 0 && lbl_1_bss_9D1C[i].unk36 < 0 && lbl_1_bss_9D1C[i].alpha >= 0xFF) {
            base.x = lbl_1_bss_9D1C[i].x;
            base.y = 55.0f + lbl_1_bss_9D1C[i].y;
            base.z = lbl_1_bss_9D1C[i].z;
            GXInitTexObj(&lbl_1_bss_918[i], (u8 *)lbl_1_bss_11AC[lbl_1_bss_9D1C[i].kind][lbl_1_bss_9D1C[i].pic] + ((lbl_1_bss_9D1C[i].unk30 / 16) * lbl_1_bss_11EC[lbl_1_bss_9D1C[i].kind]), 0x38, 0x3C, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&lbl_1_bss_918[i], GX_TEXMAP0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(base.x + (32.0f * dirWorld[0].x * lbl_1_bss_1154), base.y + (28.0f * dirWorld[0].y * lbl_1_bss_1150), base.z + (28.0f * dirWorld[0].z * lbl_1_bss_1150));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(base.x + (24.0f * dirWorld[1].x * lbl_1_bss_1154), base.y + (28.0f * dirWorld[1].y * lbl_1_bss_1150), base.z + (28.0f * dirWorld[1].z * lbl_1_bss_1150));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(base.x + (24.0f * dirWorld[2].x * lbl_1_bss_1154), base.y + (32.0f * dirWorld[2].y * lbl_1_bss_1150), base.z + (32.0f * dirWorld[2].z * lbl_1_bss_1150));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(base.x + (32.0f * dirWorld[3].x * lbl_1_bss_1154), base.y + (32.0f * dirWorld[3].y * lbl_1_bss_1150), base.z + (32.0f * dirWorld[3].z * lbl_1_bss_1150));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPixModeSync();
        }
        }
    }
    GXSetZCompLoc(GX_TRUE);
}

// NONMATCHING: frame is 0x30 bytes larger than the original; local layout not recovered
void fn_1_D9E0(HU3DMODEL *modelP, Mtx *mtx)
{
    s32 head = -1;
    s32 link[0x48][2];
    Mtx lookMtx;
    Mtx invMtx;
    Vec dir[4] = { { -1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f }, { -1.0f, -1.0f, 0.0f } };
    Vec dirWorld[4];
    HU3DCAMERA *cameraP;
    s32 sizeA;
    s32 cur;
    s32 i;
    s32 sizeB;
    s32 offsX;
    s32 offsY;
    float size;
    s32 sizeC;
    s32 sizeD;
    s32 texW;
    s32 texH;
    u8 alpha;

    for (i = 0; i < 16; i++) {
        if ((modelP->cameraBit & (1 << i)) != 0) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    C_MTXLookAt(lookMtx, &cameraP->pos, &cameraP->up, &cameraP->target);
    PSMTXTranspose(lookMtx, invMtx);
    PSMTXMultVecArray(invMtx, dir, dirWorld, 4);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    // sort the dust puffs by depth (doubly linked list: link[i][0] = next, link[i][1] = previous)
    for (i = 0; i < 0x48; i++) {
        if (lbl_1_bss_977C[i].time >= 0) {
            cur = head;
            while (1) {
                if (cur > -1 && lbl_1_bss_977C[i].z < lbl_1_bss_977C[cur].z) {
                    link[i][0] = cur;
                    link[i][1] = link[cur][1];
                    if (link[i][0] != -1) {
                        link[link[i][0]][1] = i;
                    }
                    if (link[i][1] != -1) {
                        link[link[i][1]][0] = i;
                    }
                    if (link[i][1] == -1) {
                        head = i;
                    }
                    break;
                } else if (head == -1 || link[cur][0] == -1) {
                    link[i][0] = -1;
                    link[i][1] = cur;
                    if (link[i][1] != -1) {
                        link[link[i][1]][0] = i;
                    }
                    if (link[i][1] == -1) {
                        head = i;
                    }
                    break;
                } else {
                    cur = link[cur][0];
                }
            }
        }
    }
    cur = head;
    while (cur != -1) {
        Vec pos = { 0.0f, 0.0f, 0.0f };

        if (lbl_1_bss_977C[cur].time >= 0) {
            pos.x = lbl_1_bss_977C[cur].x;
            pos.y = (-90.0f + lbl_1_bss_977C[cur].y) - 200.0f;
            pos.z = lbl_1_bss_977C[cur].z;
            size = (lbl_1_bss_977C[cur].type == 0) ? 1.0 : ((lbl_1_bss_977C[cur].type == 1) ? 2.5 : 2.0);
            offsX = (lbl_1_bss_977C[cur].type == 0) ? 0 : ((lbl_1_bss_977C[cur].type == 1) ? 0 : 0);
            pos.z += (float)offsX;
            if (lbl_1_bss_977C[cur].type == 0) {
                offsY = 0xC8;
            } else {
                offsY = (lbl_1_bss_977C[cur].type == 1) ? 0x136 : 0x122;
            }
            pos.y += (float)offsY;
            GXInitTexObj(&lbl_1_bss_18[cur], (u8 *)lbl_1_bss_11AC[1][0] + (lbl_1_bss_11EC[1] * lbl_1_bss_977C[cur].time), 0x50, 0x44, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&lbl_1_bss_18[cur], GX_TEXMAP0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(pos.x + (size * (40.0f * dirWorld[0].x * lbl_1_bss_1154)), pos.y + (size * (34.0f * dirWorld[0].y * lbl_1_bss_1150)), pos.z + (size * (34.0f * dirWorld[0].z * lbl_1_bss_1150)));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(pos.x + (size * (40.0f * dirWorld[1].x * lbl_1_bss_1154)), pos.y + (size * (34.0f * dirWorld[1].y * lbl_1_bss_1150)), pos.z + (size * (34.0f * dirWorld[1].z * lbl_1_bss_1150)));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(pos.x + (size * (40.0f * dirWorld[2].x * lbl_1_bss_1154)), pos.y + (size * (34.0f * dirWorld[2].y * lbl_1_bss_1150)), pos.z + (size * (34.0f * dirWorld[2].z * lbl_1_bss_1150)));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(pos.x + (size * (40.0f * dirWorld[3].x * lbl_1_bss_1154)), pos.y + (size * (34.0f * dirWorld[3].y * lbl_1_bss_1150)), pos.z + (size * (34.0f * dirWorld[3].z * lbl_1_bss_1150)));
            GXColor4u8(0xFF, 0xFF, 0xFF, 0);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPixModeSync();
            // ORIGINAL BUG: the list is only advanced when the slot is in use (always true for listed slots)
            cur = link[cur][0];
        }
    }
    if (lbl_1_bss_2ED2C != 0x3E8 && lbl_1_data_119 != 1 && (lbl_1_data_119 != 0 || lbl_1_data_111[3] > 0)) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZCompLoc(GX_TRUE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        for (i = 0; i < 0x60; i++) {
            Vec pos = { 0.0f, 0.0f, 0.0f };

            float scale = 1.0f;
            if (lbl_1_bss_11FC[i].time >= 0 && lbl_1_bss_11FC[i].flag < 0) {
                pos.x = lbl_1_bss_11FC[i].x;
                pos.y = lbl_1_bss_11FC[i].y;
                pos.z = lbl_1_bss_11FC[i].z;
                texW = (lbl_1_bss_11FC[i].type == 0) ? 0x28 : 0x18;
                texH = (lbl_1_bss_11FC[i].type == 0) ? 0x28 : 0x18;
                sizeA = (lbl_1_bss_11FC[i].type == 0) ? 0x14 : 0xC;
                sizeB = (lbl_1_bss_11FC[i].type == 0) ? 0x14 : 0xC;
                sizeC = (lbl_1_bss_11FC[i].type == 0) ? 0x14 : 0xC;
                sizeD = (lbl_1_bss_11FC[i].type == 0) ? 0x14 : 0xC;
                alpha = lbl_1_bss_11FC[i].alpha;
                GXInitTexObj(&lbl_1_bss_18[i], (u8 *)lbl_1_bss_11AC[lbl_1_bss_11FC[i].type + 2][0] + (lbl_1_bss_11FC[i].frame * lbl_1_bss_11EC[lbl_1_bss_11FC[i].type + 2]), texW, texH, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
                GXLoadTexObj(&lbl_1_bss_18[i], GX_TEXMAP0);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(pos.x + (scale * (lbl_1_bss_1154 * (dirWorld[0].x * sizeA))), pos.y + (scale * (lbl_1_bss_1150 * (dirWorld[0].y * sizeC))), pos.z + (scale * (lbl_1_bss_1150 * (dirWorld[0].z * sizeC))));
                GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(pos.x + (scale * (lbl_1_bss_1154 * (dirWorld[1].x * sizeB))), pos.y + (scale * (lbl_1_bss_1150 * (dirWorld[1].y * sizeC))), pos.z + (scale * (lbl_1_bss_1150 * (dirWorld[1].z * sizeC))));
                GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(pos.x + (scale * (lbl_1_bss_1154 * (dirWorld[2].x * sizeB))), pos.y + (scale * (lbl_1_bss_1150 * (dirWorld[2].y * sizeD))), pos.z + (scale * (lbl_1_bss_1150 * (dirWorld[2].z * sizeD))));
                GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(pos.x + (scale * (lbl_1_bss_1154 * (dirWorld[3].x * sizeA))), pos.y + (scale * (lbl_1_bss_1150 * (dirWorld[3].y * sizeD))), pos.z + (scale * (lbl_1_bss_1150 * (dirWorld[3].z * sizeD))));
                GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                GXTexCoord2f32(0.0f, 1.0f);
                GXPixModeSync();
            }
        }
    }
    GXSetZCompLoc(GX_TRUE);
}

// NONMATCHING: original saves one more GPR; a local is missing and the ternary/pan temporaries differ
void fn_1_EF6C(OMOBJ *obj)
{
    M505Player *players[4];
    s32 pan;
    s32 alive;
    s32 sePlay;
    s32 i;
    s32 handle;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_2ED38[i]->data;
    }
    for (i = 0; i < 11; i++) {
        s32 seTbl[11] = { 0x660, 0x661, 0x662, 0x663, 0x664, 0x665, 0x663, 0x667, 0x668, 0x669, 0x66A };

        if (lbl_1_bss_2ED50[i].count > 3) {
            lbl_1_bss_2ED50[i].count = 3;
        }
        if (lbl_1_bss_2ED50[i].count > 0) {
            if (seTbl[i] != -1) {
                handle = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_2ED50[i].handle = handle;
                if (lbl_1_bss_2ED50[i].pan[lbl_1_bss_2ED50[i].count - 1] != 0) {
                    pan = (s16)(0.5 + (64.0f + (32.0f * ((lbl_1_bss_2ED50[i].x[lbl_1_bss_2ED50[i].count - 1] - CenterM[1].x) / 700.0f))));
                    pan = (pan >= 0x60) ? 0x60 : pan;
                    HuAudFXPanning(handle, pan);
                }
                lbl_1_bss_2ED50[i].pan[lbl_1_bss_2ED50[i].count - 1] = 0;
            }
            lbl_1_bss_2ED50[i].count--;
        }
    }
    if (omSysExitReq != 0 && WipeCheckEnd() == 0 && lbl_1_bss_8 == 0) {
        lbl_1_bss_8 = 1;
        HuAudFadeOut(0x3E8);
    }
    switch (lbl_1_bss_2ED2C) {
        case 0x3E8:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 2.0f) {
                lbl_1_data_84 = HuAudFXPlay(0x39F);
            }
            if (WipeCheckEnd() != 0) {
                return;
            }
            lbl_1_bss_2ED2C++;
            lbl_1_bss_0 = 0.0f;
            return;
        case 0x3E9:
            lbl_1_bss_0 += (lbl_1_bss_9D1C[0].no == -1);
            if (lbl_1_bss_0 >= 50.0f) {
                lbl_1_bss_2ED2C++;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EA:
            lbl_1_bss_0 += 1.0f;
            if (lbl_1_bss_0 == 5.0f && lbl_1_bss_2ED26 < 0) {
                lbl_1_bss_2ED26 = GameMesCreate(2, 0);
            }
            if (lbl_1_bss_0 >= 5.0f && lbl_1_data_80 == -1) {
                lbl_1_data_80 = HuAudSStreamPlay(0x37);
            }
            if (lbl_1_bss_0 >= 5.0f) {
                if (GameMesStatGet(lbl_1_bss_2ED26) == 0 && lbl_1_bss_2ED26 >= 0) {
                    lbl_1_bss_2ED2C++;
                    lbl_1_bss_2ED20 = 0x708;
                    lbl_1_bss_2ED24 = GameMesCreate(1, lbl_1_bss_2ED20 / 60, -1, -1);
                    GameMesPosSet(lbl_1_bss_2ED24, 525.0f, 64.0f);
                    lbl_1_bss_2ED26 = -1;
                    lbl_1_bss_0 = 0.0f;
                    for (i = 0; i < 4; i++) {
                        players[i]->state = 1;
                    }
                    return;
                }
            }
            break;
        case 0x3EB:
            lbl_1_bss_0 += 1.0f;
            GameMesDispSet(lbl_1_bss_2ED24, 1, (lbl_1_bss_2ED20 + 0x3A) / 60);
            lbl_1_bss_2ED20--;
            alive = 0;
            for (i = 0; i < 4; i++) {
                alive += players[i]->state != 2;
            }
            if (lbl_1_bss_2ED20 <= 0 || alive <= 1) {
                lbl_1_bss_2ED2C = 0x3EC;
                lbl_1_bss_0 = 0.0f;
                return;
            }
            break;
        case 0x3EC:
            if (lbl_1_bss_0 == 10.0f) {
                lbl_1_data_78 = 4;
                for (i = 0; i < 4; i++) {
                    lbl_1_data_78 = (players[i]->state != 2) ? i : lbl_1_data_78;
                    players[i]->state = (players[i]->state == 1) ? 3 : players[i]->state;
                }
            }
            if (lbl_1_bss_2ED26 < 0 && lbl_1_bss_0 == 0.0f) {
                GameMesDispSet(lbl_1_bss_2ED24, 2, -1);
                lbl_1_bss_2ED26 = GameMesCreate(2, 1);
                if (lbl_1_data_80 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_80, 0x64);
                }
            } else if (GameMesStatGet(lbl_1_bss_2ED26) == 0) {
                if (lbl_1_bss_0 >= 90.0f) {
                    s32 nWin = 0;
                    s32 winners[4] = { -1, -1, -1, -1 };

                    lbl_1_bss_2ED2C++;
                    lbl_1_bss_0 = 0.0f;
                    for (i = 0; i < 4; i++) {
                        if (players[i]->state != 2) {
                            s32 pno;

                            winners[nWin] = players[i]->charNo;
                            pno = players[i]->playerNo;
                            if (_CheckFlag(0x1000F) == 0) {
                                GwPlayer[pno].mgCoinBonus = 0xA;
                            }
                            nWin++;
                        }
                    }
                    if (nWin > 0) {
                        lbl_1_bss_2ED26 = GameMesCreate(4, 3, winners[0], winners[1], winners[2], winners[3]);
                        HuAudSStreamPlay(0x79);
                    } else {
                        lbl_1_bss_2ED26 = GameMesCreate(2, 2);
                        HuAudSStreamPlay(0x7B);
                    }
                }
            }
            lbl_1_bss_0 += 1.0f;
            return;
        case 0x3ED:
            lbl_1_bss_0 += 1.0f;
            if (210.0f < lbl_1_bss_0 && lbl_1_bss_8 == 0) {
                lbl_1_bss_8 = 1;
                HuAudFXFadeOut(lbl_1_data_84, 0x3E8);
                lbl_1_bss_2ED26 = -1;
                return;
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", lbl_1_bss_2ED2C);
            break;
    }
}

// NONMATCHING: first-pass reconstruction; locals layout and some expression shapes not recovered
void fn_1_FADC(OMOBJ *obj)
{
    s32 i;
    s32 j;
    s32 k;
    s32 cam;
    HU3DCAMERA *cameraP;
    Mtx lookMtx;
    Mtx invMtx;
    Mtx scaleMtx;
    Vec out[4];
    s32 typeIdx;
    s32 texW;
    s32 texH;
    s32 nSet;
    s32 randVal;
    s32 randIdx;
    double spdD;
    float spdF;
    float baseX;
    s32 baseY;
    float absZ;

    {
    Vec waterMin = { -1250.0f, -200.0f, -1550.0f };
    Vec waterMax = { 1900.0f, -200.0f, 1000.0f };

#ifdef TARGET_PC
    if (PortWsGetMode() != 0) {
        waterMin.x = -1900.0f; /* 16:9: the surface ended inside the picture on the left; the ripples keep their size (3800 / 3150 units) */
    }
#endif
    Hu3DWaterCreate(1, (void *)1, (void *)1, (void *)1, 0, &waterMin, &waterMax);
    }
    Hu3DWaterCameraSet(2);
    Hu3DWaterTexScaleSet(2.4f, 0.9f, 1.0f);
#ifdef TARGET_PC
    if (PortWsGetMode() != 0) {
        Hu3DWaterTexScaleSet(2.4f * (3800.0f / 3150.0f), 0.9f, 1.0f);
    }
#endif
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x3F0000, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[0], 0);
    Hu3DModelCameraSet(obj->mdlId[0], 2);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x3F0001, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[1], 0);
    Hu3DModelCameraSet(obj->mdlId[1], 2);
    Hu3DModelShadowMapSet(obj->mdlId[1]);
    obj->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x3F0002, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[2], 2);
    Hu3DModelCameraSet(obj->mdlId[2], 2);
    Hu3DModelAttrSet(obj->mdlId[2], 0x40000002);
    obj->mdlId[3] = Hu3DHookFuncCreate(fn_1_0);
    Hu3DModelLayerSet(obj->mdlId[3], 0);
    Hu3DModelCameraSet(obj->mdlId[3], 1);
    Hu3DModelRotSet(obj->mdlId[3], 255.0f, 255.0f, 255.0f);
    obj->mdlId[4] = Hu3DHookFuncCreate(fn_1_B694);
    Hu3DModelLayerSet(obj->mdlId[4], 4);
    Hu3DModelCameraSet(obj->mdlId[4], 1);
    obj->mdlId[5] = Hu3DHookFuncCreate(fn_1_C0BC);
    Hu3DModelLayerSet(obj->mdlId[5], 0);
    Hu3DModelCameraSet(obj->mdlId[5], 2);
    Hu3DModelAttrSet(obj->mdlId[5], 1);
    obj->mdlId[7] = Hu3DHookFuncCreate(fn_1_D9E0);
    Hu3DModelLayerSet(obj->mdlId[7], 3);
    Hu3DModelCameraSet(obj->mdlId[7], 2);
    Hu3DModelAttrSet(obj->mdlId[7], 1);
    obj->mdlId[0xE] = Hu3DModelCreate(HuDataSelHeapReadNum(0x3F0007, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[0xE], 0);
    Hu3DModelCameraSet(obj->mdlId[0xE], 1);
    Hu3DModelAttrSet(obj->mdlId[0xE], 1);
    Hu3DModelAttrSet(obj->mdlId[0xE], 0x40000001);
    Hu3DModelPosSet(obj->mdlId[0xE], -600.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0xE], 0.5f, 0.5f, 0.5f);
    for (i = 0; i < 2; i++) {
        obj->mdlId[i + 0xF] = Hu3DModelCreate(HuDataSelHeapReadNum((i == 0) ? 0x3F0003 : 0x3F0004, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[i + 0xF], 0);
        Hu3DModelCameraSet(obj->mdlId[i + 0xF], 1);
        Hu3DModelAttrSet(obj->mdlId[i + 0xF], 1);
        Hu3DModelAttrSet(obj->mdlId[i + 0xF], 0x40000001);
        Hu3DModelPosSet(obj->mdlId[i + 0xF], 100.0f, ((i == 0) ? -1 : 1) * -0x64, ((i == 0) ? -1 : 1) * 0x64);
        Hu3DModelRotSet(obj->mdlId[i + 0xF], -63.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        obj->mdlId[i + 8] = Hu3DModelCreate(HuDataSelHeapReadNum((i < 3) ? 0x3F0003 : 0x3F0004, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(obj->mdlId[i + 8], 3);
        Hu3DModelCameraSet(obj->mdlId[i + 8], 2);
        Hu3DModelAttrSet(obj->mdlId[i + 8], 1);
        Hu3DModelAttrSet(obj->mdlId[i + 8], 0x40000001);
    }
    obj->mdlId[0xC] = Hu3DModelCreate(HuDataSelHeapReadNum(0x3F000E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(obj->mdlId[0xC], 1);
    Hu3DModelCameraSet(obj->mdlId[0xC], 2);
    Hu3DModelAttrSet(obj->mdlId[0xC], 0x40000002);
    Hu3DModelPosSet(obj->mdlId[0xC], 1300.0f, 0.0f, -400.0f);
    Hu3DModelShadowSet(obj->mdlId[0xC]);
    for (i = 0; i < 2; i++) {
        s32 mdlSlot = (i == 0) ? 0xD : 0x11;
        float unusedA[2] = { -1.0f, 1.0f };
        float unusedB[2] = { 0.0f, 0.0f };
        s32 mdlData[2] = { 0x3F000E, 0x3F0008 };
        s32 motData0[2] = { 0x3F0010, 0x3F000A };
        s32 motData1[2] = { 0x3F0012, 0x3F000C };
        s32 motData2[2] = { 0x3F000F, 0x3F0009 };
        s32 motData3[2] = { 0x3F0011, 0x3F000B };
        Vec corners[2] = { { -1.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f } };

        obj->mdlId[mdlSlot] = Hu3DModelCreate(HuDataSelHeapReadNum(mdlData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DJointMotion(obj->mdlId[mdlSlot], HuDataSelHeapReadNum(motData0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 2] = Hu3DJointMotion(obj->mdlId[mdlSlot], HuDataSelHeapReadNum(motData1[i], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 4] = Hu3DJointMotion(obj->mdlId[mdlSlot], HuDataSelHeapReadNum(motData2[i], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 6] = Hu3DJointMotion(obj->mdlId[mdlSlot], HuDataSelHeapReadNum(motData3[i], HU_MEMNUM_OVL, HEAP_MODEL));
        for (cam = 0; cam < 16; cam++) {
            if (((1 << cam) & 1) != 0) {
                break;
            }
        }
        cameraP = &Hu3DCamera[cam];
        C_MTXLookAt(lookMtx, &cameraP->pos, &cameraP->up, &cameraP->target);
        PSMTXTranspose(lookMtx, invMtx);
        PSMTXScale(scaleMtx, 150.0f, 150.0f, 150.0f);
        PSMTXConcat(scaleMtx, invMtx, invMtx);
#ifdef TARGET_PC
        PSMTXMultVecArray(invMtx, corners, out, 2); /* there are two */
#else
        PSMTXMultVecArray(invMtx, corners, out, 4);
#endif
        Hu3DModelPosSet(obj->mdlId[mdlSlot], out[i].x, out[i].y, out[i].z);
        Hu3DModelRotSet(obj->mdlId[mdlSlot], 0.0f, 270.0f, 0.0f);
        Hu3DMotionSet(obj->mdlId[mdlSlot], obj->mtnId[i]);
        Hu3DModelAttrSet(obj->mdlId[mdlSlot], 0x40000001);
        Hu3DModelLayerSet(obj->mdlId[mdlSlot], 1);
        Hu3DModelCameraSet(obj->mdlId[mdlSlot], 1);
        Hu3DModelAttrSet(obj->mdlId[mdlSlot], 1);
        if (i == 1) {
            for (j = 0; j < 8; j++) {
                obj->mdlId[j + 0x12] = Hu3DModelCreate(HuDataSelHeapReadNum(mdlData[i], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelRotSet(obj->mdlId[j + 0x12], 0.0f, 270.0f, 0.0f);
                Hu3DMotionSet(obj->mdlId[j + 0x12], obj->mtnId[i]);
                Hu3DModelAttrSet(obj->mdlId[j + 0x12], 0x40000001);
                Hu3DModelLayerSet(obj->mdlId[j + 0x12], 1);
                Hu3DModelCameraSet(obj->mdlId[j + 0x12], 1);
                Hu3DModelShadowSet(obj->mdlId[j + 0x12]);
                Hu3DModelAttrSet(obj->mdlId[j + 0x12], 1);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        texW = (i == 0) ? 0x38 : (i == 1) ? 0x50 : (i == 2) ? 0x28 : 0x18;
        texH = (i == 0) ? 0x3C : (i == 1) ? 0x44 : (i == 2) ? 0x28 : 0x18;
        lbl_1_bss_11EC[i] = GXGetTexBufferSize(texW, texH, 5, 0, 0);
        if (i == 0) {
            lbl_1_bss_1198 = GXGetTexBufferSize(0x1A, 0x16, 1, 0, 0);
        }
        for (j = 0; j < ((i == 0) ? 4 : 1); j++) {
            s32 motSel[4] = { 0, 2, 4, 6 };

            if (i == 0) {
                lbl_1_data_F0[i][j] = (s32)Hu3DMotionMotionMaxTimeGet(obj->mtnId[i + motSel[j]]) + 1;
                if (j == 3) {
                    lbl_1_data_F0[i][j] *= 2;
                }
            } else {
                lbl_1_data_F0[i][j] = (s32)Hu3DMotionMaxTimeGet(obj->mdlId[i + 0xD]) + 1;
            }
            if (i < 4) {
                lbl_1_bss_11AC[i][j] = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_11EC[i] * lbl_1_data_F0[i][j], HU_MEMNUM_OVL);
                if (i == 0) {
                    lbl_1_bss_1158[i][j] = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_1198 * lbl_1_data_F0[i][j], HU_MEMNUM_OVL);
                }
            }
        }
        if (i == 1) {
            lbl_1_bss_119C[i] = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_11EC[i], HU_MEMNUM_OVL);
        }
    }
    for (i = 0; i < 2; i++) {
        u32 espData[2] = { 0x3F0005, 0x3F0006 };

        lbl_1_data_0[i] = espEntry(espData[i], 0, 0);
        espDispOff(lbl_1_data_0[i]);
    }
    for (i = 0; i < 0x40; i++) {
        lbl_1_bss_9D1C[i].no = -1;
        lbl_1_bss_9D1C[i].unk2D = rand8();
        lbl_1_bss_9D1C[i].kind = 0;
        lbl_1_bss_9D1C[i].x = 1000.0 + (1600.0 * (rand8() / 255.0));
        lbl_1_bss_9D1C[i].y = 0.0f;
        lbl_1_bss_9D1C[i].z = ((rand8() % 12) * 0x64) - 0x226;
        lbl_1_bss_9D1C[i].unk24 = 0.0f;
        if (lbl_1_bss_9D1C[i].kind == 0) {
            spdD = (-400.0 + (200.0 * ((rand8() / 255.0) - 0.75))) / 60.0;
        } else {
            spdD = (-600.0 + (200.0 * ((rand8() / 255.0) - 0.5))) / 60.0;
        }
        lbl_1_bss_9D1C[i].unkC = spdD;
        lbl_1_bss_9D1C[i].unk10 = 0.0f;
        lbl_1_bss_9D1C[i].unk14 = 0.0f;
        lbl_1_bss_9D1C[i].unk36 = -1;
        lbl_1_bss_9D1C[i].pic = 0;
        lbl_1_bss_9D1C[i].unk34 = lbl_1_bss_9D1C[i].unk30 = ((i == 1) ? 2 : 1) * ((M505_F0(i) * 0x10 * rand8()) / 255);
        if (lbl_1_bss_9D1C[i].kind == 0) {
            spdF = 256.0f * (2.0f * ((60.0f * -lbl_1_bss_9D1C[i].unkC) / 350.0f));
        } else {
            spdF = 256.0f * ((60.0f * -lbl_1_bss_9D1C[i].unkC) / 500.0f);
        }
        lbl_1_bss_9D1C[i].unk32 = spdF;
        lbl_1_bss_9D1C[i].unk37 = 0;
        if (i == 0) {
            lbl_1_bss_9D1C[i].no = 0;
            lbl_1_bss_9D1C[i].x = 1300.0f;
            lbl_1_bss_9D1C[i].z = -370.0f;
            lbl_1_bss_9D1C[i].unk24 = -90.0f;
            lbl_1_bss_9D1C[i].unkC = -9.166667f;
            lbl_1_bss_9D1C[i].unk36 = 0;
            lbl_1_bss_9D1C[i].unk30 = 0xF0;
            lbl_1_bss_9D1C[i].unk32 = 0;
        }
        lbl_1_bss_9D1C[i].unk18 = lbl_1_bss_9D1C[i].x;
        lbl_1_bss_9D1C[i].unk1C = lbl_1_bss_9D1C[i].y;
        lbl_1_bss_9D1C[i].unk20 = lbl_1_bss_9D1C[i].z;
        lbl_1_bss_9D1C[i].unk38[0] = 0;
        for (j = 0; j < 0x60; j++) {
            lbl_1_bss_9D1C[i].unk38[0x19 + j * 0x18] = 0;
        }
        lbl_1_bss_9D1C[i].alpha = 0xFF;
    }
    memset(lbl_1_bss_977C, 0, 0x5A0);
    for (i = 0; i < 0x48; i++) {
        lbl_1_bss_977C[i].time = -1;
    }
    memset(lbl_1_bss_1F7C, 0, 0x7800);
    for (i = 0; i < 0x280; i++) {
        lbl_1_bss_1F7C[i].time = -1;
    }
    memset(lbl_1_bss_11FC, 0, 0xD80);
    for (i = 0; i < 0x60; i++) {
        lbl_1_bss_11FC[i].time = -1;
    }
    randIdx = rand8() % 5;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_11FC[i].time = 0;
        { f32 unusedRnd = 450.0f * ((float)rand8() / 255.0f); (void)unusedRnd; } // original draws a random number here and discards it (RNG state)
        baseX = 0.0f;
        lbl_1_bss_11FC[i].x = ((randIdx * 0x1C2) + baseX) - 900.0f;
        { s32 unusedRnd2 = (rand8() * 3) / 2; (void)unusedRnd2; } // original draws another random number and discards it
        baseY = 0;
        lbl_1_bss_11FC[i].y = baseY + 0x578;
        if (randIdx == 4) {
            lbl_1_bss_11FC[i].x += rand8() + 0x15E;
            lbl_1_bss_11FC[i].y -= 500.0f;
        }
        lbl_1_bss_11FC[i].z = (1800.0f * ((float)rand8() / 255.0f)) - 900.0f;
        absZ = (lbl_1_bss_11FC[i].z < 0.0f) ? -lbl_1_bss_11FC[i].z : lbl_1_bss_11FC[i].z;
        lbl_1_bss_11FC[i].z = absZ;
        lbl_1_bss_11FC[i].unkC = 0.0f;
        lbl_1_bss_11FC[i].unk10 = (((rand8() % 2) * 2) - 1);
        lbl_1_bss_11FC[i].unk14 = -3.5f;
        lbl_1_bss_11FC[i].y -= 30.0f * lbl_1_bss_11FC[i].unk14;
        lbl_1_bss_11FC[i].alpha = 0;
        lbl_1_bss_11FC[i].type = (i < 3) ? 0 : 1;
        lbl_1_bss_11FC[i].frame = (float)lbl_1_data_F0[lbl_1_bss_11FC[i].type + 2][0] * ((float)rand8() / 255.0f);
        lbl_1_bss_11FC[i].flag = i;
        randIdx = (randIdx + 1) % 5;
    }
    obj->objFunc = fn_1_4FB4;
}

void fn_1_11650(OMOBJ *obj)
{
    s32 sp8[4] = { 0, 1, 2, 3 };
    s32 i;
    s32 j;
    s32 n;
    M505Player *player;

    n = 0;
    player = obj->data;
    memset(player, 0, 0x68);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grp) {
                sp8[n] = j;
                n++;
            }
        }
    }
    player->no = obj->work[0];
    player->playerNo = sp8[player->no];
    if (player->playerNo == 4) {
        player->playerNo = player->no;
    }
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->charIdx = (player->charNo >= 9) ? 9 : player->charNo;
    player->padNo = (GwPlayerConf[player->playerNo].type != 0) ? -1 : GwPlayerConf[player->playerNo].padNo;
    player->dif = (player->padNo != -1) ? 0 : GwPlayerConf[player->playerNo].dif;
    player->state = 0;
    player->stkX = player->stkY = 0;
    player->aiDir = 0;
    player->aiTime = rand8() % 64;
    obj->mdlId[0] = CharModelCreate(player->charNo, 8);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelCameraSet(obj->mdlId[0], 2);
    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
    Hu3DModelShadowSet(obj->mdlId[0]);
    player->motNo = 0;
    player->forceMotNo = -1;
    for (i = 0; i < 6; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_3C[i]);
    }
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    obj->trans.x = lbl_1_data_90[player->no][0];
    obj->trans.y = lbl_1_data_90[player->no][1];
    obj->trans.z = lbl_1_data_90[player->no][2];
    obj->rot.y = lbl_1_data_90[player->no][3];
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->objFunc = fn_1_1828;
}

void fn_1_119A0(OMOBJ *obj)
{
    lbl_1_bss_2ED2C = 0x3E8;
    WipeCreate(1, 5, 0x3C);
    obj->objFunc = fn_1_EF6C;
}

void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;

    OSReport("******* M505 ObjectSetup *********\n");
#ifdef TARGET_PC
    gPortPhotos = 1;
#endif
    lbl_1_bss_2ED28 = omInitObjMan(0x258, 0x2000);
    omGameSysInit(lbl_1_bss_2ED28);
#if defined(TARGET_PC) && M505_GPUKEY
    /* PORT (m505fx2): EFB with alpha so the photo copies carry the matte written by fn_1_0 (restored in fn_1_120D0) */
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
#endif
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    for (i = 0; i < 2; i++) {
        CZoomM[i] = 4300.0f;
        CenterM[i].x = -50.0f;
        CenterM[i].y = -150.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = -63.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    CZoomM[1] = 4000.0f;
    CenterM[1].x = 1800.0f;
    CenterM[1].y = -150.0f;
    CenterM[1].z = 0.0f;
    CRotM[1].x = -40.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    {
        Vec lightPos = { 0.0f, 5000.0f, 0.0f };
        Vec lightDir = { 0.0f, -1.0f, -0.5f };
        GXColor lightColor = { 0xFF, 0xFF, 0xFF, 0xFF };

        lbl_1_bss_2ED1C = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
        Hu3DGLightStaticSet(lbl_1_bss_2ED1C, 1);
        Hu3DGLightInfinitytSet(lbl_1_bss_2ED1C);
    }
    {
        Vec shadowPos;
        Vec shadowUp;
        Vec shadowTarget;

        shadowPos.x = 345.0f;
        shadowPos.y = 10000.0 * sin(1.5707963267948966);
        shadowPos.z = 10000.0 * cos(1.5707963267948966);
        shadowUp.x = 0.0f;
        shadowUp.y = 1.0f;
        shadowUp.z = 0.0f;
        shadowTarget.x = 346.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = 0.0f;
        Hu3DShadowCreate(12.0f, 7000.0f, 12000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowColSet(0x3C, 0x5A, 0x96);
    }
    lbl_1_bss_2ED26 = -1;
    lbl_1_data_78 = -1;
    lbl_1_bss_2ED34 = omAddObjEx(lbl_1_bss_2ED28, 0x65, 0x1A, 8, 1, fn_1_FADC);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_2ED38[i] = omAddObjEx(lbl_1_bss_2ED28, 0x64, 2, 6, 0, fn_1_11650);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x68, 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_2ED48 = omAddObjEx(lbl_1_bss_2ED28, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_2ED48->work[0] = 2;
    lbl_1_bss_2ED4C = omAddObjEx(lbl_1_bss_2ED28, 0x66, 0, 0, -1, fn_1_119A0);
    lbl_1_bss_2ED30 = omAddObjEx(lbl_1_bss_2ED28, 0x67, 1, 0, -1, fn_1_12078);
}

void fn_1_12078(OMOBJ *obj)
{
    if (lbl_1_bss_8 != 0) {
        WipeCreate(2, 6, 0x3C);
        obj->objFunc = fn_1_120D0;
    }
}

void fn_1_120D0(OMOBJ *obj)
{
    s32 i;
    M505Player *player;

    if (!WipeCheckEnd()) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_2ED38[i]->data;
            CharModelKill(player->charNo);
        }
        if (lbl_1_bss_2ED26 >= 0) {
            GameMesKill(lbl_1_bss_2ED26);
        }
        GameMesClose();
        HuAudAllStop();
#if defined(TARGET_PC) && M505_GPUKEY
        if (RenderMode->aa) {
            GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
        } else {
            GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
        }
#endif
        omOvlReturnEx(lbl_1_data_8C, 1);
    }
}

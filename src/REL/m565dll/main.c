#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "math.h"
#include "string.h"

#include "REL/m565dll.h"

// other units of this module (TODO(shared header): m565dll.h)
void fn_1_25B4(M565Game *game, M565Work *work);
void fn_1_2A94(M565Game *game);
s32 fn_1_2B20(M565Game *game);
void fn_1_8984(M565Player *player, s32 arg1);
void fn_1_DA8(void);
s32 fn_1_E740(M565Work *work);
s32 fn_1_EE4C(M565Work *work);

void fn_1_1110(HU3DMODEL *modelP, Mtx mtx);

extern Vec lbl_1_data_30;
extern Vec lbl_1_data_3C;
extern float lbl_1_data_48[4];

u16 lbl_1_bss_8;
u16 lbl_1_bss_A;
u16 lbl_1_bss_C;
GXColor lbl_1_bss_E[0x100];
GXColor lbl_1_bss_40E[0x100];
GXColor lbl_1_bss_80E[0x100];
typedef struct M565DbgQuad_s {
    Vec p[4];
} M565DbgQuad; // size 0x30

typedef struct M565DbgTri_s {
    Vec p[3];
} M565DbgTri; // size 0x24

typedef struct M565DbgLine_s {
    Vec p[2];
} M565DbgLine; // size 0x18

M565DbgQuad lbl_1_bss_C10[0x100];
M565DbgTri lbl_1_bss_3C10[0x100];
M565DbgLine lbl_1_bss_6010[0x100];

void fn_1_E48(M565Work *work, OMOBJMAN *volatile objman)
{
    memset(work, 0, 0x3880);
    work->objman = objman;
    work->timer = 0xE10;
    work->mesId = -1;
    work->bgmStream = -1;
    work->unk387C = -1;
    fn_1_25B4(&work->game, work);
    Hu3DShadowCreate(20.0f, 20.0f, 30000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowSizeSet(0xF0);
    Hu3DShadowPosSet(&lbl_1_data_30, &lbl_1_data_3C, (Vec *)lbl_1_data_48);
#ifdef TARGET_PC
    /* WS5: the sky backdrop ends short of the widened edges; mint clear colour instead of black strips */
    Hu3DBGColorSet(0xB0, 0xE0, 0xC8);
#else
    Hu3DBGColorSet(0, 0, 0);
#endif
    WipeCreate(1, 5, 0x3C);
    Hu3DNoSyncSet(1);
    Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_1110);
}

void fn_1_F48(M565Work *work)
{
    fn_1_2A94(&work->game);
    if (work->mesId >= 0) {
        GameMesKill(work->mesId);
    }
    GameMesClose();
    memset(work, 0, 0x3880);
    fn_1_DA8();
}

s32 fn_1_FA8(M565Work *work, s32 arg1)
{
    s32 ret = 0;

    if (fn_1_2B20(&work->game) != 0) {
        ret = 1;
    }
    if (MgSeqModeGet() == 5 || MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgActorExec();
    }
    if (work->timer != 0) {
        work->timer--;
    }
    work->frame++;
    return ret;
}

s32 fn_1_104C(M565Work *volatile work)
{
    return fn_1_E740((M565Work *)work);
}

s32 fn_1_1074(M565Work *volatile work)
{
    s32 i;
    M565Player *player;

    for (i = 0; i < 4; i++) {
        player = &((M565Work *)work)->game.player[i];
        fn_1_8984(player, 1);
        player->ctrlOn = 1;
    }
    return 1;
}

s32 fn_1_10E0(M565Work *volatile work)
{
    return fn_1_EE4C((M565Work *)work);
}

s32 fn_1_1108(void)
{
    return 0;
}

void fn_1_1110(HU3DMODEL *modelP, Mtx mtx)
{
    s32 i;

    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    for (i = 0; i < lbl_1_bss_8; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        GXPosition3f32(lbl_1_bss_6010[i].p[0].x, lbl_1_bss_6010[i].p[0].y, lbl_1_bss_6010[i].p[0].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
        GXPosition3f32(lbl_1_bss_6010[i].p[1].x, lbl_1_bss_6010[i].p[1].y, lbl_1_bss_6010[i].p[1].z);
        GXColor4u8(lbl_1_bss_80E[i].r, lbl_1_bss_80E[i].g, lbl_1_bss_80E[i].b, lbl_1_bss_80E[i].a);
    }
    for (i = 0; i < lbl_1_bss_A; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[1].x, lbl_1_bss_3C10[i].p[1].y, lbl_1_bss_3C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[2].x, lbl_1_bss_3C10[i].p[2].y, lbl_1_bss_3C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
        GXPosition3f32(lbl_1_bss_3C10[i].p[0].x, lbl_1_bss_3C10[i].p[0].y, lbl_1_bss_3C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_40E[i].r, lbl_1_bss_40E[i].g, lbl_1_bss_40E[i].b, lbl_1_bss_40E[i].a);
    }
    for (i = 0; i < lbl_1_bss_C; i++) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[1].x, lbl_1_bss_C10[i].p[1].y, lbl_1_bss_C10[i].p[1].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[2].x, lbl_1_bss_C10[i].p[2].y, lbl_1_bss_C10[i].p[2].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[3].x, lbl_1_bss_C10[i].p[3].y, lbl_1_bss_C10[i].p[3].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
        GXPosition3f32(lbl_1_bss_C10[i].p[0].x, lbl_1_bss_C10[i].p[0].y, lbl_1_bss_C10[i].p[0].z);
        GXColor4u8(lbl_1_bss_E[i].r, lbl_1_bss_E[i].g, lbl_1_bss_E[i].b, lbl_1_bss_E[i].a);
    }
    lbl_1_bss_C = lbl_1_bss_A = lbl_1_bss_8 = 0;
}

void fn_1_1F20(Vec *a, Vec *b, GXColor *color)
{
    if (lbl_1_bss_8 < 0x100) {
        lbl_1_bss_6010[lbl_1_bss_8].p[0] = *a;
        lbl_1_bss_6010[lbl_1_bss_8].p[1] = *b;
        lbl_1_bss_80E[lbl_1_bss_8] = *color;
        lbl_1_bss_8++;
    }
}

void fn_1_1FF8(Vec *a, Vec *b, Vec *c, GXColor *color)
{
    if (lbl_1_bss_A < 0x100) {
        lbl_1_bss_3C10[lbl_1_bss_A].p[0] = *a;
        lbl_1_bss_3C10[lbl_1_bss_A].p[1] = *b;
        lbl_1_bss_3C10[lbl_1_bss_A].p[2] = *c;
        lbl_1_bss_40E[lbl_1_bss_A] = *color;
        lbl_1_bss_A++;
    }
}

void fn_1_2104(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color)
{
    if (lbl_1_bss_C < 0x100) {
        lbl_1_bss_C10[lbl_1_bss_C].p[0] = *a;
        lbl_1_bss_C10[lbl_1_bss_C].p[1] = *b;
        lbl_1_bss_C10[lbl_1_bss_C].p[2] = *c;
        lbl_1_bss_C10[lbl_1_bss_C].p[3] = *d;
        lbl_1_bss_E[lbl_1_bss_C] = *color;
        lbl_1_bss_C++;
    }
}

void fn_1_2244(Quaternion *out, Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
    float dot;
    float s;

    VECCrossProduct(a, b, &cross);
    dot = VECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf((1.0f + dot) * 2.0f);
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = 0.5f * s;
    }
    else if (dot < 0.0f) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    }
    else {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    *out = q;
}

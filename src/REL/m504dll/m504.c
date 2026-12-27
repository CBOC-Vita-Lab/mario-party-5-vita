#include "REL/m504dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/object.h"
#include "game/wipe.h"
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// other units of this module (TODO(shared header): move into include/REL/m504dll.h)
s32 fn_1_118E8(M504Game *game);
void fn_1_128E0(M504Game *game);
void fn_1_23DC(M504Slot *slot, s32 idx, M504Game *game);
void fn_1_24A0(M504Slot *slot);
s32 fn_1_24F8(M504Slot *slot);
#ifdef TARGET_PC
/* PORT: light.c defines fn_1_D03C(light, arg1) but the original caller passes only the light (arg1 is an
 * unused leftover register stored to light->unk0). Call the real signature with 0; MWCC path is unchanged. */
extern void fn_1_D03C(M504Light *light, s32 arg1);
#define fn_1_D03C(light) (fn_1_D03C)((light), 0)
#else
void fn_1_D03C(M504Light *light);
#endif
void fn_1_D0B4(M504Light *light);
void fn_1_D10C(void);
void fn_1_D15C(void);
void fn_1_DA68(void);
s32 fn_1_E14C(M504Game *game);

void ObjectSetup(void);
void fn_1_114(s16 mode, s16 frameNo);
void fn_1_190(s16 mode, s16 frameNo);
void fn_1_1EC(s16 mode, s16 frameNo);
void fn_1_25C(s16 mode, s16 frameNo);
void fn_1_298(s16 mode, s16 frameNo);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_37C(s16 mode, s16 frameNo);
void fn_1_460(s16 mode, s16 frameNo);
void fn_1_59C(s16 mode, s16 frameNo);
s32 fn_1_5EC(s32 seNo);
void fn_1_614(s32 seNo);
void fn_1_63C(s32 seNo, s32 speed);
void fn_1_66C(s32 seNo, s16 pan);
void fn_1_69C(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_6F4(s16 streamId);
void fn_1_71C(s32 streamNo, s32 speed);
void fn_1_74C(void);
s32 fn_1_76C(s16 streamId);
s32 fn_1_794(s16 streamId);
s32 fn_1_7BC(s16 streamId, s16 chanNo);
void fn_1_7EC(M504Game *game, OMOBJMAN *objman);
void fn_1_9F0(M504Game *game);
void fn_1_AA8(M504Game *game);
void fn_1_AF0(M504Game *game);
void fn_1_B38(s16 *mdl);
void fn_1_C08(s16 *mdl);
s32 fn_1_C64(M504Game *game, s32 arg);
s32 fn_1_F34(M504Game *game);
s32 fn_1_1080(M504Game *game);
s32 fn_1_10C4(M504Game *game);

s32 _prolog(void)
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

MGSEQ_PARAM lbl_1_data_0 = {
    0x12C,
    0,
    fn_1_114,
    fn_1_1EC,
    fn_1_25C,
    fn_1_298,
    fn_1_2F0,
    fn_1_37C,
    fn_1_460,
    fn_1_59C,
    fn_1_190,
};

s32 lbl_1_data_28 = 1;

s32 lbl_1_data_2C[0x13] = {
    0x3E0000,
    0x3E0001,
    0x3E0002,
    0x3E0003,
    0x3E0004,
    0x3E0005,
    0x3E0006,
    0x3E0007,
    0x3E0008,
    0x3E0009,
    0x3E000A,
    0x3E000B,
    0x3E000C,
    0x3E000D,
    0x3E000E,
    0x3E000F,
    0x3E0010,
    0x3E0011,
    0x3E0012,
};

typedef struct M504TimerPos_s {
    float x;
    float y;
    char pad[4];
} M504TimerPos;

M504TimerPos lbl_1_data_78[4] = {
    { 16.0f, 40.0f },
    { 464.0f, 40.0f },
    { 16.0f, 408.0f },
    { 464.0f, 408.0f },
};

M504Game *lbl_1_bss_0;
OMOBJMAN *lbl_1_bss_4;
u16 lbl_1_bss_8;
u16 lbl_1_bss_A;
u16 lbl_1_bss_C;
GXColor lbl_1_bss_E[0x100];
GXColor lbl_1_bss_40E[0x100];
GXColor lbl_1_bss_80E[0x100];
// lbl_1_bss_C10: quads, lbl_1_bss_3C10: triangles, lbl_1_bss_6010: lines
typedef struct M504DbgQuad_s {
    Vec p[4];
} M504DbgQuad; // size 0x30

typedef struct M504DbgTri_s {
    Vec p[3];
} M504DbgTri; // size 0x24

typedef struct M504DbgLine_s {
    Vec p[2];
} M504DbgLine; // size 0x18

M504DbgQuad lbl_1_bss_C10[0x100];
M504DbgTri lbl_1_bss_3C10[0x100];
M504DbgLine lbl_1_bss_6010[0x100];

void ObjectSetup(void)
{
    lbl_1_bss_4 = omInitObjMan(0x200, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    if (_CheckFlag(0x30002)) {
        lbl_1_data_0.maxTime = 0;
    }
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_114(s16 mode, s16 frameNo)
{
    M504Game *game;

    game = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M504Game), 0x10000000);
    memset(lbl_1_bss_0, 0, sizeof(M504Game));
    fn_1_7EC(game, lbl_1_bss_4);
    game->winner = -1;
    MgSeqModeNext();
}

void fn_1_190(s16 mode, s16 frameNo)
{
    M504Game *game = lbl_1_bss_0;

    fn_1_9F0(game);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1EC(s16 mode, s16 frameNo)
{
    M504Game *game;

    game = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (fn_1_F34(game) != 0) {
        if (game->sfxId >= 0) {
            fn_1_614(game->sfxId);
            game->sfxId = -1;
        }
        MgSeqModeNext();
    }
    fn_1_C64(game, 0);
}

void fn_1_25C(s16 mode, s16 frameNo)
{
    M504Game *game = lbl_1_bss_0;

    fn_1_C64(game, 0);
}

void fn_1_298(s16 mode, s16 frameNo)
{
    M504Game *game;

    game = lbl_1_bss_0;
    game->unk1210 = 1;
    if (fn_1_C64(game, 1) != 0) {
        game->unk1210 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    s16 mesId;
    M504Game *game;

    game = lbl_1_bss_0;
    game->unk1210 = 0;
    mesId = MgSeqGameMesIdGet();
    if (game->jingleId >= 0 && (GameMesStatGet(mesId) & 0x10) != 0) {
        fn_1_71C(game->jingleId, 0x64);
        game->jingleId = -1;
    }
    fn_1_C64(game, 0);
}

void fn_1_37C(s16 mode, s16 frameNo)
{
    s32 allDone;
    s32 i;
    M504Game *game;
    M504Slot *slot;

    game = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (lbl_1_bss_0->unk122C != 0) {
        allDone = 1;
        for (i = 0; i < 4; i++) {
            slot = &game->slot[i];
            if (slot->chr.state == 2 || slot->chr.state == 3) {
                allDone = 0;
            }
        }
        if (allDone != 0) {
            WipeCreate(2, 6, 0x3C);
            MgSeqModeNext();
        }
    } else if (fn_1_10C4(game) != 0) {
        MgSeqModeNext();
    }
    fn_1_C64(game, 0);
}

void fn_1_460(s16 mode, s16 frameNo)
{
    M504Slot *slot;
    M504Game *game;
    s32 i;
    s32 score;
    s32 no1;
    s32 no2;
    s32 winner;

    game = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (lbl_1_bss_0->unk122C != 0) {
        if (WipeCheckEnd() == 0) {
            for (i = 0; i < 4; i++) {
                slot = &game->slot[i];
                score = MgTimerValueGet(slot->timer);
                if (slot->chr.goal != 0) {
                    no1 = slot->chr.playerNo;
                    GwPlayer[no1].mgScore = score;
                } else {
                    no2 = slot->chr.playerNo;
                    GwPlayer[no2].mgScore = 0;
                }
            }
            MgSeqModeSet(0xA);
            return;
        }
    } else if (fn_1_1080(game) != 0) {
        if (game->winner >= 0) {
            winner = game->winner;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[winner].mgCoinBonus = 10;
            }
        }
        MgSeqModeNext();
    }
    fn_1_C64(game, 0);
}

void fn_1_59C(s16 mode, s16 frameNo)
{
    M504Game *game;

    game = lbl_1_bss_0;
    if (game->winner >= 0) {
        fn_1_1080(game);
    }
    fn_1_C64(game, 0);
}

// the original does not inline these small wrappers into their callers
#pragma dont_inline on
s32 fn_1_5EC(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_614(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_63C(s32 seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_66C(s32 seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_69C(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_6F4(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_71C(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_74C(void)
{
    HuAudAllStop();
}

s32 fn_1_76C(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_794(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_7BC(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}
#pragma dont_inline reset

void fn_1_7EC(M504Game *game, OMOBJMAN *objman)
{
    u16 i;

    memset(game, 0, sizeof(M504Game));
    game->objman = objman;
    game->unkC = 0x2A30;
    game->unk122C = _CheckFlag(0x30002);
    game->mesId = -1;
    game->jingleId = -1;
    game->sfxId = -1;
    game->esp1 = espEntry(0x3E004A, 10, 0);
    espDispOff(game->esp1);
    espDrawNoSet(game->esp1, 0);
    espPosSet(game->esp1, 576.0f, 240.0f);
    espAttrSet(game->esp1, 1);
    game->esp2 = espEntry(0x3E004B, 10, 0);
    espDispOff(game->esp2);
    espDrawNoSet(game->esp2, 0);
    espPosSet(game->esp2, 576.0f, 240.0f);
    espAttrSet(game->esp2, 1);
    fn_1_AA8(game);
    fn_1_D03C(&game->light);
    for (i = 0; i < 4; i++) {
        fn_1_23DC(&game->slot[i], i, game);
    }
    Hu3DShadowMultiCreate(20.0f, 20.0f, 30000.0f, 0xF);
    Hu3DShadowMultiTPLvlSet(0.5f, -1);
    Hu3DShadowMultiSizeSet(0xC0, -1);
    fn_1_D10C();
    fn_1_DA68();
    game->winner = -1;
    lbl_1_data_28 = 1;
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(1, 5, 0x3C);
    Hu3DNoSyncSet(1);
}

void fn_1_9F0(M504Game *game)
{
    u16 i;

    fn_1_128E0(game);
    fn_1_D15C();
    for (i = 0; i < 4; i++) {
        fn_1_24A0(&game->slot[i]);
    }
    fn_1_D0B4(&game->light);
    fn_1_AF0(game);
    if (game->mesId >= 0) {
        GameMesKill(game->mesId);
    }
    GameMesClose();
    espKill(game->esp1);
    espKill(game->esp2);
    memset(game, 0, sizeof(M504Game));
    fn_1_74C();
}

void fn_1_AA8(M504Game *game)
{
    s16 *mdl;

    mdl = game->mdl;
    memset(mdl, 0, 0x26);
    fn_1_B38(mdl);
}

void fn_1_AF0(M504Game *game)
{
    s16 *mdl;

    mdl = game->mdl;
    fn_1_C08(mdl);
    memset(mdl, 0, 0x26);
}

void fn_1_B38(s16 *mdl)
{
    s32 i;
    s16 id;

    for (i = 0; i < 0x13; i++) {
        id = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2C[i], 0x10000000, HEAP_MODEL));
        mdl[i] = id;
        switch (lbl_1_data_2C[i]) {
            case 0x3E0007:
            case 0x3E000C:
                Hu3DModelShadowMapSet(id);
                break;
        }
        Hu3DModelAttrSet(mdl[i], 1);
    }
}

void fn_1_C08(s16 *mdl)
{
    s32 i;

    for (i = 0; i < 0x13; i++) {
        Hu3DModelKill(mdl[i]);
        mdl[i] = 0;
    }
}

s32 fn_1_C64(M504Game *game, s32 arg)
{
    u16 i;
    s32 ret;
    s32 allDone;
    M504Slot *slot;

    if (MgSeqModeGet() >= 5 && lbl_1_data_28 != 0) {
        if (lbl_1_bss_0->unk122C != 0) {
            for (i = 0; i < 4; i++) {
                slot = &game->slot[i];
                MgTimerParamSet(slot->timer, 0, 0x1518, 0);
                MgTimerModeOnSet(slot->timer, 2);
            }
        }
        lbl_1_data_28 = 0;
    }
    ret = 0;
    if (lbl_1_bss_0->unk122C == 0) {
        for (i = 0; i < 4; i++) {
            slot = &game->slot[i];
            if (fn_1_24F8(slot) != 0) {
                ret = 1;
                if (arg != 0) {
                    game->winner = i;
                    game->unk1210 = 0;
                    break;
                }
            }
            if (game->unk1210 != 0) {
                slot->chr.stopFlag = 1;
                slot->wanwan.soundOn = 1;
            } else {
                slot->chr.stopFlag = 0;
                slot->wanwan.soundOn = 0;
            }
        }
    } else {
        allDone = 1;
        for (i = 0; i < 4; i++) {
            slot = &game->slot[i];
            if (game->unk1210 != 0) {
                if (slot->chr.goal == 0) {
                    slot->chr.stopFlag = 1;
                    slot->wanwan.soundOn = 1;
                }
            } else {
                slot->chr.stopFlag = 0;
                slot->wanwan.soundOn = 0;
            }
            if (fn_1_24F8(slot) != 0 && MgSeqModeGet() >= 5) {
                slot->chr.stopFlag = 0;
                slot->wanwan.soundOn = 0;
                if (MgTimerModeGet(slot->timer) != 0) {
                    if (slot->timer->stopF == 0) {
                        slot->timer->stopF = 1;
                        slot->timer->mode = 1;
                    }
                    slot->chr.goal = 1;
                }
            }
            if (MgSeqModeGet() >= 5 && MgTimerModeGet(slot->timer) != 0) {
                allDone = 0;
            }
        }
        if (MgSeqModeGet() >= 5 && allDone != 0) {
            for (i = 0; i < 4; i++) {
                slot = &game->slot[i];
                slot->chr.stopFlag = 0;
                slot->wanwan.soundOn = 0;
            }
            ret = 1;
        }
    }
    if (game->unkC != 0) {
        game->unkC--;
    }
    return ret;
}

s32 fn_1_F34(M504Game *game)
{
    s32 ret;
    u16 i;
    M504Slot *slot;

    ret = 0;
    if (fn_1_E14C(game) != 0) {
        for (i = 0; i < 4; i++) {
            slot = &game->slot[i];
            Hu3DModelAttrSet(slot->stage.mdlE, 1);
            Hu3DModelAttrSet(slot->chr.mdl, 0x400000);
            if (lbl_1_bss_0->unk122C != 0) {
                slot->timer = MgTimerCreate(2);
                MgTimerPosSet(slot->timer, 56.0f + lbl_1_data_78[i].x, 24.0f + lbl_1_data_78[i].y);
                MgTimerDigitColorSet(slot->timer, 0xFF, 0xFF, 0xFF);
                MgTimerParamSet(slot->timer, 0, 0, 0);
                MgTimerModeOnSet(slot->timer, 0);
            }
        }
        ret = 1;
    }
    return ret;
}

s32 fn_1_1080(M504Game *game)
{
    s32 ret;

    ret = 0;
    if (fn_1_118E8(game) != 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_10C4(M504Game *game)
{
    s32 i;

    if (game->winner >= 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (game->slot[i].wanwan.state < 5) {
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (game->slot[i].chr.state == 2 || game->slot[i].chr.state == 3) {
            return 0;
        }
    }
    if (game->mesId < 0) {
        game->mesId = GameMesCreate(2, 2);
        game->unk1210 = 0;
        game->timer = 0;
        for (i = 0; i < 4; i++) {
            game->slot[i].chr.unk8C = 1;
            game->slot[i].wanwan.stopFlag = 1;
        }
    } else {
        if (game->jingleId < 0) {
            game->jingleId = fn_1_794(0x7B);
        }
        if (game->timer == 0) {
            CharLoseVoicePlay(game->slot[0].chr.charNo, game->slot[1].chr.charNo, game->slot[2].chr.charNo, game->slot[3].chr.charNo);
        }
        if (++game->timer >= 0xD2) {
            MgSeqModeSet(9);
            game->mesId = -1;
            for (i = 0; i < 4; i++) {
                if (game->slot[i].stage.sfxId >= 0) {
                    fn_1_63C(game->slot[i].stage.sfxId, 0x3E8);
                    game->slot[i].stage.sfxId = -1;
                }
            }
        }
    }
    return 0;
}

void fn_1_12A8(HU3DMODEL *modelP, Mtx mtx)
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

void fn_1_20B8(Vec *a, Vec *b, GXColor *color)
{
    if (lbl_1_bss_8 < 0x100) {
        lbl_1_bss_6010[lbl_1_bss_8].p[0] = *a;
        lbl_1_bss_6010[lbl_1_bss_8].p[1] = *b;
        lbl_1_bss_80E[lbl_1_bss_8] = *color;
        lbl_1_bss_8++;
    }
}

void fn_1_2190(Vec *a, Vec *b, Vec *c, GXColor *color)
{
    if (lbl_1_bss_A < 0x100) {
        lbl_1_bss_3C10[lbl_1_bss_A].p[0] = *a;
        lbl_1_bss_3C10[lbl_1_bss_A].p[1] = *b;
        lbl_1_bss_3C10[lbl_1_bss_A].p[2] = *c;
        lbl_1_bss_40E[lbl_1_bss_A] = *color;
        lbl_1_bss_A++;
    }
}

void fn_1_229C(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color)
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

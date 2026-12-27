#include "dolphin.h"
#include "math.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/actman.h"
#include "game/mg/colman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/esprite.h"
#include "game/wipe.h"
#include "string.h"

#include "REL/m575dll.h"


typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_21C(s16 mode, s16 frameNo);
void fn_1_280(s16 mode, s16 frameNo);
void fn_1_2DC(s16 mode, s16 frameNo);
void fn_1_334(s16 mode, s16 frameNo);
void fn_1_444(s16 mode, s16 frameNo);
void fn_1_4A0(s16 mode, s16 frameNo);
void fn_1_4EC(void *mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_660(s32 streamNo, s32 speed);
s32 fn_1_6B0(s16 streamId);
void fn_1_6D8(s16 streamId);
void fn_1_730(M575Game *game, OMOBJMAN *objman);
void fn_1_C5C(M575Game *game);
s32 fn_1_D08(M575Game *game, s32 arg1);
s32 fn_1_F14(M575Game *game);
s32 fn_1_F3C(M575Game *game);
s32 fn_1_FEC(M575Game *game);
s32 fn_1_14F0(M575Char *chara);
void fn_1_3880(M575Player *player, s16 index, M575Game *game);
void fn_1_396C(M575Player *player);
s32 fn_1_39E4(M575Player *player);
void fn_1_36E4(Vec *out, f32 t, Vec *p0, Vec *p1, Vec *p2, Vec *p3);
f32 fn_1_37A4(f32 t, f32 p0, f32 p1, f32 p2, f32 p3);
f32 fn_1_30CC(f32 start, f32 end, f32 t);

void MgActorColMaskSet(MGACTOR *actorP, u32 mask); // TODO(shared header): game/mg/actman.h

// m575.c's own functions (defined below, no earlier prototype)
s32 _prolog(void);
void _epilog(void);
void fn_1_580(s32 seNo, s32 speed);
void fn_1_5B0(s32 seNo, s16 pan);
void fn_1_5E0(Vec *pos, Vec *heading, f32 sndDist, f32 sndSpeed, f32 startDis, f32 frontSurDis, f32 backSurDis);
void fn_1_638(s16 streamId);
void fn_1_690(void);
void fn_1_700(s16 streamId, s16 chanNo);
void fn_1_1C00(M575Game *volatile game);
void fn_1_1C28(HU3DMODEL *modelP, Mtx mtx);
void fn_1_2A38(Vec *a, Vec *b, GXColor *color);
void fn_1_2B10(Vec *a, Vec *b, Vec *c, GXColor *color);
void fn_1_2C1C(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color);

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

static s32 lbl_1_data_0 = 1;
static MGSEQ_PARAM lbl_1_data_4 = {
    0x1E,
    0,
    fn_1_E8,
    fn_1_1C0,
    fn_1_21C,
    fn_1_2DC,
    fn_1_334,
    fn_1_444,
    fn_1_4A0,
    (MGSEQ_FUNC)fn_1_4EC,
    fn_1_164,
};
static Vec lbl_1_data_30 = { 0.0f, 5000.0f, 10.0f };
static Vec lbl_1_data_3C = { 0.0f, 1.0f, 0.0f };
static Vec lbl_1_data_48 = { 0.0f, 0.0f, 0.0f };

M575Game *lbl_1_bss_0;
static OMOBJMAN *lbl_1_bss_4;
u16 lbl_1_bss_8;
u16 lbl_1_bss_A;
u16 lbl_1_bss_C;
GXColor lbl_1_bss_E[0x100];
GXColor lbl_1_bss_40E[0x100];
GXColor lbl_1_bss_80E[0x100];
// lbl_1_bss_C10: quads, lbl_1_bss_3C10: triangles, lbl_1_bss_6010: lines
typedef struct M575DbgQuad_s {
    Vec p[4];
} M575DbgQuad; // size 0x30

typedef struct M575DbgTri_s {
    Vec p[3];
} M575DbgTri; // size 0x24

typedef struct M575DbgLine_s {
    Vec p[2];
} M575DbgLine; // size 0x18

M575DbgQuad lbl_1_bss_C10[0x100];
M575DbgTri lbl_1_bss_3C10[0x100];
M575DbgLine lbl_1_bss_6010[0x100];

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_280);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M575Game *game;

    game = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x2614, 0x10000000);
    memset(lbl_1_bss_0, 0, 0x2614);
    fn_1_730(game, lbl_1_bss_4);
    game->state = 0;
    MgSeqModeNext();
}

void fn_1_164(s16 mode, s16 frameNo)
{
    M575Game *game;

    game = lbl_1_bss_0;
    fn_1_C5C(game);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_F14(game) != 0) {
        MgSeqModeNext();
    }
    game->state = 1;
    fn_1_D08(game, 0);
}

void fn_1_21C(s16 mode, s16 frameNo)
{
    s16 mesId;
    M575Game *game = lbl_1_bss_0;

    mesId = MgSeqGameMesIdGet();
    if (game->bgmId < 0) {
        game->bgmId = fn_1_6B0(0x35);
    }
    game->state = 2;
    fn_1_D08(game, 0);
}

void fn_1_280(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    fn_1_F3C(game);
    game->state = 3;
    fn_1_D08(game, 0);
    lbl_1_data_0 = 1;
}

void fn_1_2DC(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    game->stopFlag = 1;
    game->state = 4;
    if (fn_1_D08(game, 1) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_334(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;
    s32 i;
    s32 j;
    M575Player *player;
    M575Char *chara;
    s16 mesId;

    if (lbl_1_data_0 != 0) {
        for (i = 0; i < 2; i++) {
            player = &game->players[i];
            for (j = 0; j < 2; j++) {
                chara = &player->chara[j];
                chara->padOn = 0;
                chara->com.enable = 0;
            }
        }
        lbl_1_data_0 = 0;
        game->step = 0;
    }
    mesId = MgSeqGameMesIdGet();
    if (game->bgmId >= 0 && (GameMesStatGet(mesId) & 0x10) != 0) {
        fn_1_660(game->bgmId, 100);
        game->bgmId = -1;
    }
    game->stopFlag = 0;
    game->state = 5;
    fn_1_D08(game, 0);
}

void fn_1_444(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    MgSeqModeChangeOff();
    if (fn_1_FEC(game) != 0) {
        MgSeqModeNext();
    }
    game->state = 6;
    fn_1_D08(game, 0);
}

void fn_1_4A0(s16 mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    MgSeqModeChangeOff();
    MgSeqModeNext();
    game->state = 7;
    fn_1_D08(game, 0);
}

void fn_1_4EC(void *mode, s16 frameNo)
{
    M575Game *game = lbl_1_bss_0;

    game->state = 8;
    fn_1_D08(game, 0);
}

s32 fn_1_530(s32 sfx)
{
    return HuAudFXPlay(sfx);
}

void fn_1_558(s32 sfx)
{
    HuAudFXStop(sfx);
}

void fn_1_580(s32 seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_5B0(s32 seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_5E0(Vec *pos, Vec *heading, f32 sndDist, f32 sndSpeed, f32 startDis, f32 frontSurDis, f32 backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

void fn_1_638(s16 streamId)
{
    HuAudSStreamPlay(streamId);
}

void fn_1_660(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

#pragma dont_inline on
void fn_1_690(void)
{
    HuAudAllStop();
}
#pragma dont_inline reset

s32 fn_1_6B0(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

#pragma dont_inline on
void fn_1_6D8(s16 streamId)
{
    HuAudJinglePlay(streamId);
}
#pragma dont_inline reset

void fn_1_700(s16 streamId, s16 chanNo)
{
    HuAudSStreamChanPlay(streamId, chanNo);
}

void fn_1_730(M575Game *game, OMOBJMAN *objman)
{
    COL_ATTRPARAM attr;
    s16 order[4];
    f32 angle;
    s16 n;
    s32 i;
    M575Player *player;
    M575Char *chara;
    s32 type;

    memset(game, 0, 0x2614);
    game->objman = objman;
    game->timer = 0x708;
    game->mesId = -1;
    game->bgmId = -1;
    game->unk2610 = -1;
    fn_1_3880(&game->players[0], 0, game);
    fn_1_3880(&game->players[1], 1, game);
    game->meshNum = 0;
    game->meshOwner[game->meshNum++] = game->players[0].ten.modelId2;
    game->meshOwner[game->meshNum++] = game->players[1].ten.modelId2;
    ColKill();
    MgActorColMapInit(game->meshOwner, game->meshNum, 0x28);
    n = 0;
    order[0] = 1;
    order[1] = 2;
    order[2] = 3;
    order[3] = 4;
    player = &game->players[0];
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grp == 0) {
            chara = &player->chara[n % 2];
            fn_1_535C(chara, n % 2, i, player);
            order[i] = 0;
            n++;
            if (n >= 2) {
                break;
            }
        }
    }
    if (n < 2) {
        for (i = 0; i < 4; i++) {
            if (order[i] != 0) {
                chara = &player->chara[n % 2];
                fn_1_535C(chara, n % 2, order[i] - 1, player);
                order[i] = 0;
                n++;
                if (n >= 2) {
                    break;
                }
            }
        }
    }
    n = 0;
    player = &game->players[1];
    for (i = 0; i < 4; i++) {
        if (order[i] != 0) {
            chara = &player->chara[n % 2];
            fn_1_535C(chara, n % 2, order[i] - 1, player);
            n++;
        }
    }
    MgActorColMapMaskSet(0, 1);
    MgActorColMapMaskSet(1, 2);
    MgActorColMaskSet(game->players[0].chara[0].mgPlayer->actor, 1);
    MgActorColMaskSet(game->players[0].chara[1].mgPlayer->actor, 1);
    MgActorColMaskSet(game->players[1].chara[0].mgPlayer->actor, 2);
    MgActorColMaskSet(game->players[1].chara[1].mgPlayer->actor, 2);
    angle = 10.0f;
    MgActorColAttrParamGet(&attr, 1);
    attr.maxDot = cos(3.141592653589793 * angle / 180.0);
    MgActorColAttrParamSet(&attr, 1);
    MgActorColAttrParamGet(&attr, 2);
    attr.maxDot = cos(3.141592653589793 * angle / 180.0);
    MgActorColAttrParamSet(&attr, 2);
    Hu3DShadowMultiCreate(45.0f, 20.0f, 80000.0f, 0x11);
    Hu3DShadowMultiTPLvlSet(0.5f, -1);
    Hu3DShadowMultiSizeSet(0xF0, -1);
    Hu3DShadowMultiPosSet(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48, 0x11);
    game->espId2602 = espEntry(0x820018, 0, 0);
    espPriSet(game->espId2602, 0x100);
    espDispOff(game->espId2602);
    if ((frand() & 1) != 0) {
        type = 1;
    } else {
        type = 2;
    }
    game->unk2604 = type;
    game->unk2606[0] = (frand() % 20) + 5;
    if (game->unk2604 == 2) {
        game->unk2606[1] = (frand() % 10) + 0xA + game->unk2606[0];
    }
    fn_1_E478();
    fn_1_EBEC();
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(1, 5, 0x3C);
    Hu3DNoSyncSet(1);
}

void fn_1_C5C(M575Game *game)
{
    s32 i;
    M575Player *player;

    fn_1_E4C8();
    espKill(game->espId2602);
    for (i = 0; i < 2; i++) {
        player = &game->players[i];
        fn_1_55EC(&player->chara[1]);
        fn_1_55EC(&player->chara[0]);
    }
    fn_1_396C(&game->players[0]);
    if (game->mesId >= 0) {
        GameMesKill(game->mesId);
    }
    GameMesClose();
    memset(game, 0, 0x2614);
    fn_1_690();
}

s32 fn_1_D08(M575Game *game, s32 arg1)
{
    s32 ret = 0;
    Vec a;
    Vec b;
    Vec c;
    Vec ofs;

    fn_1_39E4(&game->players[0]);
    fn_1_39E4(&game->players[1]);
    if (MgSeqModeGet() == 2 || MgSeqModeGet() == 3 || MgSeqModeGet() == 4 || MgSeqModeGet() == 5 || MgSeqModeGet() == 6
        || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgActorExec();
    }
    if (MgSeqModeGet() < 4) {
        ofs = *game->players[0].chara[0].pos;
        ofs.x = ofs.y = 0.0f;
        PSVECAdd(&lbl_1_data_30, &ofs, &a);
        PSVECAdd(&lbl_1_data_3C, &ofs, &b);
        PSVECAdd(&lbl_1_data_48, &ofs, &c);
        Hu3DShadowMultiPosSet(&a, &b, &c, 1);
        ofs = *game->players[1].chara[0].pos;
        ofs.x = ofs.y = 0.0f;
        PSVECAdd(&lbl_1_data_30, &ofs, &a);
        PSVECAdd(&lbl_1_data_3C, &ofs, &b);
        PSVECAdd(&lbl_1_data_48, &ofs, &c);
        Hu3DShadowMultiPosSet(&a, &b, &c, 0x10);
    } else if (MgSeqModeGet() == 4) {
        Hu3DShadowMultiPosSet(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48, 0x11);
    }
    if (MgSeqModeGet() == 5 && game->timer != 0) {
        game->timer--;
    }
    game->frameCnt++;
    return ret;
}

s32 fn_1_F14(M575Game *volatile game)
{
#ifdef TARGET_PC
    return fn_1_D00C(game); /* falls off the end on the console: r3 is fn_1_D00C's result, which the caller tests */
#else
    fn_1_D00C(game);
#endif
}

s32 fn_1_F3C(M575Game *volatile game)
{
    s32 i;
    s32 j;
    M575Player *player;
    M575Char *chara;

    for (i = 0; i < 2; i++) {
        player = &game->players[i];
        for (j = 0; j < 2; j++) {
            chara = &player->chara[j];
            fn_1_5C88(chara, 1);
            chara->padOn = 1;
            chara->com.enable = 1;
        }
        fn_1_3D5C(&player->score, 1);
    }
    return 1;
}

s32 fn_1_FEC(M575Game *game)
{
    M575Char *c0;
    M575Char *c1;
    M575Char *c2;
    M575Char *c3;
    M575Score *score0;
    M575Score *score1;
    M575Player *player0;
    M575Player *player1;
    M575Ten *ten0;
    M575Ten *ten1;
    s32 ret;
    s32 done0;
    s32 done1;
    s32 done2;
    s32 done3;

    player0 = &game->players[0];
    player1 = &game->players[1];
    ten0 = &player0->ten;
    ten1 = &player1->ten;
    score0 = &player0->score;
    score1 = &player1->score;
    c0 = &player0->chara[0];
    c1 = &player0->chara[1];
    c2 = &player1->chara[0];
    c3 = &player1->chara[1];
    ret = 0;
    switch (game->step) {
        case 0:
            if (ten0->angle < 3.0f && ten1->angle < 3.0f) {
                c0->state = c1->state = c2->state = c3->state = 0;
                game->step++;
            }
            break;
        case 1:
            done0 = fn_1_14F0(c0);
            done1 = fn_1_14F0(c1);
            done2 = fn_1_14F0(c2);
            done3 = fn_1_14F0(c3);
            if (done0 != 0 && done1 != 0 && done2 != 0 && done3 != 0) {
                game->stepTimer = 0;
                game->step++;
            }
            break;
        case 2:
            if (game->stepTimer++ > 0x1E) {
                game->stepTimer = 0;
                game->step++;
            }
            break;
        case 3:
            if (score0->value != 0) {
                Hu3DMotionShiftSet(c0->modelId, c0->motIds[7], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSet(c1->modelId, c1->motIds[7], 0.0f, 4.0f, 0);
                GWMgCoinSet(c0->slot, score0->value + GWMgCoinGet(c0->slot));
                GWMgCoinSet(c1->slot, score0->value + GWMgCoinGet(c1->slot));
            } else {
                Hu3DMotionShiftSet(c0->modelId, c0->motIds[8], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSet(c1->modelId, c1->motIds[8], 0.0f, 4.0f, 0);
            }
            if (score1->value != 0) {
                Hu3DMotionShiftSet(c2->modelId, c2->motIds[7], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSet(c3->modelId, c3->motIds[7], 0.0f, 4.0f, 0);
                GWMgCoinSet(c2->slot, score1->value + GWMgCoinGet(c2->slot));
                GWMgCoinSet(c3->slot, score1->value + GWMgCoinGet(c3->slot));
            } else {
                Hu3DMotionShiftSet(c2->modelId, c2->motIds[8], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSet(c3->modelId, c3->motIds[8], 0.0f, 4.0f, 0);
            }
            if (score0->value + score1->value != 0) {
                fn_1_6D8(0x79);
            } else {
                fn_1_6D8(0x7B);
                CharLoseVoicePlay(c0->charNo, c1->charNo, c2->charNo, c3->charNo);
            }
            game->stepTimer = 0;
            game->step++;
            break;
        case 4:
            if (++game->stepTimer >= 0xD1) {
                game->stepTimer = 0;
                game->step++;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_14F0(M575Char *chara)
{
    M575Player *player;
    M575Char *other;
    s32 ret;
    f32 mag;
    f32 angle;
    Vec target;
    Vec diff;
    Vec up;

    player = chara->player;
    other = (&player->chara[0] == chara) ? &player->chara[1] : &player->chara[0];
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    ret = 0;
    switch (chara->state) {
        case 0:
            if (chara->grabbed == 0 && other->grabbed == 0 && chara->mgPlayer->mode == 0) {
                fn_1_5C88(chara, 0);
                if (&player->chara[0] == chara) {
                    target = (Vec){ -150.0f, 0.0f, 0.0f };
                } else {
                    target = (Vec){ 150.0f, 0.0f, 0.0f };
                }
                PSVECSubtract(&target, chara->pos, &diff);
                diff.y = 0.0f;
                mag = PSVECMag(&diff);
                if (mag > 16.0f) {
                    Hu3DMotionShiftSet(chara->modelId, chara->motIds[1], 0.0f, 4.0f, 0x40000001);
                    chara->state = 1;
                } else {
                    if ((chara->rot->y >= 0.0f ? chara->rot->y : -chara->rot->y) > 3.0f) {
                        Hu3DMotionShiftSet(chara->modelId, chara->motIds[1], 0.0f, 4.0f, 0x40000001);
                    }
                    chara->state = 2;
                }
            }
            break;
        case 1:
            if (&player->chara[0] == chara) {
                target = (Vec){ -150.0f, 0.0f, 0.0f };
            } else {
                target = (Vec){ 150.0f, 0.0f, 0.0f };
            }
            PSVECSubtract(&target, chara->pos, &diff);
            diff.y = 0.0f;
            mag = PSVECMag(&diff);
            if (mag > 16.0f) {
                PSVECNormalize(&diff, &diff);
                angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
                chara->rot->y = fn_1_30CC(angle, chara->rot->y, 0.5f);
                chara->rot->y = (chara->rot->y > 180.0f) ? chara->rot->y - 360.0f
                                                         : ((chara->rot->y <= -180.0f) ? 360.0f + chara->rot->y : chara->rot->y);
                PSVECScale(&diff, &diff, 8.0f);
                PSVECAdd(chara->pos, &diff, chara->pos);
                if (&player->chara[1] == chara) {
                    PSVECSubtract(chara->pos, other->pos, &diff);
                    diff.y = 0.0f;
                    mag = PSVECMag(&diff);
                    if (mag < 100.0f) {
                        if (diff.x || diff.z) {
                            PSVECNormalize(&diff, &diff);
                        }
                        PSVECScale(&diff, &diff, 100.0f - mag);
                        PSVECAdd(chara->pos, &diff, chara->pos);
                    }
                }
            } else {
                *chara->pos = target;
                chara->state++;
            }
            break;
        case 2:
            if ((chara->rot->y >= 0.0f ? chara->rot->y : -chara->rot->y) > 3.0f) {
                chara->rot->y = fn_1_30CC(0.0f, chara->rot->y, 0.9f);
                chara->rot->y = (chara->rot->y > 180.0f) ? chara->rot->y - 360.0f
                                                         : ((chara->rot->y <= -180.0f) ? 360.0f + chara->rot->y : chara->rot->y);
            } else {
                chara->rot->y = 0.0f;
                Hu3DMotionShiftSet(chara->modelId, chara->motIds[0], 0.0f, 4.0f, 0x40000001);
                chara->state++;
                ret = 1;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_1C00(M575Game *volatile game)
{
    fn_1_E424(game);
}

void fn_1_1C28(HU3DMODEL *modelP, Mtx mtx)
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
    lbl_1_bss_8 = lbl_1_bss_A = lbl_1_bss_C = 0;
}

void fn_1_2A38(Vec *a, Vec *b, GXColor *color)
{
    if (lbl_1_bss_8 < 0x100) {
        lbl_1_bss_6010[lbl_1_bss_8].p[0] = *a;
        lbl_1_bss_6010[lbl_1_bss_8].p[1] = *b;
        lbl_1_bss_80E[lbl_1_bss_8] = *color;
        lbl_1_bss_8++;
    }
}

void fn_1_2B10(Vec *a, Vec *b, Vec *c, GXColor *color)
{
    if (lbl_1_bss_A < 0x100) {
        lbl_1_bss_3C10[lbl_1_bss_A].p[0] = *a;
        lbl_1_bss_3C10[lbl_1_bss_A].p[1] = *b;
        lbl_1_bss_3C10[lbl_1_bss_A].p[2] = *c;
        lbl_1_bss_40E[lbl_1_bss_A] = *color;
        lbl_1_bss_A++;
    }
}

void fn_1_2C1C(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color)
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

void fn_1_2D5C(Quaternion *out, Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
    float dot;
    float s;

    VECCrossProduct(a, b, &cross);
    dot = VECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf(2.0f * (1.0f + dot));
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = s / 2.0f;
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

f32 fn_1_30CC(f32 start, f32 end, f32 t)
{
    f32 result = fmodf(end - start, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(start + (t * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

void fn_1_31E8(M575Spline *spline)
{
    memset(spline, 0, 0x194);
}

void fn_1_3218(M575Spline *spline)
{
    memset(spline, 0, 0x194);
}

void fn_1_3248(M575Spline *spline, Vec pos, s32 weight)
{
    if (spline->count < 20) {
        if (spline->count % 4 == 3) {
            spline->pt[spline->count] = pos;
            spline->weight[spline->count] = 0;
            if (spline->count != 0) {
                spline->cum[spline->count] = spline->cum[spline->count - 1] + spline->weight[spline->count - 1];
            } else {
                spline->cum[spline->count] = 0;
            }
            spline->count++;
        }
        spline->pt[spline->count] = pos;
        spline->weight[spline->count] = weight;
        if (spline->count != 0) {
            spline->cum[spline->count] = spline->cum[spline->count - 1] + spline->weight[spline->count - 1];
        } else {
            spline->cum[spline->count] = 0;
        }
        spline->count++;
    }
}

void fn_1_33C4(Vec *out, M575Spline *spline, s32 t)
{
    s32 i0;
    s32 i1;
    s32 i2;
    s32 i3;
    s32 i;
    s32 n;
    f32 frac;
    Vec result;
    Vec pa;
    Vec pb;
    Vec pc;
    Vec pd;
    Vec *ppd;
    Vec *ppc;
    Vec *ppb;
    Vec *ppa;

    if (spline->count % 4 != 0) {
        n = spline->count;
        for (i = spline->count % 4; i < 4; i++) {
            spline->pt[spline->count] = spline->pt[n - 1];
            spline->cum[spline->count] = spline->cum[n - 1];
            spline->weight[spline->count] = spline->weight[n - 1];
            spline->count++;
        }
    }
    for (i = spline->count - 1; i >= 0; i--) {
        if (spline->cum[i] <= t) {
            i0 = i / 4;
            i0 *= 4;
            i1 = i0 + 1;
            i2 = i1 + 1;
            i3 = i2 + 1;
            break;
        }
    }
    frac = (f32)(t - spline->cum[i0]) / (f32)(spline->cum[i3] - spline->cum[i0]);
    frac = (frac > 1.0f) ? 1.0f : ((frac < 0.0f) ? 0.0f : frac);
    pd = spline->pt[i3];
    ppd = &pd;
    pc = spline->pt[i2];
    ppc = &pc;
    pb = spline->pt[i1];
    ppb = &pb;
    pa = spline->pt[i0];
    ppa = &pa;
    fn_1_36E4(&result, frac, ppa, ppb, ppc, ppd);
    *out = result;
}

void fn_1_36E4(Vec *out, f32 t, Vec *p0, Vec *p1, Vec *p2, Vec *p3)
{
    Vec v;

    v.x = fn_1_37A4(t, p0->x, p1->x, p2->x, p3->x);
    v.y = fn_1_37A4(t, p0->y, p1->y, p2->y, p3->y);
    v.z = fn_1_37A4(t, p0->z, p1->z, p2->z, p3->z);
    *out = v;
}

f32 fn_1_37A4(f32 t, f32 p0, f32 p1, f32 p2, f32 p3)
{
    f32 result;

    result = (p3 * (t * (t * t))) + ((p2 * ((1.0f - t) * (3.0f * t * t))) + ((p0 * ((1.0f - t) * ((1.0f - t) * (1.0f - t)))) + (p1 * ((1.0f - t) * (3.0f * t * (1.0f - t))))));
    return result;
}

void fn_1_3880(M575Player *player, s16 index, M575Game *volatile game)
{
    M575Ten *ten;
    s32 side;

    ten = &player->ten;
    memset(player, 0, 0x12E0);
    player->game = game;
    player->index = index;
    fn_1_9250(&player->light, (s32)player);
    fn_1_851C(&player->camera, index, player);
    fn_1_3DE0(&player->stage, player);
    if (index != 0) {
        side = 1;
    } else {
        side = 0;
    }
    fn_1_3A7C(&player->score, side, (s32)player);
    fn_1_4BCC(&player->ten, player);
    fn_1_9BC8(&player->tubo, player);
    fn_1_C464(&player->jugem, player);
    fn_1_AEF0(&player->coin, player);
    CharEffectLayerSet(4);
}

void fn_1_396C(M575Player *player)
{
    fn_1_B074(&player->coin);
    fn_1_C5E0(&player->jugem);
    fn_1_9E8C(&player->tubo);
    fn_1_4E98(&player->ten);
    fn_1_3CD8(&player->score);
    fn_1_4360(&player->stage);
    fn_1_8778(&player->camera);
    fn_1_92C8(&player->light);
    memset(player, 0, 0x12E0);
}

s32 fn_1_39E4(M575Player *player)
{
    M575Game *game;
    M575Ten *ten;
    s32 ret;

    game = player->game;
    ten = &player->ten;
    fn_1_4EF0(&player->ten);
    fn_1_562C(&player->chara[0]);
    fn_1_562C(&player->chara[1]);
    fn_1_3D28(&player->score);
    fn_1_9EE4(&player->tubo);
    fn_1_C630(&player->jugem);
    fn_1_B0E8(&player->coin);
    fn_1_442C(&player->stage);
    fn_1_87A8(&player->camera);
    fn_1_931C(&player->light);
    ret = 0;
    return ret;
}

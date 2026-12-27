#define _MATH_H
#define HU_ORIG_Hu3D_NOPROTO // original has no prototype for Hu3D3Dto2D (implicit int)
#include "game/charman.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "string.h"

#include "REL/m575dll.h"

double __fabs(double);
extern inline double fabs(double x)
{
    return __fabs(x);
}
extern inline float fabsf(float x)
{
    return fabs(x);
}

void fn_1_5C88(M575Char *chara, s32 arg1);
static void fn_1_5CD8(MGACTOR *actor);
static int fn_1_5FC8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
static void fn_1_61CC(MGPLAYER *player);

M575Char *lbl_1_bss_7810[4];

static MGPLAYER_MODE_FUNC lbl_1_data_58[MGPLAYER_MODE_MAX] = {
    fn_1_61CC,
};

static u32 lbl_1_data_A0[13][9] = {
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C002B, 0x008C005A, 0x008C0006, 0x008C0007 },
    { 0x00330000, 0x00330001, 0x00330002, 0x00330003, 0x00330004, 0x0033002B, 0x0033005A, 0x00330006, 0x00330007 },
    { 0x00B70000, 0x00B70001, 0x00B70002, 0x00B70003, 0x00B70004, 0x00B7002B, 0x00B7005A, 0x00B70006, 0x00B70007 },
    { 0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED0003, 0x00ED0004, 0x00ED002B, 0x00ED005A, 0x00ED0006, 0x00ED0007 },
    { 0x00E60000, 0x00E60001, 0x00E60002, 0x00E60003, 0x00E60004, 0x00E6002B, 0x00E6005A, 0x00E60006, 0x00E60007 },
    { 0x00170000, 0x00170001, 0x00170002, 0x00170003, 0x00170004, 0x0017002B, 0x0017005A, 0x00170006, 0x00170007 },
    { 0x00E00000, 0x00E00001, 0x00E00002, 0x00E00003, 0x00E00004, 0x00E0002B, 0x00E0005A, 0x00E00006, 0x00E00007 },
    { 0x002D0000, 0x002D0001, 0x002D0002, 0x002D0003, 0x002D0004, 0x002D002B, 0x002D005A, 0x002D0006, 0x002D0007 },
    { 0x00C90000, 0x00C90001, 0x00C90002, 0x00C90003, 0x00C90004, 0x00C9002B, 0x00C9005A, 0x00C90006, 0x00C90007 },
    { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B0002B, 0x00B0005A, 0x00B00006, 0x00B00007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C002B, 0x008C005A, 0x008C0006, 0x008C0007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C002B, 0x008C005A, 0x008C0006, 0x008C0007 },
    { 0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C002B, 0x008C005A, 0x008C0006, 0x008C0007 },
};

void fn_1_535C(M575Char *chara, s16 side, s16 slot, M575Player *player)
{
    MGACTOR_PARAM param;
    M575CameraData *camera;
    s32 i;
    f32 x;

    camera = &player->camera;
    memset(chara, 0, 0xCC);
    chara->player = player;
    chara->side = side;
    chara->slot = slot;
    chara->charNo = GwPlayerConf[chara->slot].charNo;
    chara->padOn = 0;
    chara->height = CharModelHeightGet(chara->charNo);
    chara->dist = 150.0f;
    lbl_1_bss_7810[slot] = chara;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = chara->slot;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_5FC8;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_5CD8;
    param.correctHookParam = (int)chara;
    chara->mgPlayer = MgPlayerCreate(chara->slot, &param, 4, camera->cameraBit, 3, NULL);
    chara->modelId = chara->mgPlayer->actor->mdlId;
    chara->pos = &Hu3DData[chara->modelId].pos;
    chara->rot = &Hu3DData[chara->modelId].rot;
    Hu3DModelCameraSet(chara->modelId, camera->cameraBit);
    for (i = 0; i < 9; i++) {
        chara->motIds[i] = CharMotionCreate(chara->charNo, lbl_1_data_A0[chara->charNo][i]);
    }
    MgPlayerModeFuncSet(chara->mgPlayer, lbl_1_data_58);
    Hu3DModelShadowSet(chara->modelId);
    *chara->pos = (Vec){ 0.0f, 0.0f, 0.0f };
    if ((side & 1) != 0) {
        x = 150.0f;
    } else {
        x = -150.0f;
    }
    chara->pos->x = x;
    MgActorPosSet(chara->mgPlayer->actor, chara->pos);
    fn_1_6630(&chara->com, chara);
}

void fn_1_55EC(M575Char *chara)
{
    fn_1_675C(&chara->com);
    memset(chara, 0, 0xCC);
}

s32 fn_1_562C(M575Char *chara)
{
    Mtx mtx;
    Vec work;
    Vec pushCopy;
    Vec scr;
    f32 t;
    M575Player *player;
    M575Com *com;
    M575Jugem *jugem;
    M575Char *other;
    M575Ten *ten;
    M575Game *game;
    M575Rigid *rigid;

    player = chara->player;
    ten = &player->ten;
    game = player->game;
    com = &chara->com;
    jugem = &player->jugem;
    rigid = &ten->rigid;
    other = chara == &player->chara[0] ? &player->chara[1] : &player->chara[0];
    if (com->active != 0) {
        fn_1_678C(com);
        MgPlayerPadSet(chara->mgPlayer, com->stkX, com->stkY, com->btnDown, com->btn);
    }
    if (chara->padOn == 0) {
        MgPlayerPadSet(chara->mgPlayer, 0, 0, 0, 0);
    }
    if (chara->mgPlayer->mode == 1) {
        chara->fallen = 1;
    }
    if (chara->fallen != 0 && chara->fallenTimer < 0x3C) {
        chara->fallenTimer++;
    }
    PSMTXCopy(rigid->rotInv, mtx);
    PSMTXMultVec(mtx, chara->pos, &work);
    work.x *= -1.0f;
    work.z *= -1.0f;
    PSVECSubtract(&work, ten->modelPos, &work);
    chara->rel = work;
    work.y = 0.0f;
    chara->dist = PSVECMag(&work);
    if (chara->mgPlayer->mode == 1 || chara->mgPlayer->mode == 2) {
        chara->airborne = 1;
    } else {
        chara->airborne = 0;
        chara->landing = 0;
    }
    if (chara->airborne != 0) {
        if (chara->prevVelY >= 0.0f && chara->mgPlayer->actor->velY < 0.0f) {
            chara->landing = 1;
        }
    } else {
        chara->landing = 0;
    }
    pushCopy = chara->push;
    if (pushCopy.x || pushCopy.y || pushCopy.z) {
        MgActorPosGet(chara->mgPlayer->actor, &work);
        work.x += 0.6f * pushCopy.x;
        work.y += 0.6f * pushCopy.y;
        work.z += 0.6f * pushCopy.z;
        MgActorPosSet(chara->mgPlayer->actor, &work);
        MgActorPosGet(other->mgPlayer->actor, &work);
        work.x -= 0.4f * pushCopy.x;
        work.y -= 0.4f * pushCopy.y;
        work.z -= 0.4f * pushCopy.z;
        MgActorPosSet(other->mgPlayer->actor, &work);
        PSVECScale(&chara->push, &chara->push, 0.8f);
    }
    if (chara->rel.y < -25.0f && chara->grabbed == 0) {
        fn_1_5C88(chara, 0);
        Hu3DMotionShiftSet(chara->modelId, chara->motIds[5], 0.0f, 4.0f, 0x40000001);
        chara->fallVel = chara->mgPlayer->actor->velY / 100.0f;
        chara->fallVel = chara->fallVel > 0.0f ? 0.0f : chara->fallVel;
        chara->grabbed = 1;
    }
    if (chara->rel.y < -25.0f && (jugem->carrying == 0 || jugem->carried != chara)) {
        Hu3DModelShadowDispOff(chara->modelId);
    } else {
        Hu3DModelShadowDispOn(chara->modelId);
    }
    if (chara->grabbed != 0) {
        fn_1_CFE4(jugem, chara);
        if (jugem->carrying == 0 || jugem->carried != chara) {
            chara->fallVel -= 1.5f;
            if (chara->fallVel < -225.0f) {
                chara->fallVel = -225.0f;
            }
            chara->pos->y += chara->fallVel;
        }
        if (chara->pos->y < -3000.0f) {
            chara->pos->y = -3000.0f;
        }
    }
    chara->prevVelY = chara->mgPlayer->actor->velY;
    chara->frame++;
    if (game->state >= 4) {
        Hu3D3Dto2D(chara->pos, player->camera.cameraBit, &scr);
        t = 2.0f * ((scr.x / 576.0f) - 0.5f);
        t = player->index == 0 ? 48.0f + (16.0f * t) : 80.0f + (16.0f * t);
        CharModelVoicePanSet(chara->charNo, (s16)t);
    } else {
        CharModelVoicePanSet(chara->charNo, 0x40);
    }
    return 0;
}

void fn_1_5C88(M575Char *chara, s32 arg1)
{
    if (arg1 != 0) {
        MgPlayerPauseOff(chara->mgPlayer, chara->pos);
        return;
    }
    MgPlayerPauseOn(chara->mgPlayer);
}

static void fn_1_5CD8(MGACTOR *actor)
{
    Vec force;
    M575Char *chara;
    M575Player *player;
    M575Game *game;
    M575Ten *ten;
    M575Rigid *rigid;
    s16 mesh;
    f32 t;
    f32 m;
    f32 mag;
    f32 angle;

    chara = (M575Char *)actor->correctHookParam;
    player = chara->player;
    game = player->game;
    ten = &player->ten;
    rigid = &ten->rigid;
    mesh = actor->colMesh;
    if (game->meshOwner[mesh] == ten->modelId2) {
        angle = ten->angle;
        t = angle / 30.0f;
        t *= 0.5f + (0.5f * t);
        t = t > 1.0f ? 1.0f : (t < 0.3f ? 0.3f : t);
        mag = PSVECMag(&chara->rel);
        m = mag / 400.0f;
        m = m > 1.0f ? 1.0f : (m < 0.0f ? 0.0f : m);
        m = m < 0.3f ? 0.1f : (m < 0.5f ? 0.2f : (m < 0.7f ? 0.6f : 1.0f)); // result unused in the original
        if (game->state < 5) {
            force.x = 0.0f;
            force.y = -0.0001f * t;
            force.z = 0.0f;
            fn_1_9B58(rigid, &force, chara->pos);
            ten->unk1C = 4;
        }
    }
}

static int fn_1_5FC8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    Vec diff;
    M575Game *game;
    M575Char *charA;
    M575Char *c0;
    M575Char *c1;
    M575Char *c2;
    M575Char *c3;
    M575Char *charB;

    game = lbl_1_bss_0;
    c0 = lbl_1_bss_7810[0];
    c1 = lbl_1_bss_7810[1];
    c2 = lbl_1_bss_7810[2];
    c3 = lbl_1_bss_7810[3];
    charA = (a->paramB == 0) ? c0 : ((a->paramB == 1) ? c1 : ((a->paramB == 2) ? c2 : c3));
    charB = (b->paramB == 0) ? c0 : ((b->paramB == 1) ? c1 : ((b->paramB == 2) ? c2 : c3));
    if (charA->landing != 0 && charA->mgPlayer->actor->velY > 0.0f) {
        charA->mgPlayer->actor->velY = 0.0f;
        MgPlayerModeSet(charA->mgPlayer, 2);
        charA->mgPlayer->actor->forceB.x = 0.0f;
        charA->mgPlayer->actor->forceB.z = 0.0f;
        charA->mgPlayer->actor->rotY = charA->rot->y;
        PSVECSubtract(charA->pos, charB->pos, &diff);
        diff.y = 0.0f;
        charA->push.x = 0.2f * diff.x;
        charA->push.y = 0.0f;
        charA->push.z = 0.2f * diff.z;
    }
    return 1;
}

static void fn_1_61CC(MGPLAYER *player)
{
    f32 spd2;
    M575Game *game;
    M575Ten *ten;
    M575Char *chara;
    M575Char *c0;
    M575Char *c1;
    M575Char *c2;
    M575Char *c3;
    M575Player *pl;

    game = lbl_1_bss_0;
    c0 = lbl_1_bss_7810[0];
    c1 = lbl_1_bss_7810[1];
    c2 = lbl_1_bss_7810[2];
    c3 = lbl_1_bss_7810[3];
    chara = (c1->mgPlayer == player) ? c1 : ((c2->mgPlayer == player) ? c2 : ((c3->mgPlayer == player) ? c3 : c0));
    pl = chara->player;
    ten = &pl->ten;
    if ((player->actor->colGroundAttr & 0x407F) != 0) {
        if (MgPlayerAttrCheck(player, 1) == 0 && (HuPadBtnDown[player->padNo] & 0x100) != 0) {
            if ((player->actionFlag & 2) != 0) {
                MgPlayerModeSet(player, 1);
            }
        } else if (MgPlayerAttrCheck(player, 1) == 0 && (HuPadBtnDown[player->padNo] & 0x200) != 0) {
            if ((player->actionFlag & 4) != 0) {
                MgPlayerModeSet(player, 3);
            }
        } else if ((player->actionFlag & 1) != 0) {
            spd2 = (player->actor->vel.x * player->actor->vel.x) + (player->actor->vel.z * player->actor->vel.z);
            if (spd2 > 25.0f) {
                if (player->motNo != 2) {
                    CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 0.0f, 5.0f, 0x40000001);
                    player->motNo = 2;
                }
                if (ten->angle > 25.0f) {
                    Hu3DMotionSpeedSet(chara->modelId, 2.0f);
                    if ((game->frameCnt & 1) != 0) {
                        CharModelCryCreate(chara->charNo, 30.0f, 0.8f);
                    }
                } else {
                    Hu3DMotionSpeedSet(chara->modelId, 1.0f);
                }
            } else if (spd2 > 0.001) {
                if (player->motNo != 1) {
                    CharMotionShiftSet(player->charNo, player->omObj->mtnId[1], 0.0f, 5.0f, 0x40000001);
                    player->motNo = 1;
                }
                if (ten->angle > 25.0f) {
                    Hu3DMotionSpeedSet(chara->modelId, 2.0f);
                    if ((game->frameCnt & 1) != 0) {
                        CharModelCryCreate(chara->charNo, 30.0f, 0.8f);
                    }
                } else {
                    Hu3DMotionSpeedSet(chara->modelId, 1.0f);
                }
            } else {
                if (player->motNo != 0) {
                    CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, 0x40000001);
                    player->motNo = 0;
                }
                Hu3DMotionSpeedSet(chara->modelId, 1.0f);
            }
        }
    } else if (fabsf(player->actor->velY) > 2000.0f) {
        MgPlayerModeSet(player, 2);
    }
}

#include "dolphin.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m510dll.h"

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
s32 fn_1_5B4(s32 seNo);
void fn_1_5DC(s32 seNo);
M510BallItem *fn_1_52B0(M510Ball *ball, Vec *pos, s16 kind);

void fn_1_47C4(M510Pitch *pitch, M510Player *player);
void fn_1_49A4(M510Pitch *pitch);
void fn_1_49F4(M510Pitch *pitch);

static Vec lbl_1_data_320 = { -50.0f, 0.0f, 0.0f };
static Vec lbl_1_data_32C = { 0.0f, 75.0f, 0.0f };
static Vec lbl_1_data_338 = { 0.0f, -50.0f, -15.0f };
// wind-up / release / follow-through times per pitch type, three groups of 5 (indexed by type + 5, + 10, + 15)
static s16 lbl_1_data_344[0x14] = {
    0,
    0,
    0,
    0,
    0,
    0x3C,
    0x14,
    0x1E,
    0x28,
    0,
    5,
    5,
    5,
    5,
    0,
    0x1E,
    0x28,
    0x1E,
    0x14,
    0,
};

// NONMATCHING: register allocation / stack layout only
void fn_1_47C4(M510Pitch *pitch, M510Player *player)
{
    M510Game *game;
    M510Camera *camera;
    s16 mdl;

    game = player->game;
    camera = &game->camera;
    memset(pitch, 0, 0x3C);
    pitch->player = player;
    mdl = Hu3DModelCreateData(0x440000);
    pitch->mdlA = mdl;
    Hu3DModelPosSet(mdl, lbl_1_data_320.x, lbl_1_data_320.y, lbl_1_data_320.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    pitch->mtnA = Hu3DJointMotionData(mdl, 0x440016);
    Hu3DMotionSet(mdl, pitch->mtnA);
    Hu3DModelAttrSet(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x440001);
    pitch->mdlB = mdl;
    Hu3DModelPosSet(mdl, lbl_1_data_32C.x, lbl_1_data_32C.y, lbl_1_data_32C.z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    pitch->type = 2;
    pitch->sfxId = -1;
}

void fn_1_49A4(M510Pitch *pitch)
{
    Hu3DModelKill(pitch->mdlB);
    Hu3DMotionKill(pitch->mtnA);
    Hu3DModelKill(pitch->mdlA);
    memset(pitch, 0, 0x3C);
}

void fn_1_49F4(M510Pitch *pitch)
{
    Mtx rotMtx;
    Vec pos;
    M510Player *player;
    M510Ball *ball;
    M510BallItem *item;
    float t;

    player = pitch->player;
    ball = &player->ball;
    switch (pitch->state) {
        case 0:
            if (pitch->request != 0) {
                pitch->request = 0;
                pitch->timer = 0;
                pitch->state = 1;
            }
            break;
        case 1:
            item = fn_1_52B0(&player->ball, &player->pitch.hand, pitch->type);
            if (player->idx == 0) {
                pitch->sfxId = fn_1_5B4(0x69B);
            }
            pitch->state = 2;
            break;
        case 2:
            t = (float)pitch->timer / (float)(&lbl_1_data_344[pitch->type])[5];
            t = M510_CLAMP(t, 0.0f, 1.0f);
            pitch->rot = 90.0f * t;
            if (pitch->timer++ > (&lbl_1_data_344[pitch->type])[5]) {
                pitch->timer = 0;
                pitch->state = 3;
            }
            break;
        case 3:
            pitch->state = 4;
            if (pitch->sfxId >= 0) {
                fn_1_5DC(pitch->sfxId);
                pitch->sfxId = -1;
            }
            // fall through
        case 4:
            t = (float)pitch->timer / (float)(&lbl_1_data_344[pitch->type])[10];
            t = M510_CLAMP(t, 0.0f, 1.0f);
            pitch->rot = 90.0f + 180.0f * t;
            if (pitch->timer++ > (&lbl_1_data_344[pitch->type])[10]) {
                pitch->timer = 0;
                pitch->state = 5;
            }
            break;
        case 5:
            t = (float)pitch->timer / (float)(&lbl_1_data_344[pitch->type])[15];
            t = M510_CLAMP(t, 0.0f, 1.0f);
            pitch->rot = 270.0f + 90.0f * t;
            if (pitch->timer++ > (&lbl_1_data_344[pitch->type])[15]) {
                pitch->timer = 0;
                pitch->state = 0;
            }
            break;
    }
    pos = pitch->pos;
    Hu3DModelPosSet(pitch->mdlA, pos.x + lbl_1_data_320.x, pos.y + lbl_1_data_320.y, pos.z + lbl_1_data_320.z);
    Hu3DModelPosSet(pitch->mdlB, pos.x + lbl_1_data_32C.x, pos.y + lbl_1_data_32C.y, pos.z + lbl_1_data_32C.z);
    pitch->rot = M510_ANGLE(pitch->rot);
    Hu3DModelRotSet(pitch->mdlB, pitch->rot, 0.0f, 0.0f);
    PSMTXRotRad(rotMtx, 'X', 0.017453292f * pitch->rot);
    PSMTXMultVec(rotMtx, &lbl_1_data_338, &pos);
    pitch->hand.x = pitch->pos.x + (pos.x + lbl_1_data_32C.x);
    pitch->hand.y = pitch->pos.y + (pos.y + lbl_1_data_32C.y);
    pitch->hand.z = pitch->pos.z + (pos.z + lbl_1_data_32C.z);
}

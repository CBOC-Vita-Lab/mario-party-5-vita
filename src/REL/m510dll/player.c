#include "dolphin.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m510dll.h"

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
void fn_1_3DC8(M510PlayerModel *model, s16 slot, M510Player *player);
void fn_1_4284(M510PlayerModel *model);
s32 fn_1_4328(M510PlayerModel *model);
void fn_1_47C4(M510Pitch *pitch, M510Player *player);
void fn_1_49A4(M510Pitch *pitch);
void fn_1_49F4(M510Pitch *pitch);
void fn_1_509C(M510Ball *ball, M510Player *player);
void fn_1_51B4(M510Ball *ball);
void fn_1_5230(M510Ball *ball);
void fn_1_CE04(M510Score *score, u16 type, s16 slot);
void fn_1_D1AC(M510Score *score);
void fn_1_D234(M510Score *score);

void fn_1_3A64(M510Player *player, s16 idx, M510Game *game);
void fn_1_3CCC(M510Player *player);
s32 fn_1_3D34(M510Player *player);

static Vec lbl_1_data_110[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
    { 600.0f, 0.0f, 0.0f },
    { 900.0f, 0.0f, 0.0f },
};

void fn_1_3A64(M510Player *player, s16 idx, M510Game *game)
{
    Vec pos;
    s16 mdl;
    M510Game *g;
    M510Camera *camera;

    g = game;
    camera = &g->camera;
    memset(player, 0, 0x880);
    player->game = game;
    player->idx = idx;
    fn_1_47C4(&player->pitch, player);
    player->pitch.pos = lbl_1_data_110[idx];
    player->pitch.pos.z += -250.0f;
    fn_1_509C(&player->ball, player);
    fn_1_3DC8(&player->model, idx, player);
    fn_1_CE04(&player->score, 0, idx);
    pos = lbl_1_data_110[idx];
    pos.x -= 130.0f;
    pos.z = 1300.0f;
    player->model.pos = pos;
    CharEffectLayerSet(4);
    mdl = Hu3DModelCreateData(0x44000E);
    player->mdlId = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelScaleSet(mdl, 8.0f, 8.0f, 8.0f);
    player->mtnId = Hu3DJointMotionData(mdl, 0x44001F);
    Hu3DMotionSet(mdl, player->mtnId);
    Hu3DMotionSpeedSet(mdl, 2.5f);
    Hu3DModelAttrReset(mdl, 0x40000001);
}

void fn_1_3CCC(M510Player *player)
{
    Hu3DMotionKill(player->mtnId);
    Hu3DModelKill(player->mdlId);
    fn_1_D1AC(&player->score);
    fn_1_4284(&player->model);
    fn_1_51B4(&player->ball);
    fn_1_49A4(&player->pitch);
    memset(player, 0, 0x880);
}

s32 fn_1_3D34(M510Player *player)
{
    float maxTime;

    fn_1_49F4(&player->pitch);
    fn_1_4328(&player->model);
    fn_1_D234(&player->score);
    fn_1_5230(&player->ball);
    if (player->unk87C != 0) {
        maxTime = Hu3DMotionMaxTimeGet(player->mdlId);
        if (Hu3DMotionTimeGet(player->mdlId) >= maxTime) {
            Hu3DModelAttrSet(player->mdlId, 1);
            player->unk87C = 0;
        }
    }
    return 0;
}

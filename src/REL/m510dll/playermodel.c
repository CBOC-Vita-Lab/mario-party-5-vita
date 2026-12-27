#include "dolphin.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "string.h"

#include "REL/m510dll.h"

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
s32 fn_1_5B4(s32 seNo);
void fn_1_8184(M510Input *input, s32 slot, M510PlayerModel *model);
void fn_1_81F4(M510Input *input);
void fn_1_8234(M510Input *input);

void fn_1_3DC8(M510PlayerModel *model, s16 slot, M510Player *player);
void fn_1_4284(M510PlayerModel *model);
s32 fn_1_4328(M510PlayerModel *model);
void fn_1_4770(M510PlayerModel *model);

static u32 lbl_1_data_140[13][7] = {
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0072, 0x8C0073, 0x8C0006, 0x8C0031 },
    { 0x330000, 0x330001, 0x330002, 0x330072, 0x330073, 0x330006, 0x330031 },
    { 0xB70000, 0xB70001, 0xB70002, 0xB70072, 0xB70073, 0xB70006, 0xB70031 },
    { 0xED0000, 0xED0001, 0xED0002, 0xED0072, 0xED0073, 0xED0006, 0xED0031 },
    { 0xE60000, 0xE60001, 0xE60002, 0xE60072, 0xE60073, 0xE60006, 0xE60031 },
    { 0x170000, 0x170001, 0x170002, 0x170072, 0x170073, 0x170006, 0x170031 },
    { 0xE00000, 0xE00001, 0xE00002, 0xE00072, 0xE00073, 0xE00006, 0xE00031 },
    { 0x2D0000, 0x2D0001, 0x2D0002, 0x2D0072, 0x2D0073, 0x2D0006, 0x2D0031 },
    { 0xC90000, 0xC90001, 0xC90002, 0xC90072, 0xC90073, 0xC90006, 0xC90031 },
    { 0xB00000, 0xB00001, 0xB00002, 0xB00072, 0xB00073, 0xB00006, 0xB00031 },
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0072, 0x8C0073, 0x8C0006, 0x8C0031 },
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0072, 0x8C0073, 0x8C0006, 0x8C0031 },
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C0072, 0x8C0073, 0x8C0006, 0x8C0031 },
};

static float lbl_1_data_2AC[0x10] = {
    -113.176f,
    -88.14909f,
    -52.90621f,
    -16.67476f,
    26.3934f,
    69.22196f,
    101.1403f,
    127.9546f,
    151.4606f,
    171.4761f,
    -172.7292f,
    -161.7649f,
    -155.779f,
    -155.779f,
    -155.779f,
    -155.779f,
};

static float lbl_1_data_2EC[0xC] = {
    -154.6163f,
    -159.2135f,
    -172.7292f,
    165.2307f,
    136.154f,
    101.1403f,
    55.91046f,
    -3.053231f,
    -52.90621f,
    -100.0638f,
    -100.0638f,
    -100.0638f,
};

// NONMATCHING: register allocation / stack layout only, extra float local / var in original
void fn_1_3DC8(M510PlayerModel *model, s16 slot, M510Player *player)
{
    M510Game *game;
    M510Camera *camera;
    OMOBJ *obj = NULL;
    s16 mdl;
    u16 i;
    char *hook;

    game = player->game;
    camera = &game->camera;
    memset(model, 0, 0x110);
    model->player = player;
    model->slot = slot;
    model->grp = GwPlayerConf[model->slot].grp;
    model->charNo = GwPlayerConf[model->slot].charNo;
    obj = omAddObjEx(game->objman, 0x64, 1, 7, -1, NULL);
    model->obj = obj;
    model->enable = 0;
    mdl = CharModelCreate(model->charNo, 1);
    model->mdlId = mdl;
    *obj->mdlId = mdl;
    Hu3DModelShadowSet(mdl);
    CharModelStepFxSet(model->charNo, 0);
    CharEffectLayerSet(4);
    for (i = 0; i < 7; i++) {
        obj->mtnId[i] = CharMotionCreate(model->charNo, lbl_1_data_140[model->charNo][i]);
        CharMotionSet(model->charNo, obj->mtnId[i]);
    }
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DMotionSet(mdl, obj->mtnId[0]);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DMotionShiftSet(mdl, model->obj->mtnId[3], 0.0f, 4.0f, 0);
    model->mtnNext = model->mtnCur = 3;
    model->loop = 1;
    model->pPos = &Hu3DData[mdl].pos;
    model->pRot = &Hu3DData[mdl].rot;
    {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        Vec *vp = &pos;
        model->pos = *vp;
    }
    {
        Vec rot = { 0.0f, 180.0f, 0.0f };
        Vec *vp = &rot;
        model->rot = *vp;
    }
    omSetTra(obj, model->pos.x, model->pos.y, model->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdl, 1);
    mdl = Hu3DModelCreateData(0x440002);
    model->batMdl = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelShadowSet(mdl);
    hook = CharModelItemHookGet(model->charNo, 1, 1);
    Hu3DModelHookSet(model->mdlId, hook, mdl);
    mdl = Hu3DModelCreateData(0x44000D);
    model->mdl2 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelAttrSet(mdl, 1);
    model->mtn2 = Hu3DJointMotionData(mdl, 0x44001E);
    Hu3DMotionSet(mdl, model->mtn2);
    Hu3DModelAttrReset(mdl, 0x40000001);
    fn_1_8184(&model->input, slot, model);
}

void fn_1_4284(M510PlayerModel *model)
{
    M510Player *player;
    M510Game *game;

    player = model->player;
    game = player->game;
    Hu3DMotionKill(model->mtn2);
    Hu3DModelKill(model->mdl2);
    Hu3DModelHookReset(model->mdlId);
    Hu3DModelKill(model->batMdl);
    fn_1_81F4(&model->input);
    if (model->obj != 0) {
        CharModelKill(model->charNo);
        omDelObjEx(game->objman, model->obj);
        model->obj = NULL;
    }
    memset(model, 0, 0x110);
}

// NONMATCHING: register allocation / stack layout only, extra float local / var in original
s32 fn_1_4328(M510PlayerModel *model)
{
    M510Input *input;
    M510Player *player;
    M510Game *game;
    s16 mdl;
    u32 loop;
    float maxTime;

    player = model->player;
    game = player->game;
    input = &model->input;
    if (game->mode >= 7) {
        return 0;
    }
    input->btn = input->btnDown = input->stkX = input->stkY = 0;
    if (model->enable != 0) {
        fn_1_8234(input);
    }
    switch (model->state) {
        case 0:
            if ((model->input.btnDown & 0x100) != 0 || model->swingReq != 0) {
                model->mtnCur = model->mtnNext = 4;
                Hu3DModelAttrReset(model->mdlId, 0x40000001);
                Hu3DMotionSet(model->mdlId, model->obj->mtnId[4]);
                Hu3DMotionSpeedSet(model->mdlId, 1.5f);
                if (model->slot == 0) {
                    fn_1_5B4(0x693);
                } else if (model->slot == 1) {
                    fn_1_5B4(0x694);
                } else if (model->slot == 2) {
                    fn_1_5B4(0x695);
                } else {
                    fn_1_5B4(0x696);
                }
                model->loop = 0;
                model->timer = 0;
                model->state = 1;
                model->swingReq = 0;
            }
            break;
        case 1:
            fn_1_4770(model);
            model->timer++;
            maxTime = Hu3DMotionMaxTimeGet(model->mdlId);
            if (Hu3DMotionTimeGet(model->mdlId) >= maxTime) {
                Hu3DMotionSpeedSet(model->mdlId, 2.0f);
                Hu3DModelAttrSet(model->mdlId, 0x40000004);
                model->timer = 0;
                model->state = 2;
            }
            break;
        case 2:
            fn_1_4770(model);
            model->timer++;
            if (Hu3DMotionTimeGet(model->mdlId) <= 0.0f) {
                model->mtnNext = 3;
                Hu3DMotionSpeedSet(model->mdlId, 1.0f);
                Hu3DMotionSet(model->mdlId, model->obj->mtnId[3]);
                Hu3DModelAttrReset(model->mdlId, 0x40000004);
                model->angCur = model->angPrev = 0.0f;
                model->loop = 1;
                model->timer = 0;
                model->state = 0;
            }
            break;
        case 3:
            if (model->timer-- <= 0) {
                model->timer = 0;
                model->state = 0;
            }
            break;
    }
    if (model->slot == 0) {
        CharModelVoicePanSet(model->charNo, 0x28);
    } else if (model->slot == 1) {
        CharModelVoicePanSet(model->charNo, 0x38);
    } else if (model->slot == 2) {
        CharModelVoicePanSet(model->charNo, 0x48);
    } else {
        CharModelVoicePanSet(model->charNo, 0x58);
    }
    mdl = model->mdlId;
    if (model->mtnCur != model->mtnNext && Hu3DMotionShiftIDGet(mdl) < 0) {
        model->mtnCur = model->mtnNext;
        Hu3DModelAttrReset(mdl, 0x40000001);
        if (model->loop != 0) {
            loop = 0x40000001;
        } else {
            loop = 0;
        }
        Hu3DMotionShiftSet(mdl, model->obj->mtnId[model->mtnCur], 0.0f, 4.0f, loop);
    }
    omSetTra(model->obj, model->pos.x, model->pos.y, model->pos.z);
    omSetRot(model->obj, model->rot.x, model->rot.y, model->rot.z);
    if (model->flag2 != 0) {
        maxTime = Hu3DMotionMaxTimeGet(model->mdl2);
        if (Hu3DMotionTimeGet(model->mdl2) >= maxTime) {
            Hu3DModelAttrSet(model->mdl2, 1);
            model->flag2 = 0;
        }
    }
    return 0;
}

void fn_1_4770(M510PlayerModel *model)
{
    model->angPrev = model->angCur;
    if (model->state == 1) {
        model->angCur = lbl_1_data_2AC[model->timer];
        return;
    }
    model->angCur = lbl_1_data_2EC[model->timer];
}

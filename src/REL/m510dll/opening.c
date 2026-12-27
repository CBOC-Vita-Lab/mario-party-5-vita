#include "dolphin.h"
#include "game/data.h"

#include "REL/m510dll.h"

s32 fn_1_734(s16 streamId);

static Vec lbl_1_data_420 = { 0.0f, 3000.0f, 16000.0f };
static Vec lbl_1_data_42C = { 0.0f, -52.0f, 400.0f };
static Vec lbl_1_data_438 = { 0.0f, 0.0f, 0.0f };
static Vec lbl_1_data_444 = { 0.0f, 0.0f, 0.0f };

s32 fn_1_966C(M510Game *game)
{
    M510Camera *camera = &game->camera;
    M510PlayerModel *model3;
    s32 i;
    M510PlayerModel *model0;
    M510PlayerModel *model1;
    M510PlayerModel *model2;
    M510Pitch *pitch;
    s32 done;
    float t;
    M510Player *p0 = &game->player[0];
    M510Player *p1 = &game->player[1];
    M510Player *p2 = &game->player[2];
    M510Player *p3 = &game->player[3];

    model0 = &p0->model;
    model1 = &p1->model;
    model2 = &p2->model;
    model3 = &p3->model;
    done = 0;

    switch (game->unkE) {
    case 0:
        lbl_1_data_438 = camera->pos;
        lbl_1_data_444 = camera->at;
        camera->pos.x = camera->posCur.x = model3->pos.x;
        camera->pos.y = camera->posCur.y = lbl_1_data_420.y;
        camera->pos.z = camera->posCur.z = lbl_1_data_420.z;
        camera->at.x = camera->atCur.x = model3->pos.x;
        camera->at.y = camera->atCur.y = lbl_1_data_42C.y;
        camera->at.z = camera->atCur.z = lbl_1_data_42C.z;
        camera->smooth = 0.1f;
        game->step = 0;
        game->stepTotal = 0;
        game->unkE++;
        // fallthrough
    case 1:
        if (game->jingleId < 0) {
            game->jingleId = fn_1_734(0x4E);
        }
        {
            t = game->step / 90.0f;
            camera->pos.x = camera->at.x = model3->pos.x + (t * (lbl_1_data_438.x - model3->pos.x));
        }
        if (game->step++ > 90) {
            game->step = 0;
            game->unkE++;
        }
        break;
    case 2: {
        t = game->step / 30.0f;
        camera->pos.x = camera->pos.x + (t * (lbl_1_data_438.x - camera->pos.x));
        camera->pos.y = camera->pos.y + (t * (lbl_1_data_438.y - camera->pos.y));
        camera->pos.z = camera->pos.z + (t * (lbl_1_data_438.z - camera->pos.z));
        camera->at.x = camera->at.x + (t * (lbl_1_data_444.x - camera->at.x));
        camera->at.y = camera->at.y + (t * (lbl_1_data_444.y - camera->at.y));
        camera->at.z = camera->at.z + (t * (lbl_1_data_444.z - camera->at.z));
        if (game->step++ > 30) {
            game->step = 0;
            game->unkE++;
        }
        break;
    }
    case 3:
        if (game->step++ > 5) {
            for (i = 0; i < 4; i++) {
                pitch = &game->player[i].pitch;
                pitch->type = 3;
                pitch->request = 1;
            }
            game->step = 0;
            game->unkE++;
        }
        break;
    case 4:
        if (game->step++ > 100) {
            game->step = 0;
            game->unkE++;
        }
        break;
    case 5:
        camera->smooth = 0.4f;
        game->unkE = 0;
        done = 1;
        break;
    }
    if (game->unkE != 0) {
        if (game->stepTotal == 0x14) {
            model3->swingReq = 1;
        } else if (game->stepTotal == 0x3C) {
            model2->swingReq = 1;
        } else if (game->stepTotal == 0x64) {
            model1->swingReq = 1;
        } else if (game->stepTotal == 0x8C) {
            model0->swingReq = 1;
        } else if (game->stepTotal == 0xB8) {
            model0->swingReq = 1;
            model1->swingReq = 1;
            model2->swingReq = 1;
            model3->swingReq = 1;
        }
        game->stepTotal++;
    }
    return done;
}

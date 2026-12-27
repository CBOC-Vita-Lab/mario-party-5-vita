#define _MATH_H
#include "game/hu3d.h"
#include "game/object.h"

#include "REL/m575dll.h"

double sin(double);

extern s32 fn_1_46B4(M575StageItem *item);
static s32 fn_1_E050(M575Game *game, M575Char *chara);

static Vec lbl_1_data_310[6] = {
    { 50.0f, 70.0f, -300.0f },   { 100.0f, 75.0f, -300.0f }, { 200.0f, 175.0f, -500.0f },
    { 300.0f, 275.0f, -600.0f }, { 1000.0f, 500.0f, -300.0f }, { 0.0f, 1370.0f, 1270.0f },
};
static Vec lbl_1_data_358[6] = {
    { 0.0f, 70.0f, 0.0f }, { 0.0f, 70.0f, 0.0f },  { 0.0f, 70.0f, 0.0f },
    { 0.0f, 70.0f, 0.0f }, { 0.0f, 100.0f, 0.0f }, { 0.0f, 200.0f, 0.0f },
};

static M575Spline lbl_1_bss_7820;
static struct {
    M575Spline spline;
    u8 pad[0x30];
} lbl_1_bss_79B4;
static Vec lbl_1_bss_7B78;
static Vec lbl_1_bss_7B84;
static f32 lbl_1_bss_7B90[2];

s32 fn_1_D00C(M575Game *game)
{
    M575Char *c0;
    M575Char *c1;
    M575CameraData *camera;
    M575Rigid *rigid;
    M575Player *player;
    s32 j;
    s32 i;
    M575Ten *ten;
    M575CameraData *camera1;
    s32 ret;
    M575Player *player1;
    Mtx m;
    Vec axis;
    Vec v;
    Quaternion q0;
    Quaternion q1;
    Quaternion q2;
    Vec vv;
    Vec cross;
    Vec up;
    s32 done0;
    s32 done1;
    f32 ang;
    f32 s;

    player = &game->players[0];
    player1 = &game->players[1];
    c0 = &player->chara[0];
    c1 = &player->chara[1];
    camera = &player->camera;
    camera1 = &player1->camera;
    ten = &player->ten;
    rigid = &ten->rigid;
    ret = 0;
    switch (game->step) {
        case 0:
            fn_1_5C88(c0, 0);
            fn_1_5C88(c1, 0);
            Hu3DMotionShiftSet(c0->modelId, c0->motIds[2], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionShiftSet(c1->modelId, c1->motIds[2], 0.0f, 4.0f, 0x40000001);
            *c0->pos = (Vec){ 0.0f, 0.0f, 5200.0f };
            *c1->pos = (Vec){ 0.0f, -40.0f, 5400.0f };
            Hu3DModelRotSet(c0->modelId, 0.0f, 180.0f, 0.0f);
            Hu3DModelRotSet(c1->modelId, 0.0f, 180.0f, 0.0f);
            c0->state = c1->state = 0;
            c0->timer = c1->timer = 0;
            lbl_1_bss_7B84 = camera->pos;
            lbl_1_bss_7B78 = camera->at;
            fn_1_31E8(&lbl_1_bss_79B4.spline);
            fn_1_31E8(&lbl_1_bss_7820);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[0], 0x28);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[1], 0x28);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[2], 0x14);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[3], 0x3C);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[4], 0x3C);
            fn_1_3248(&lbl_1_bss_79B4.spline, lbl_1_data_310[5], 0x28);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[0], 0x28);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[1], 0x28);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[2], 0x14);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[3], 0x3C);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[4], 0x3C);
            fn_1_3248(&lbl_1_bss_7820, lbl_1_data_358[5], 0x28);
            v = lbl_1_data_310[0];
            camera->pos.x = camera->posCur.x = v.x;
            camera->pos.y = camera->posCur.y = c0->pos->y + v.y;
            camera->pos.z = camera->posCur.z = c0->pos->z + v.z;
            v = lbl_1_data_358[0];
            v.y = v.y < 0.5f * c0->height ? 0.5f * c0->height : v.y;
            camera->at.x = camera->atCur.x = c0->pos->x + v.x;
            camera->at.y = camera->atCur.y = c0->pos->y + v.y;
            camera->at.z = camera->atCur.z = c0->pos->z + v.z;
            camera->shake = 1;
            for (i = 0; i < 0x1E; i++) {
                fn_1_E050(game, c0);
                fn_1_E050(game, c1);
                for (j = 0; j < 0x3C; j++) {
                    fn_1_46B4(&player->stage.items[j]);
                }
            }
            Hu3DMotionSet(player->stage.modelId12, player->stage.motId1A);
            if (game->unk2610 < 0) {
                game->unk2610 = fn_1_530(0x92F);
            }
            game->stepTimer = 0;
            game->step++;
            break;
        case 1:
            done0 = fn_1_E050(game, c0);
            done1 = fn_1_E050(game, c1);
            fn_1_33C4(&v, &lbl_1_bss_79B4.spline, game->stepTimer);
            camera->pos.x = v.x;
            camera->pos.y = c0->pos->y + v.y;
            camera->pos.z = c0->pos->z + v.z;
            fn_1_33C4(&v, &lbl_1_bss_7820, game->stepTimer);
            v.y = v.y < 0.5f * c0->height ? 0.5f * c0->height : v.y;
            camera->at.x = v.x;
            camera->at.y = c0->pos->y + v.y;
            camera->at.z = c0->pos->z + v.z;
            game->stepTimer++;
            if (done0 && done1) {
                lbl_1_bss_7B90[0] = 0.0f;
                Hu3DModelAttrSet(player->stage.modelIdE, 1);
                camera->pos = lbl_1_bss_7B84;
                camera->at = lbl_1_bss_7B78;
                game->stepTimer = 0;
                game->step++;
            }
            break;
        case 2:
            fn_1_E050(game, c0);
            fn_1_E050(game, c1);
            if (game->stepTimer++ > 0x1E) {
                c0->pos->y = c1->pos->y = 0.0f;
                Hu3DMotionShiftSet(c0->modelId, c0->motIds[1], 0.0f, 4.0f, 0x40000001);
                Hu3DMotionShiftSet(c1->modelId, c1->motIds[1], 0.0f, 4.0f, 0x40000001);
                camera->shake = 0;
                game->stepTimer = 0;
                game->step++;
            }
            break;
        case 3:
            s = sin(3.141592653589793 * (90.0f * lbl_1_bss_7B90[0]) / 180.0);
            s = s * s;
            fn_1_89D8(camera, camera1, 0.5f * s);
            lbl_1_bss_7B90[0] += 0.016666668f;
            if (!(lbl_1_bss_7B90[0] < 1.0f)) {
                fn_1_89D8(camera, camera1, 0.5f);
                game->stepTimer = 0;
                game->step++;
            }
            break;
        case 4:
            if (game->unk2610 >= 0) {
                fn_1_558(game->unk2610);
                game->unk2610 = -1;
            }
            fn_1_3218(&lbl_1_bss_7820);
            fn_1_3218(&lbl_1_bss_79B4.spline);
            camera->smooth = 0.4f;
            c0->state = c1->state = 0;
            c0->timer = c1->timer = 0;
            game->step = 0;
            ret = 1;
            break;
    }
    if (game->step >= 2) {
        up = (Vec){ 0.0f, 1.0f, 0.0f };
        vv.x = rigid->rot[1][0];
        vv.y = rigid->rot[1][1];
        vv.z = rigid->rot[1][2];
        axis.x = vv.x;
        axis.y = 0.0f;
        axis.z = vv.z;
        ang = 0.98f * (ten->angle - 0.5f);
        ang = ang > 90.0f ? 90.0f : (ang < 0.0f ? 0.0f : ang);
        PSVECNormalize(&axis, &axis);
        PSVECCrossProduct(&up, &axis, &cross);
        PSMTXRotAxisRad(m, &cross, 0.017453292f * ang);
        PSMTXMultVec(m, &up, &axis);
        fn_1_2D5C(&q0, &vv, &axis);
        C_QUATMtx(&q1, rigid->rot);
        PSQUATMultiply(&q0, &q1, &q2);
        PSMTXQuat(rigid->rot, &q2);
    }
    if (game->step >= 3) {
        if ((c0->rot->y >= 0.0f ? c0->rot->y : -c0->rot->y) > 3.0f) {
            c0->rot->y = fn_1_30CC(0.0f, c0->rot->y, 0.9f);
            c0->rot->y = c0->rot->y > 180.0f ? c0->rot->y - 360.0f : (c0->rot->y <= -180.0f ? 360.0f + c0->rot->y : c0->rot->y);
            if ((c0->rot->y >= 0.0f ? c0->rot->y : -c0->rot->y) <= 3.0f) {
                c0->rot->y = 0.0f;
                Hu3DMotionShiftSet(c0->modelId, c0->motIds[0], 0.0f, 4.0f, 0x40000001);
            }
        }
        if ((c1->rot->y >= 0.0f ? c1->rot->y : -c1->rot->y) > 3.0f) {
            c1->rot->y = fn_1_30CC(0.0f, c1->rot->y, 0.9f);
            c1->rot->y = c1->rot->y > 180.0f ? c1->rot->y - 360.0f : (c1->rot->y <= -180.0f ? 360.0f + c1->rot->y : c1->rot->y);
            if ((c1->rot->y >= 0.0f ? c1->rot->y : -c1->rot->y) <= 3.0f) {
                c1->rot->y = 0.0f;
                Hu3DMotionShiftSet(c1->modelId, c1->motIds[0], 0.0f, 4.0f, 0x40000001);
            }
        }
    }
    if (camera->shake != 0 && game->frameCnt % 5 == 0) {
        omVibrate(0, 2, 0xC, 0);
        omVibrate(1, 2, 0xC, 0);
        omVibrate(2, 2, 0xC, 0);
        omVibrate(3, 2, 0xC, 0);
    }
    return ret;
}

static s32 fn_1_E050(M575Game *game, M575Char *chara)
{
    M575Player *player;
    M575Ten *ten;
    M575Rigid *rigid;
    Vec target;
    Vec diff;
    Vec vec;
    f32 t;
    f32 x;
    f32 y;
    f32 mag;
    s32 ret;

    player = chara->player;
    ten = &player->ten;
    rigid = &ten->rigid;
    ret = 0;
    switch (chara->state) {
        case 0:
            chara->pos->z -= 20.0f;
            if (chara->pos->z <= 700.0f) {
                chara->pos->z = 700.0f;
                Hu3DMotionShiftSet(chara->modelId, chara->motIds[3], 0.0f, 4.0f, 0);
                chara->timer = 0;
                chara->state++;
            }
            break;
        case 1:
            chara->pos->z -= 20.0f;
            target = (Vec){ 0.0f, 0.0f, 0.0f };
            if (chara->side & 1) {
                x = 150.0f;
            } else {
                x = -150.0f;
            }
            target.x = x;
            PSVECSubtract(&target, chara->pos, &diff);
            diff.y = 0.0f;
            mag = PSVECMag(&diff);
            t = 1.0f - mag / 700.0f;
            chara->pos->x = target.x * t;
            chara->pos->y = 300.0 * sin(3.141592653589793 * (180.0f * t) / 180.0);
            if (chara->pos->z <= 0.0f) {
                Hu3DMotionShiftSet(chara->modelId, chara->motIds[4], 0.0f, 4.0f, 0);
                diff.x = 0.0f;
                diff.y = -0.005f;
                diff.z = 0.0f;
                fn_1_9B58(rigid, &diff, chara->pos);
                chara->timer = 0;
                chara->state++;
            }
            break;
        case 2:
            if (Hu3DMotionShiftIDGet(chara->modelId) < 0) {
                Hu3DMotionShiftSet(chara->modelId, chara->motIds[0], 0.0f, 4.0f, 0x40000001);
                chara->timer = 0;
                chara->state++;
            }
            break;
        case 3:
            ret = 1;
            break;
    }
    if (chara->state >= 2) {
        vec.x = rigid->rot[0][0];
        vec.y = rigid->rot[0][1];
        vec.z = rigid->rot[0][2];
        PSVECScale(&vec, &diff, 150.0f);
        if (chara->side & 1) {
            y = -diff.y;
        } else {
            y = diff.y;
        }
        chara->pos->y = y;
    }
    return ret;
}

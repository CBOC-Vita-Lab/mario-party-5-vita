#include "dolphin.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/frand.h"
#include "game/pad.h"
#include "math.h"
#include "string.h"

#include "REL/m510dll.h"

// other units of this module (TODO(shared header): move into include/REL/m510dll.h)
s32 fn_1_5B4(s32 seNo);
void fn_1_C5F0(M510Path *path);
#ifdef TARGET_PC
extern void fn_1_C650(M510Path *, Vec *, s32); /* kr_audit */
#define fn_1_C650(a0, a1, a2) (fn_1_C650)(a0, (&(a1)), a2)
#else
void fn_1_C650(M510Path *path, Vec pos, s32 dur);
#endif
void fn_1_C70C(Vec *out, M510Path *path, s32 time, float tension);

void fn_1_509C(M510Ball *ball, M510Player *player);
void fn_1_51B4(M510Ball *ball);
void fn_1_5230(M510Ball *ball);
M510BallItem *fn_1_52B0(M510Ball *ball, Vec *pos, s16 kind);
static void fn_1_53E0(M510BallItem *item, s16 idx, M510Ball *ball);
static void fn_1_557C(M510BallItem *item);
static void fn_1_55C4(M510BallItem *item);
static void fn_1_5E40(M510BallItem *item);
static void fn_1_64B0(M510BallItem *item, Vec *hitPos);
static s32 fn_1_7038(M510BallItem *item, Vec *hitPos);
void fn_1_8060(M510Ball *ball, M510BallItem *item, s16 kind, s32 show);

static float lbl_1_data_370[13] = {
    80.0f, 90.0f, 90.0f, 80.0f, 90.0f, 100.0f, 90.0f, 60.0f, 70.0f, 50.0f, 50.0f, 50.0f, 50.0f,
};
static s16 lbl_1_data_3A4[4] = { 0x1E, 0x46, 0x23, 0x17 };
static float lbl_1_data_3AC[4] = { 300.0f, 300.0f, 250.0f, 200.0f };
static s16 lbl_1_data_3BC[4] = { 0x14, 0x1E, 0x19, 0x14 };

void fn_1_509C(M510Ball *ball, M510Player *volatile player)
{
    s32 i;
    s16 mdl;

    memset(ball, 0, sizeof(M510Ball));
    ball->player = player;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x440003, 0x10000000, HEAP_MODEL));
    ball->mdlA = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x440004, 0x10000000, HEAP_MODEL));
    ball->mdlB = mdl;
    Hu3DModelAttrSet(mdl, 1);
    ball->mtnB = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x440018, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, ball->mtnB);
    Hu3DModelAttrReset(mdl, 0x40000001);
    for (i = 0; i < 3; i++) {
        fn_1_53E0(&ball->item[i], i, ball);
    }
}

void fn_1_51B4(M510Ball *ball)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        fn_1_557C(&ball->item[i]);
    }
    Hu3DMotionKill(ball->mtnB);
    Hu3DModelKill(ball->mdlB);
    Hu3DModelKill(ball->mdlA);
    memset(ball, 0, sizeof(M510Ball));
}

void fn_1_5230(M510Ball *ball)
{
    s32 i;
    M510BallItem *item;

    ball->count = 0;
    for (i = 0; i < 3; i++) {
        item = &ball->item[i];
        fn_1_55C4(item);
        if (item->active != 0) {
            ball->count++;
        }
    }
}

M510BallItem *fn_1_52B0(M510Ball *ball, Vec *pos, s16 kind)
{
    M510BallItem *item = NULL;
    s32 i;

    for (i = 0; i < 3; i++) {
        item = &ball->item[i];
        if (item->active == 0) {
            fn_1_8060(ball, item, kind, 1);
            Hu3DModelPosSet(item->mdlA, pos->x, pos->y, pos->z);
            Hu3DModelPosSet(item->mdlB, pos->x, pos->y, pos->z);
            Hu3DModelScaleSet(item->mdlA, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(item->mdlB, 0.0f, 0.0f, 0.0f);
            item->pos = *pos;
            return item;
        }
    }
    return NULL;
}

// NONMATCHING: register allocation / stack layout only
static void fn_1_53E0(M510BallItem *item, s16 volatile idx, M510Ball *ball)
{
    M510Ball *b = ball;
    M510Player *player = b->player;
    M510Game *game = player->game;
    M510Camera *camera = &game->camera;
    s16 mdl;

    memset(item, 0, sizeof(M510BallItem));
    item->ball = ball;
    item->active = 0;
    item->idx = idx;
    mdl = Hu3DModelLink(b->mdlA);
    item->mdlA = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelLink(b->mdlB);
    item->mdlB = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelShadowSet(mdl);
    Hu3DModelAttrSet(mdl, 1);
}

static void fn_1_557C(M510BallItem *item)
{
    Hu3DModelKill(item->mdlB);
    Hu3DModelKill(item->mdlA);
    memset(item, 0, sizeof(M510BallItem));
}

// NONMATCHING: register allocation / stack layout only
static void fn_1_55C4(M510BallItem *item)
{
    M510Ball *ball = item->ball;
    M510Player *player = ball->player;
    M510Game *game = player->game;
    M510Stage *stage = &game->stage;
    M510PlayerModel *model = &player->model;
    M510Score *score = &player->score;
    M510Pitch *pitch = &player->pitch;
    M510Path *path = &item->path;
    Vec hitPos;
    Vec pos;
    Vec move;
    Vec move2;
    M510Fan *fan;
    float t;
    float c;

    if (item->active == 0) {
        item->state = 0;
        return;
    }
    switch (item->state) {
    case 0:
        item->target = NULL;
        item->timer = 0;
        item->state = 1;
        break;
    case 1:
        item->pos = pitch->hand;
        if (item->timer <= 15) {
            t = item->timer / 15.0f;
            Hu3DModelScaleSet(item->mdlA, 1.8f * t, 1.8f * t, 1.8f * t);
            Hu3DModelScaleSet(item->mdlB, 1.8f * t, 1.8f * t, 1.8f * t);
            item->timer++;
        }
        if (pitch->state == 4) {
            fn_1_5E40(item);
            Hu3DModelScaleSet(item->mdlA, 1.8f, 1.8f, 1.8f);
            Hu3DModelScaleSet(item->mdlB, 1.8f, 1.8f, 1.8f);
            if (player->idx == 0) {
                if (item->kind == 0) {
                    fn_1_5B4(0x69E);
                } else if (item->kind == 3) {
                    fn_1_5B4(0x69D);
                } else {
                    fn_1_5B4(0x69C);
                }
            }
            item->timer = 0;
            item->state = 2;
            if (item->kind == 0) {
                Hu3DModelAttrSet(item->mdlA, 1);
                Hu3DModelAttrReset(item->mdlB, 1);
                Hu3DMotionTimeSet(item->mdlB, 0.0f);
            }
        }
        break;
    case 2:
        item->t += item->step;
        if (item->t > path->cum[path->count - 1]) {
            fn_1_8060(ball, item, 0, 0);
        } else {
            fn_1_C70C(&move, path, item->t, 0.5f);
            item->pos = move;
            if (item->kind != 0) {
                Hu3DModelRotSet(item->mdlA, 2.0f * (360.0f * ((float)(game->frame % 60) / 60.0f)), 0.0f, 0.0f);
            }
        }
        if (item->active != 0 && fn_1_7038(item, &hitPos) != 0) {
            fn_1_64B0(item, &hitPos);
            omVibrate(model->slot, 0x14, 6, 6);
            if (game->mode == 4) {
                score->value++;
            }
            item->timer = 0;
            item->state = 3;
            if (model->slot == 0) {
                fn_1_5B4(0x697);
            } else if (model->slot == 1) {
                fn_1_5B4(0x698);
            } else if (model->slot == 2) {
                fn_1_5B4(0x699);
            } else {
                fn_1_5B4(0x69A);
            }
            if (item->kind == 0) {
                Hu3DModelAttrReset(item->mdlA, 1);
                Hu3DModelAttrSet(item->mdlB, 1);
            }
        }
        break;
    case 3:
        item->t += item->step;
        if (item->t > path->cum[path->count - 1]) {
            fn_1_8060(ball, item, 0, 0);
        } else {
            fn_1_C70C(&move2, path, item->t, 0.5f);
            item->pos = move2;
            if (item->pos.z < -400.0f) {
                t = ((-400.0f - item->pos.z) >= 0.0f ? (-400.0f - item->pos.z) : -(-400.0f - item->pos.z)) / 600.0f;
                t = M510_CLAMP(t, 0.0f, 1.0f);
                t = 1.0f - t;
                t = 0.6f + (0.4f * t);
                Hu3DModelScaleSet(item->mdlA, 1.8f * t, 1.8f * t, 1.8f * t);
                Hu3DModelScaleSet(item->mdlB, 1.8f * t, 1.8f * t, 1.8f * t);
            }
            fan = item->target;
            if (fan && item->pos.z < fan->pos.z && fan->state == 0) {
                fan->state = 1;
                Hu3DModelPosSet(player->mdlId, fan->pos.x, 100.0f + fan->pos.y, 100.0f + fan->pos.z);
                Hu3DModelAttrReset(player->mdlId, 1);
                Hu3DMotionTimeSet(player->mdlId, 0.0f);
                player->unk87C = 1;
            }
        }
        break;
    }
    if (item->active != 0) {
        pos = item->pos;
        if (item->state == 2) {
            t = item->pos.z / 1300.0f;
            c = M510_CLAMP(t, 0.0f, 1.0f);
            pos.y += c * (lbl_1_data_370[model->charNo] - 80.0f);
        }
        Hu3DModelPosSet(item->mdlA, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(item->mdlB, pos.x, pos.y, pos.z);
        item->prev = item->pos;
    }
}

// builds the flight path of a pitched ball from the pitcher's hand to the plate
static void fn_1_5E40(M510BallItem *item)
{
    M510Ball *ball = item->ball;
    M510Player *player = ball->player;
    M510Pitch *pitch = &player->pitch;
    M510Path *path = &item->path;
    float h = 62.0f;
    Vec d;
    float u;
    float dx;
    float total;
    float dy;
    float z;
    float mag;
    s32 last;
    s32 i;

    fn_1_C5F0(path);
    for (i = 0; i < 24; i++) {
        Vec p;
        Vec v = { 0.0f, 0.0f, 0.0f };
        Vec *vp = &v;

        p = *vp;
        z = -250.0f + (2200.0f * (i / 23.0f));
        p.z = z;
        if (z < 300.0f) {
            u = 1.0f - ((z < 300.0f) ? ((z - -250.0f) / 550.0f) : 1.0f);
            dx = -pitch->spread;
            dx *= (1.0f - (u * u));
            p.x = pitch->pos.x - dx;
            dy = (h + lbl_1_data_3AC[item->kind]) - pitch->hand.y;
            dy *= (1.0f - (u * u));
            p.y = pitch->hand.y + dy;
        } else if (z < 1250.0f) {
            u = (z < 1250.0f) ? ((z - 300.0f) / 950.0f) : 1.0f;
            dx = pitch->spread;
            p.x = pitch->pos.x + (dx * sin((3.141592653589793 * (90.0f + (90.0f * u))) / 180.0));
            p.y = (30.0f * u) + (h + (lbl_1_data_3AC[item->kind] * sin((3.141592653589793 * (90.0f + (90.0f * u))) / 180.0)));
        } else {
            u = (z < 1700.0f) ? ((z - 1250.0f) / 450.0f) : 1.0f;
            p.x = pitch->pos.x - (0.5f * (pitch->spread * u));
            u = (z < 1700.0f) ? ((z - 1250.0f) / 450.0f) : 1.0f;
            p.y = (0.1f * h) + ((30.0f * (1.0f - u)) + (0.9f * (h * (1.0f - u))));
        }
        fn_1_C650(path, p, 0);
    }
    total = 0.0f;
    for (i = 1; i < path->count; i++) {
        PSVECSubtract(&path->pts[i], &path->pts[i - 1], &d);
        total += PSVECMag(&d);
    }
    for (i = 1; i < path->count; i++) {
        PSVECSubtract(&path->pts[i], &path->pts[i - 1], &d);
        mag = PSVECMag(&d);
        path->dur[i - 1] = (s16)(1000.0f * (mag / total));
    }
    for (i = 0; i < path->count; i++) {
        if (i == 0) {
            path->cum[0] = path->dur[0];
        } else {
            path->cum[i] = path->dur[i] + path->cum[i - 1];
        }
    }
    last = path->cum[path->count - 1];
    item->step = last / lbl_1_data_3A4[item->kind];
    item->t = 0;
}

// builds the flight path of a ball after it was hit
// NONMATCHING: stack temps / spilled floats differ (63%), logic follows the asm
static void fn_1_64B0(M510BallItem *item, Vec *hit)
{
    M510Ball *ball = item->ball;
    M510Player *player = ball->player;
    M510Game *game = player->game;
    M510Stage *stage = &game->stage;
    M510PlayerModel *model = &player->model;
    M510Pitch *pitch = &player->pitch;
    M510Path *path = &item->path;
    M510Fan *target;
    Vec d;
    Vec p;
    Vec aim;
    s32 i;
    float t;
    float z;
    float frac;
    float total;
    float side;
    float mag;
    float drift;

    t = (float)(item->hitFrame - 7) / 3.0f;
    t = t * -1.0f;
    t = M510_CLAMP(t, -1.0f, 1.0f);
    t = t * (0.8f + (0.2f * ((float)(frand() % 10000) / 10000.0f)));
    drift = 20.833334f * t;
    target = NULL;
    if ((frand() & 1) != 0 && game->mode == 4) {
        if (model->pos.x < 380.0f && t < 0.0f) {
            target = &stage->fan[(frand() & 7) + 8];
        } else if (model->pos.x > 380.0f && t > 0.0f) {
            target = &stage->fan[frand() & 7];
        }
    }
    {
        Vec v0 = { 0.0f, 0.0f, 0.0f };
        Vec *vp0 = &v0;
        aim = *vp0;
    }
    side = 0.0f;
    fn_1_C5F0(path);
    if (!target) {
        for (i = 0; i < 24; i++) {
            Vec v = { 0.0f, 0.0f, 0.0f };
            Vec *vp = &v;

            p = *vp;
            frac = i / 23.0f;
            p.x = pitch->pos.x + side;
            p.y = hit->y + (50.0f * frac);
            z = hit->z - (2500.0f * frac);
            p.z = z;
            side += drift;
            if (z > -200.0f) {
                t = 1.0f - ((z - -200.0f) / (hit->z - -200.0f));
                t = M510_CLAMP(t, 0.0f, 1.0f);
                p.y = p.y + (lbl_1_data_3AC[item->kind] * sin((3.141592653589793 * (90.0f * t)) / 180.0));
            } else {
                t = 1.0f - ((z - (hit->z - 2500.0f)) / (-200.0f - (hit->z - 2500.0f)));
                t = M510_CLAMP(t, 0.0f, 1.0f);
                p.y = p.y + (lbl_1_data_3AC[item->kind] * sin((3.141592653589793 * (90.0f + (60.0f * t))) / 180.0));
            }
            fn_1_C650(path, p, 0);
        }
    } else {
        aim.x = target->pos.x;
        aim.y = target->pos.y;
        aim.z = target->pos.z;
        aim.y += 40.0f;
        aim.z += 80.0f;
        for (i = 0; i < 24; i++) {
            Vec v = { 0.0f, 0.0f, 0.0f };
            Vec *vp = &v;

            p = *vp;
            frac = i / 23.0f;
            z = hit->z - (2500.0f * frac);
            if (z > aim.z) {
                t = 1.0f - ((z - aim.z) / (hit->z - aim.z));
                t = M510_CLAMP(t, 0.0f, 1.0f);
                p.x = pitch->pos.x + (t * (aim.x - pitch->pos.x));
                p.y = (hit->y + (t * (aim.y - hit->y))) + (150.0 * sin((3.141592653589793 * (180.0f * t)) / 180.0));
                p.z = z;
            } else {
                t = 1.0f - ((z - (hit->z - 2500.0f)) / (aim.z - (hit->z - 2500.0f)));
                t = M510_CLAMP(t, 0.0f, 1.0f);
                p.x = pitch->pos.x + ((1.0f + t) * (aim.x - pitch->pos.x));
                p.y = aim.y + ((300.0f * t) + (100.0 * cos((3.141592653589793 * (90.0f * t)) / 180.0)));
                p.z = z;
            }
            fn_1_C650(path, p, 0);
        }
    }
    total = 0.0f;
    for (i = 1; i < path->count; i++) {
        PSVECSubtract(&path->pts[i], &path->pts[i - 1], &d);
        total += PSVECMag(&d);
    }
    for (i = 1; i < path->count; i++) {
        PSVECSubtract(&path->pts[i], &path->pts[i - 1], &d);
        mag = PSVECMag(&d);
        if (!target) {
            path->dur[i - 1] = (s16)(1000.0f * (mag / total));
        } else {
            path->dur[i - 1] = (s16)(1000.0f * (mag / total));
        }
    }
    for (i = 0; i < path->count; i++) {
        if (i == 0) {
            path->cum[0] = path->dur[0];
        } else {
            path->cum[i] = path->dur[i] + path->cum[i - 1];
        }
    }
    item->step = path->cum[path->count - 1] / lbl_1_data_3BC[item->kind];
    item->t = 0;
    item->target = target;
}

// angle wrap of a double expression (the original keeps the atan2 result in double)
#define M510_ANGLE_D(x) (((x) > 180.0) ? ((x) - 360.0) : (((x) <= -180.0) ? (360.0 + (x)) : (x)))

// bat / ball hit test; on a hit fills hit with the contact position
// NONMATCHING: final return branch layout and stack temps differ, logic follows the asm
static s32 fn_1_7038(M510BallItem *item, Vec *hit)
{
    M510Ball *ball = item->ball;
    M510Player *player = ball->player;
    M510Pitch *pitch = &player->pitch;
    M510PlayerModel *model = &player->model;
    Vec prev;
    Vec cur;
    Vec diff;
    Vec dir;
    Vec bat;
    Vec closest;
    Mtx rot;
    float ballMid;
    float swDiff;
    float ballDiff;
    float len;
    float proj;
    float angA;
    float angB;
    float swPrev;
    float swCur;
    float swMid;

    {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        Vec *zp = &zero;
        *hit = *zp;
    }
    if (model->state != 1) {
        return 0;
    }
    if (item->kind != 0) {
        if (model->timer < 2 || model->timer > 11) {
            return 0;
        }
    } else {
        if (model->timer < 6 || model->timer > 8) {
            return 0;
        }
    }
    if ((item->pos.z > 1150.0f && item->pos.z <= 1450.0f) || (item->prev.z > 1150.0f && item->prev.z <= 1450.0f)
        || (item->prev.z <= 1150.0f && item->pos.z > 1450.0f)) {
        prev = item->prev;
        cur = item->pos;
        PSVECSubtract(&cur, &prev, &diff);
        diff.y = 0.0f;
        len = PSVECMag(&diff);
        PSVECNormalize(&diff, &dir);
        bat = model->pos;
        bat.y = 0.0f;
        PSVECSubtract(&bat, &prev, &diff);
        proj = PSVECDotProduct(&diff, &dir);
        if (proj <= 0.0f) {
            closest = prev;
        } else if (proj > len) {
            closest = cur;
        } else {
            PSVECScale(&dir, &diff, proj);
            PSVECAdd(&prev, &diff, &closest);
        }
        PSVECSubtract(&closest, &model->pos, &diff);
        diff.y = 0.0f;
        len = PSVECMag(&diff);
        if (len > 146.0f) {
            return 0;
        }
        PSVECSubtract(&cur, &model->pos, &diff);
        diff.y = 0.0f;
        if (diff.x != 0.0f || diff.z != 0.0f) {
            PSVECNormalize(&diff, &diff);
        }
        angA = (float)M510_ANGLE_D(180.0 * (atan2(diff.x, diff.z) / 3.141592653589793));
        PSVECSubtract(&prev, &model->pos, &diff);
        diff.y = 0.0f;
        if (diff.x != 0.0f || diff.z != 0.0f) {
            PSVECNormalize(&diff, &diff);
        }
        angB = (float)M510_ANGLE_D(180.0 * (atan2(diff.x, diff.z) / 3.141592653589793));
        swPrev = model->angPrev;
        swCur = model->angCur;
        swMid = M510_ANGLE(swPrev + (0.5f * (swCur - swPrev)));
        ballMid = M510_ANGLE(angA + (0.5f * (angB - angA)));
        swDiff = ((M510_ANGLE(0.5f * (swCur - swPrev)) + M510_ANGLE(0.5f * (angB - angA))) >= 0.0f)
            ? (M510_ANGLE(0.5f * (swCur - swPrev)) + M510_ANGLE(0.5f * (angB - angA)))
            : -(M510_ANGLE(0.5f * (swCur - swPrev)) + M510_ANGLE(0.5f * (angB - angA)));
        ballDiff = (M510_ANGLE(swMid - ballMid) >= 0.0f) ? M510_ANGLE(swMid - ballMid) : -M510_ANGLE(swMid - ballMid);
        if (ballDiff < swDiff) {
            PSMTXRotRad(rot, 'Y', 0.017453292f * (swCur - angA));
            PSVECSubtract(&cur, &model->pos, &diff);
            PSMTXMultVec(rot, &diff, &diff);
            PSVECAdd(&diff, &model->pos, hit);
            Hu3DModelPosSet(model->mdl2, pitch->pos.x, hit->y, hit->z);
            Hu3DModelAttrReset(model->mdl2, 1);
            Hu3DMotionTimeSet(model->mdl2, 0.0f);
            model->flag2 = 1;
            item->hitFrame = model->timer;
            return 1;
        }
    }
    return 0;
}

void fn_1_8060(M510Ball *ball, M510BallItem *item, s16 kind, s32 show)
{
    M510Player *player = ball->player;
    M510Game *game = player->game;
    M510Camera *camera = &game->camera;

    if (item->active == 0 && show != 0) {
        Hu3DModelScaleSet(item->mdlA, 1.8f, 1.8f, 1.8f);
        Hu3DModelScaleSet(item->mdlB, 1.8f, 1.8f, 1.8f);
        Hu3DModelAttrReset(item->mdlA, 1);
        item->kind = kind;
        item->active = 1;
        return;
    }
    if (item->active != 0 && show == 0) {
        fn_1_C5F0(&item->path);
        Hu3DModelAttrSet(item->mdlA, 1);
        Hu3DModelAttrSet(item->mdlB, 1);
        item->active = 0;
        item->timer = 0;
        item->state = 0;
    }
}

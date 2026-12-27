#define _MATH_H
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"

double atan2(double, double);
double sin(double);
double cos(double);

// normalized heading (degrees) of the vector (x, z)
#define M575_ANGLE(x, z)                                                                                              \
    (180.0 * (atan2((x), (z)) / 3.141592653589793) > 180.0                                                          \
         ? 180.0 * (atan2((x), (z)) / 3.141592653589793) - 360.0                                                    \
         : (180.0 * (atan2((x), (z)) / 3.141592653589793) <= -180.0                                                 \
                ? 360.0 + 180.0 * (atan2((x), (z)) / 3.141592653589793)                                             \
                : 180.0 * (atan2((x), (z)) / 3.141592653589793)))

static s32 fn_1_6BE4(M575Com *com);
static s32 fn_1_734C(M575Com *com);
static s32 fn_1_79A0(M575Com *com);
static s32 fn_1_7A80(M575Com *com);
static s32 fn_1_8180(M575Com *com);

void fn_1_6630(M575Com *com, M575Char *chara)
{
    memset(com, 0, 0x4C);
    com->chara = chara;
    com->active = GwPlayerConf[chara->slot].type;
    com->level = GwPlayerConf[chara->slot].dif == 3
        ? 0
        : (GwPlayerConf[chara->slot].dif == 2 ? 1 : (GwPlayerConf[chara->slot].dif == 1 ? 2 : 3));
    com->wander = *chara->pos;
    com->goal = com->wander;
    com->enable = 0;
}

void fn_1_675C(volatile M575Com *com)
{
    memset((void *)com, 0, 0x4C);
}

void fn_1_678C(M575Com *com)
{
    M575Char *chara;
    M575Ten *ten;
    M575Char *other;
    M575Player *player;

    chara = com->chara;
    player = chara->player;
    ten = &player->ten;
    other = chara == &player->chara[0] ? &player->chara[1] : &player->chara[0];
    com->btnDown = 0;
    com->stkX = 0;
    com->stkY = 0;
    com->btn = 0;
    if (com->enable != 0) {
        if (com->timer <= 0) {
            com->mode = 0;
            com->timer = (frand() % 30) + 30;
            if (chara->dist < 50.0f && other->dist > 50.0f && other->frame > 0x78) {
                com->mode = 3;
                com->timer = (frand() % 30) + 30;
            } else if ((com->level == 0 && ten->angle > 6.0f)
                || (com->level == 1 && ten->angle > 6.6666665f && frand() % 10000 < 0x251C)
                || (com->level == 2 && ten->angle > 7.5f && frand() % 10000 < 0x2134)
                || (com->level == 3 && ten->angle > 20.0f && frand() % 10000 < 0x1D4C)) {
                com->mode = 1;
                com->timer = (frand() % 30) + 30;
            } else if (com->level == 0 || (com->level == 1 && frand() % 10000 < 0x2328)
                || (com->level == 2 && frand() % 10000 < 0x1F40) || (com->level == 3 && frand() % 10000 < 0xBB8)) {
                if (chara->target && chara->dist > 50.0f) {
                    com->mode = 2;
                    com->timer = (frand() % 30) + 30;
                } else if (other->dist > 50.0f && other->frame > 0x78) {
                    com->mode = 3;
                    com->timer = (frand() % 30) + 30;
                }
            }
        }
        switch (com->mode) {
            case 0:
                if (fn_1_7A80(com) != 0) {
                    com->timer = 0;
                }
                break;
            case 1:
                if (fn_1_6BE4(com) != 0) {
                    com->timer = 0;
                }
                break;
            case 2:
                if (fn_1_734C(com) != 0) {
                    com->timer = 0;
                }
                break;
            case 3:
                if (fn_1_79A0(com) != 0) {
                    com->timer = 0;
                }
                break;
        }
        if (com->timer != 0) {
            com->timer--;
        }
    }
}

static s32 fn_1_6BE4(M575Com *com)
{
    M575Char *chara;
    M575Player *player;
    M575Rigid *rigid;
    M575Char *other;
    M575Game *game;
    M575Ten *ten;
    Vec vec;
    Vec dir;
    Vec up;
    f32 speed;
    f32 ratio;
    f32 angleA;
    f32 angleB;
    f32 angle;
    f32 mul;

    chara = com->chara;
    player = chara->player;
    other = chara == &player->chara[0] ? &player->chara[1] : &player->chara[0];
    game = player->game;
    ten = &player->ten;
    rigid = &ten->rigid;
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    dir.x = rigid->rot[1][0];
    dir.y = rigid->rot[1][1];
    dir.z = rigid->rot[1][2];
    PSVECNormalize(&dir, &dir);
    speed = ten->angle;
    if (speed < 5.0f) {
        return 1;
    }
    vec = dir;
    vec.y = 0.0f;
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    ratio = (speed - 5.0f) / 25.0f;
    ratio = ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio);
    ratio = 0.5f + 0.5f * ratio;
    angleA = M575_ANGLE(-vec.x, -vec.z);
    vec = chara->rel;
    vec.y = 0.0f;
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    angleB = M575_ANGLE(vec.x, vec.z);
    angle = fn_1_30CC(angleB, angleA, 0.5f);
    vec.x = sin(3.141592653589793 * angle / 180.0);
    vec.y = 0.0f;
    vec.z = cos(3.141592653589793 * angle / 180.0);
    if (other->grabbed == 0 && other->dist > chara->dist) {
        ratio *= com->level == 0 ? 0.0f : (com->level == 1 ? 0.1f : 0.2f);
    }
    PSVECScale(&vec, &vec, 320.0f * ratio);
    com->goal = vec;
    if (speed > 15.0f) {
        if (game->frameCnt % 10 == 0) {
            com->dashReq = 1;
        }
    } else if (speed > 7.5f && game->frameCnt % 30 == 0) {
        com->dashReq = 1;
    }
    fn_1_8180(com);
    return 0;
}

static s32 fn_1_734C(M575Com *com)
{
    M575Char *chara;
    M575Player *player;
    M575Game *game;
    M575Ten *ten;
    M575Rigid *rigid;
    Vec vec;
    Vec up;
    f32 mag;
    f32 angleA;
    f32 angleB;
    f32 angle;

    chara = com->chara;
    player = chara->player;
    game = player->game;
    ten = &player->ten;
    rigid = (M575Rigid *)((char *)ten + 0x2C);
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    if (!chara->target) {
        return 1;
    }
    if (chara->target->active == 0) {
        return 1;
    }
    if (ten->angle > 15.0f) {
        return 1;
    }
    if (chara->target->type == 0) {
        if (chara->targetDist > 500.0f) {
            return 1;
        }
    } else if (chara->targetDist > 700.0f) {
        return 1;
    }
    if ((com->level == 0 || com->level == 1) && chara->dist > 350.0f) {
        com->goal = (Vec){ 0.0f, 0.0f, 0.0f };
        return 1;
    }
    vec = chara->target->rel;
    vec.y = 0.0f;
    mag = PSVECMag(&vec);
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    angleA = M575_ANGLE(vec.x, vec.z);
    vec = chara->rel;
    vec.y = 0.0f;
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    angleB = M575_ANGLE(vec.x, vec.z);
    angle = fn_1_30CC(angleB, angleA, 0.5f);
    vec.x = sin(3.141592653589793 * angle / 180.0);
    vec.y = 0.0f;
    vec.z = cos(3.141592653589793 * angle / 180.0);
    mag = mag < 150.0f ? 150.0f : mag;
    PSVECScale(&vec, &vec, mag);
    com->goal = vec;
    fn_1_8180(com);
    return 0;
}

static s32 fn_1_79A0(M575Com *com)
{
    M575Char *chara;
    M575Player *player;
    M575Ten *ten;
    M575Tubo *tubo;

    chara = com->chara;
    player = chara->player;
    ten = &player->ten;
    tubo = &player->tubo;
    if (chara->dist > 50.0f && chara->mgPlayer->mode != 1) {
        com->goal = (Vec){ 0.0f, 0.0f, 0.0f };
        fn_1_8180(com);
        return 1;
    }
    if (tubo->state == 0) {
        com->btnDown |= 0x100;
        com->btn |= 0x100;
    }
    return 0;
}

static s32 fn_1_7A80(M575Com *com)
{
    M575Char *chara;
    M575Player *player;
    M575Ten *ten;
    M575Game *game;
    M575Rigid *rigid;
    Vec vec;
    Vec rel;
    Vec up;
    f32 mul;
    f32 rnd;
    f32 mag;
    f32 angle;
    f32 angleB;

    chara = com->chara;
    player = chara->player;
    game = player->game;
    ten = &player->ten;
    rigid = &ten->rigid;
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    rel = chara->rel;
    PSVECSubtract(&com->wander, &rel, &vec);
    vec.y = 0.0f;
    mag = PSVECMag(&vec);
    if (mag < 10.0f) {
        rnd = frand() % 360;
        vec.x = sin(3.141592653589793 * rnd / 180.0);
        vec.y = 0.0f;
        vec.z = cos(3.141592653589793 * rnd / 180.0);
        mul = (f32)(frand() % 10000) / 10000.0f;
        mul = mul > 1.0f ? 1.0f : (mul < 0.5f ? 0.5f : mul);
        PSVECScale(&vec, &vec, 320.0f * mul);
        com->wander = vec;
    }
    vec = com->wander;
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    rnd = M575_ANGLE(vec.x, vec.z);
    vec = chara->rel;
    vec.y = 0.0f;
    if (vec.x || vec.z) {
        PSVECNormalize(&vec, &vec);
    }
    angleB = M575_ANGLE(vec.x, vec.z);
    angle = fn_1_30CC(angleB, rnd, 0.5f);
    vec.x = sin(3.141592653589793 * angle / 180.0);
    vec.y = 0.0f;
    vec.z = cos(3.141592653589793 * angle / 180.0);
    mag = PSVECMag(&com->wander);
    PSVECScale(&vec, &vec, mag);
    com->goal = vec;
    fn_1_8180(com);
    return 0;
}

static s32 fn_1_8180(M575Com *com)
{
    M575Char *chara;
    M575Player *player;
    M575Char *other;
    Vec diff;
    Vec diff2;
    Vec rel;
    f32 dist;
    f32 otherDist;
    f32 ratio;

    chara = com->chara;
    player = chara->player;
    other = chara == &player->chara[0] ? &player->chara[1] : &player->chara[0];
    rel = chara->rel;
    PSVECSubtract(&com->goal, &rel, &diff);
    diff.y = 0.0f;
    dist = PSVECMag(&diff);
    if (dist < 10.0f) {
        return 1;
    }
    PSVECSubtract(chara->pos, other->pos, &diff2);
    diff2.y = 0.0f;
    otherDist = PSVECMag(&diff2);
    if (dist < 100.0f && otherDist < 100.0f) {
        return 1;
    }
    if (com->dashHold != 0) {
        if (chara->mgPlayer->mode != 1) {
            com->dashHold = 0;
        } else if (dist > 60.0f) {
            com->btn |= 0x100;
        }
    } else if (com->dashReq != 0) {
        if (chara->mgPlayer->mode == 1) {
            com->dashReq = 0;
            com->dashHold = 1;
        } else if (dist > 60.0f) {
            com->btnDown |= 0x100;
            com->btn |= 0x100;
        } else {
            com->dashReq = 0;
        }
    }
    if (diff.x || diff.y || diff.z) {
        PSVECNormalize(&diff, &diff);
    }
    ratio = dist / 30.0f;
    ratio = ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio);
    diff.x = diff.x * ratio;
    diff.z = diff.z * ratio;
    com->smoothX = 0.8f * com->smoothX + 0.2f * diff.x;
    com->smoothY = 0.8f * com->smoothY + 0.2f * diff.z;
    com->stkX = (s8)(56.0f * com->smoothX);
    com->stkY = (s8)(56.0f * -com->smoothY);
    return 0;
}

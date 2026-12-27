#include "REL/carddll.h"

#include "game/hu3d.h"

#define _MATH_H
double sin(double x);

// unit functions
void fn_1_30E08(void);
s32 fn_1_30FA4(s32 mode, void *work);
void fn_1_31710(Vec *pos);
void fn_1_31788(Vec *target);
PORT_GLOBAL void fn_1_317F0(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3);
PORT_GLOBAL s32 fn_1_318E4(void);
PORT_GLOBAL s32 fn_1_319D4(f32 arg0);
static s32 fn_1_31C60(f32 arg0, Vec *arg1);
PORT_GLOBAL void fn_1_31AC0(Vec *arg0, Vec *arg1);

static s32 fn_1_31F84(void);
static void fn_1_320C4(Vec *arg0, Vec *arg1, Vec *arg2, s32 arg3, f32 arg4);
static s32 fn_1_3224C(f32 arg0, Vec *arg1, s32 arg2);

// externs from other units
extern void fn_1_9C74(Vec *out, s32 x, s32 y, s32 sx, s32 sy);
extern void fn_1_9DA8(Vec *out, CARDWORK *work);

Vec lbl_1_data_7B8 = { -50.0f, 3000.0f, 3000.0f };
Vec lbl_1_data_7C4 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_7D0 = { -50.0f, 0.0f, 0.0f };

s32 lbl_1_bss_1168[3];
s32 lbl_1_bss_1174;
Vec lbl_1_bss_1178;
Vec lbl_1_bss_1184;
Vec lbl_1_bss_1190;
Vec lbl_1_bss_119C;
f32 lbl_1_bss_11A8;
f32 lbl_1_bss_11AC;
s32 lbl_1_bss_11B0;
s32 lbl_1_bss_11B4;

void fn_1_30E08(void)
{
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraPosSetV(1, &lbl_1_data_7B8, &lbl_1_data_7C4, &lbl_1_data_7D0);
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraPosSetV(2, &lbl_1_data_7B8, &lbl_1_data_7C4, &lbl_1_data_7D0);
    lbl_1_bss_11B4 = 0;
    lbl_1_bss_11B0 = 0;
}

// NONMATCHING: minor if/else layout in modes 5/6/8
s32 fn_1_30FA4(s32 mode, void *work)
{
    Vec camPos;
    Vec up;
    Vec pos;
    CARDPLAYER *player;
    Vec camTarget;
    s32 done;
    CARDWORK *w;
    Vec target;
    Vec *vec;

    done = 0;
    if (mode < 9 && work != 0) {
        w = work;
        player = &w->player[w->g.idx[w->g.curPlayer]];
    }
    if (lbl_1_bss_11B4 == 0) {
        fn_1_31AC0(&camPos, &camTarget);
        switch (mode) {
            default:
            case 0:
                pos.x = 300.0f;
                pos.y = 5000.0f + (f32)((w->g.boardEnd - 6) * 800);
                pos.z = 5000.0f;
                target.x = pos.x;
                target.y = 0.0f;
                target.z = 0.0f;
                break;
            case 1:
                fn_1_9C74(&target, player->row, player->col, 1, 1);
                target.x += 150.0f;
                target.y += 100.0f;
                pos.x = target.x;
                pos.y = 1500.0f + target.y;
                pos.z = 3000.0f + target.z;
                break;
            case 2:
                fn_1_9DA8(&target, w);
                target.x += 100.0f;
                pos.x = target.x;
                pos.y = 1000.0f + target.y;
                pos.z = 2500.0f + target.z;
                break;
            case 3:
            case 8:
                fn_1_9DA8(&target, w);
                target.x += 100.0f;
                pos.x = 500.0f + target.x;
                pos.y = 1500.0f + target.y;
                pos.z = 2000.0f + target.z;
                break;
            case 4:
                fn_1_9DA8(&target, w);
                if (180.0f == player->angle) {
                    target.z -= 100.0f;
                } else if (0.0f == player->angle) {
                    target.z += 100.0f;
                } else if (-90.0f == player->angle) {
                    target.x -= 100.0f;
                } else {
                    target.x += 100.0f;
                }
                target.y += 200.0f;
                pos.x = target.x;
                pos.y = 500.0f + target.y;
                pos.z = 1800.0f + target.z;
                break;
            case 5:
                fn_1_9C74(&target, player->row, player->col, 1, 1);
                target.x += 20.0f;
                pos.x = target.x;
                pos.y = 2500.0f + target.y;
                pos.z = 100.0f + target.z;
                break;
            case 6:
                fn_1_9C74(&target, player->row, player->col, 1, 1);
                target.x += 80.0f;
                pos.x = target.x;
                pos.y = 2500.0f + target.y;
                pos.z = 100.0f + target.z;
                break;
            case 7:
                fn_1_9DA8(&target, w);
                target.x += 100.0f;
                target.y += 300.0f;
                pos.x = target.x;
                pos.y = 100.0f + target.y;
                pos.z = 2500.0f + target.z;
                break;
            case 9:
                vec = work;
                target.x = vec->x;
                target.y = vec->y;
                target.z = vec->z;
                target.y += 300.0f;
                pos.x = target.x;
                pos.y = 50.0f + target.y;
                pos.z = 2500.0f + target.z;
                break;
            case 10:
                vec = work;
                target.x = vec->x;
                target.y = vec->y;
                target.z = vec->z;
                target.y += 300.0f;
                pos.x = target.x;
                pos.y = 2500.0f + target.y;
                pos.z = 100.0f + target.z;
                break;
            case 11:
                vec = work;
                target.x = vec->x;
                target.y = vec->y;
                target.z = vec->z;
                target.x += 100.0f;
                target.y += 300.0f;
                pos.x = target.x;
                pos.y = 2500.0f + target.y;
                pos.z = 4000.0f + target.z;
                break;
        }
        fn_1_317F0(&camPos, &pos, &camTarget, &target);
        lbl_1_bss_11B4 = 1;
    } else {
        if (mode == 5 || mode == 6) {
            if (fn_1_31F84() != 0) {
                lbl_1_bss_11B4 = 0;
                done = 1;
            }
        } else if (mode == 8) {
            if (fn_1_319D4(lbl_1_bss_11A8) != 0) {
                lbl_1_bss_11B4 = 0;
                done = 1;
            } else {
                lbl_1_bss_11A8 -= 0.6f;
                if (lbl_1_bss_11A8 < 60.0f) {
                    lbl_1_bss_11A8 = 60.0f;
                }
            }
        } else {
            if (fn_1_318E4() != 0) {
                lbl_1_bss_11B4 = 0;
                done = 1;
            }
        }
    }
    return done;
}

void fn_1_31710(Vec *pos)
{
    lbl_1_data_7B8.x = pos->x;
    lbl_1_data_7B8.y = pos->y;
    lbl_1_data_7B8.z = pos->z;
    Hu3DCameraPosSetV(1, &lbl_1_data_7B8, &lbl_1_data_7C4, &lbl_1_data_7D0);
}

void fn_1_31788(Vec *target)
{
    lbl_1_data_7D0.x = target->x;
    lbl_1_data_7D0.z = target->z;
    Hu3DCameraPosSetV(1, &lbl_1_data_7B8, &lbl_1_data_7C4, &lbl_1_data_7D0);
}

PORT_GLOBAL void fn_1_317F0(Vec *arg0, Vec *arg1, Vec *arg2, Vec *arg3)
{
    lbl_1_bss_119C = *arg0;
    lbl_1_bss_1190 = *arg1;
    lbl_1_bss_1184 = *arg2;
    lbl_1_bss_1178 = *arg3;
    lbl_1_data_7B8 = *arg0;
    lbl_1_data_7D0 = *arg2;
    lbl_1_bss_11AC = 0.0f;
    lbl_1_bss_11A8 = 120.0f;
}

PORT_GLOBAL s32 fn_1_318E4(void)
{
    s32 done;

    done = 0;
    lbl_1_bss_11AC += 1.0f;
    if (fn_1_31C60(lbl_1_bss_11AC / 60.0f, &lbl_1_data_7C4) != 0) { // ORIGINAL BUG: the original call passes no Vec *up (garbage register); a valid up vector is passed here
        lbl_1_bss_11AC = 0.0f;
        lbl_1_data_7B8 = lbl_1_bss_1190;
        lbl_1_data_7D0 = lbl_1_bss_1178;
        done = 1;
    }
    return done;
}

PORT_GLOBAL s32 fn_1_319D4(f32 arg0)
{
    s32 done;

    done = 0;
    lbl_1_bss_11AC += 1.0f;
    if (fn_1_31C60(lbl_1_bss_11AC / arg0, &lbl_1_data_7C4) != 0) {
        lbl_1_bss_11AC = 0.0f;
        lbl_1_data_7B8 = lbl_1_bss_1190;
        lbl_1_data_7D0 = lbl_1_bss_1178;
        done = 1;
    }
    return done;
}

PORT_GLOBAL void fn_1_31AC0(Vec *arg0, Vec *arg1)
{
    *arg0 = lbl_1_data_7B8;
    *arg1 = lbl_1_data_7D0;
}

// NONMATCHING: fmul operand order
static void fn_1_31B04(f32 arg0, Vec *arg1, Vec *arg2, Vec *arg3)
{
    f32 ease;

    if (1.0f < arg0) {
        arg0 = 1.0f;
    }
    ease = (f32)(sin(3.141592653589793 * (double)(90.0f * arg0) / 180.0) * sin(3.141592653589793 * (double)(90.0f * arg0) / 180.0));
    arg3->x = arg1->x + ease * (arg2->x - arg1->x);
    arg3->y = arg1->y + ease * (arg2->y - arg1->y);
    arg3->z = arg1->z + ease * (arg2->z - arg1->z);
}

// NONMATCHING: f26/f27 register swap
static s32 fn_1_31C60(f32 arg0, Vec *arg1)
{
    Vec pos;
    Vec target;
    f32 t;
    f32 easePos;
    f32 easeT;
    f32 t2;
    double s;

    t = arg0;
    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(3.141592653589793 * (double)(90.0f * t) / 180.0);
    easePos = (f32)(sin(3.141592653589793 * (double)(90.0f * t) / 180.0) * s);
    pos.x = lbl_1_bss_119C.x + easePos * (lbl_1_bss_1190.x - lbl_1_bss_119C.x);
    pos.y = lbl_1_bss_119C.y + easePos * (lbl_1_bss_1190.y - lbl_1_bss_119C.y);
    pos.z = lbl_1_bss_119C.z + easePos * (lbl_1_bss_1190.z - lbl_1_bss_119C.z);
    t2 = arg0;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s = sin(3.141592653589793 * (double)(90.0f * t2) / 180.0);
    easeT = (f32)(sin(3.141592653589793 * (double)(90.0f * t2) / 180.0) * s);
    target.x = lbl_1_bss_1184.x + easeT * (lbl_1_bss_1178.x - lbl_1_bss_1184.x);
    target.y = lbl_1_bss_1184.y + easeT * (lbl_1_bss_1178.y - lbl_1_bss_1184.y);
    target.z = lbl_1_bss_1184.z + easeT * (lbl_1_bss_1178.z - lbl_1_bss_1184.z);
    Hu3DCameraPosSetV(1, &pos, arg1, &target);
    if (1.0f <= arg0) {
        return 1;
    }
    return 0;
}

static s32 fn_1_31F84(void)
{
    s32 done;

    done = 0;
    lbl_1_bss_11AC += 1.0f;
    if (fn_1_3224C(lbl_1_bss_11AC / 60.0f, &lbl_1_data_7C4, lbl_1_bss_11B0) != 0) {
        lbl_1_bss_11AC = 0.0f;
        lbl_1_data_7B8 = lbl_1_bss_1190;
        lbl_1_data_7D0 = lbl_1_bss_1178;
        if (lbl_1_bss_11B0 != 0) {
            lbl_1_bss_11B0 = 0;
            done = 1;
        } else {
            lbl_1_bss_11B0 += 1;
        }
    }
    return done;
}

// NONMATCHING: fmul operand order / fmr placement
static void fn_1_320C4(Vec *arg0, Vec *arg1, Vec *arg2, s32 arg3, f32 arg4)
{
    f32 ease;

    if (1.0f < arg4) {
        arg4 = 1.0f;
    }
    ease = (f32)(sin(3.141592653589793 * (double)(90.0f * arg4) / 180.0) * sin(3.141592653589793 * (double)(90.0f * arg4) / 180.0));
    if (arg3 == 0) {
        arg2->x = arg0->x + ease * (arg1->x - arg0->x);
        arg2->y = arg0->y;
        arg2->z = arg0->z;
        return;
    }
    arg2->x = arg1->x;
    arg2->y = arg0->y + ease * (arg1->y - arg0->y);
    arg2->z = arg0->z + ease * (arg1->z - arg0->z);
}

// NONMATCHING: f26/f27 register swap
static s32 fn_1_3224C(f32 arg0, Vec *arg1, s32 arg2)
{
    Vec pos;
    Vec target;
    f32 t;
    f32 easePos;
    f32 easeT;
    f32 t2;
    double s;

    t = arg0;
    if (1.0f < t) {
        t = 1.0f;
    }
    s = sin(3.141592653589793 * (double)(90.0f * t) / 180.0);
    easePos = (f32)(sin(3.141592653589793 * (double)(90.0f * t) / 180.0) * s);
    if (arg2 == 0) {
        pos.x = lbl_1_bss_119C.x + easePos * (lbl_1_bss_1190.x - lbl_1_bss_119C.x);
        pos.y = lbl_1_bss_119C.y;
        pos.z = lbl_1_bss_119C.z;
    } else {
        pos.x = lbl_1_bss_1190.x;
        pos.y = lbl_1_bss_119C.y + easePos * (lbl_1_bss_1190.y - lbl_1_bss_119C.y);
        pos.z = lbl_1_bss_119C.z + easePos * (lbl_1_bss_1190.z - lbl_1_bss_119C.z);
    }
    t2 = arg0;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    s = sin(3.141592653589793 * (double)(90.0f * t2) / 180.0);
    easeT = (f32)(sin(3.141592653589793 * (double)(90.0f * t2) / 180.0) * s);
    if (arg2 == 0) {
        target.x = lbl_1_bss_1184.x + easeT * (lbl_1_bss_1178.x - lbl_1_bss_1184.x);
        target.y = lbl_1_bss_1184.y;
        target.z = lbl_1_bss_1184.z;
    } else {
        target.x = lbl_1_bss_1178.x;
        target.y = lbl_1_bss_1184.y + easeT * (lbl_1_bss_1178.y - lbl_1_bss_1184.y);
        target.z = lbl_1_bss_1184.z + easeT * (lbl_1_bss_1178.z - lbl_1_bss_1184.z);
    }
    Hu3DCameraPosSetV(1, &pos, arg1, &target);
    if (1.0f <= arg0) {
        return 1;
    }
    return 0;
}

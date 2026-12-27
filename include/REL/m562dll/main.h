#ifndef _M562DLL_MAIN_H
#define _M562DLL_MAIN_H

#include "REL/m562dll.h"
#include "game/mg/timer.h"
#include "game/object.h"
#include "game/hu3d.h"

// Kill the minigame timer of a work area, as done inline all over main.c
#define M562_TIMER_KILL(work)                \
    do {                                     \
        MgTimerKill((work)->timer);          \
        if ((work)->timer->stopF == 0) {     \
            (work)->timer->stopF = 1;        \
            (work)->timer->mode = 1;         \
        }                                    \
        (work)->timer = NULL;                \
    } while (0)

// main.c
void fn_1_AC4(M562Work *work, OMOBJMAN *objman);
void fn_1_FB0(M562Work *work);
s32 fn_1_1330(M562Work *work, s32 arg);
void fn_1_16F0(M562Work *work, s16 mode);
void fn_1_1CB0(M562Work *work, s16 mode, s32 arg);
void fn_1_1D9C(M562Work *work);
s32 fn_1_1F54(M562Work *work);
s32 fn_1_2034(M562Work *work);
s32 fn_1_21DC(void);
void fn_1_21E4(HU3DMODEL *modelP, Mtx mtx);
void fn_1_2FF4(Vec *a, Vec *b, GXColor *color);
void fn_1_30CC(Vec *center, GXColor *color, float radius);
void fn_1_323C(Vec *a, Vec *b, Vec *c, Vec *d, GXColor *color);
void fn_1_337C(Quaternion *out, Vec *a, Vec *b);
float fn_1_36EC(float cur, float target, float rate);

#endif

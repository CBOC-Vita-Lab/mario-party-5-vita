// The original camera.c did not pull in math.h (no sqrtf pool constants in its .rodata),
// so block it here and declare the libm functions that are used.
#define _MATH_H
#include "game/audio.h"
#ifdef TARGET_PC
#include "port/play_options.h"
#define MUL_SHAKE *PortShake() // Settings > Screen Shake
#else
#define MUL_SHAKE
#endif
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/object.h"

#include "REL/m534Dll.h"

double sin(double);
double cos(double);

// TODO(shared header): provided by stage.c
s32 fn_1_49BC(void);
s32 fn_1_4624(void);

s32 fn_1_1840(f32 x);
s32 fn_1_189C(Vec *pos);
void fn_1_1930(s32 seId, Vec *pos);
void fn_1_1A74(OMOBJ *obj);
void fn_1_1F1C(OMOBJ *obj);
void fn_1_2130(s32 from, s32 to, f32 t);

// Camera key frames: look-at position, then rotation (x, y) and zoom
typedef struct M534CamKey_s {
    Vec center;
    Vec rotZoom;
} M534CamKey;

M534CamKey lbl_1_data_50[6] = {
    { { 0.0f, 0.0f, -800.0f }, { -60.0f, 0.0f, 3200.0f } },
    { { 0.0f, 0.0f, -170.0f }, { -25.0f, 0.0f, 1000.0f } },
    { { 0.0f, 0.0f, -520.0f }, { -45.0f, 0.0f, 800.0f } },
    { { 0.0f, 200.0f, 0.0f }, { -2.5f, 0.0f, 810.0f } },
    { { -170.0f, 100.0f, 0.0f }, { -2.5f, 0.0f, 450.0f } },
    { { 170.0f, 100.0f, 0.0f }, { -2.5f, 0.0f, 450.0f } },
};

s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;

s32 fn_1_1840(f32 x)
{
    s32 pan;

    x *= 0.11111111f;
    pan = 32.0f + x;
    if (pan < 0x20) {
        pan = 0x20;
    }
    if (pan > 0x60) {
        pan = 0x60;
    }
    return pan;
}

s32 fn_1_189C(Vec *pos)
{
    Vec screen;

    Hu3D3Dto2D(pos, 1, &screen);
    return fn_1_1840(screen.x);
}

void fn_1_1930(s32 seId, Vec *pos)
{
    Vec screen;
    s32 pan;

    Hu3D3Dto2D(pos, 1, &screen);
    pan = fn_1_1840(screen.x);
    HuAudFXPlayPan(seId, pan);
}

OMOBJFUNC fn_1_19E8(OMOBJMAN *objman)
{
    M534CamKey *key = lbl_1_data_50;

    Center = key->center;
    CRot.x = key->rotZoom.x;
    CRot.y = key->rotZoom.y;
    CRot.z = 0.0f;
    CZoom = key->rotZoom.z;
    return fn_1_1A74;
}

// NONMATCHING: register allocation of locals (from/to/start/next) and one frsp
void fn_1_1A74(OMOBJ *obj)
{
    M534Work *work;
    u32 start;
    u32 next;
    s32 from;
    s32 to;
    f32 t;
    f32 div;
    f32 shake;

    work = obj->data;
    from = -1;
    to = -1;
    start = 0;
    div = 1.0f;
    next = 7;
    shake = 0.0f;
    fn_1_444(obj);
    switch (work->camState) {
        case 0:
            lbl_1_bss_28 = -1;
        case 1:
            from = 1;
            to = 1;
            start = 0x3C;
            next = 2;
            break;
        case 2:
            next = 3;
            break;
        case 3:
            from = 1;
            to = 2;
            start = 0x1E;
            div = 24.0f;
            next = 4;
            break;
        case 4:
            to = 2;
            from = to;
            shake = (f32)(f32)work->camState;
            if (shake > 10.0) {
                shake = 10.0f;
            }
            start = 0x2A;
            next = 5;
            if (lbl_1_bss_28 == -1) {
                lbl_1_bss_28 = HuAudFXPlay(0x7BB);
            }
            break;
        case 5:
            to = 2;
            from = to;
            shake = 20.0f;
            start = 0xC;
            next = 6;
            if (lbl_1_bss_28 != -1) {
                HuAudFXFadeOut(lbl_1_bss_28, 0x1E);
                lbl_1_bss_28 = -1;
            }
            break;
        case 6:
            from = 2;
            to = 3;
            start = 0xC;
            div = 60.0f;
            next = 7;
            break;
        case 7:
            fn_1_518(obj);
        default:
            return;
    }
    if (work->camTimer < start) {
        t = 0.0f;
    }
    else {
        t = (1.0f / div) * (work->camTimer - start);
        if (t >= 1.0) {
            t = 1.0f;
        }
        else {
            t = sin(1.5707963267948966 * t);
        }
    }
    if (t >= 1.0) {
        work->camState = next;
        work->camTimer = 0;
    }
    if (from >= 0) {
        fn_1_2130(from, to, t);
    }
    if (shake > 0.0f) {
        t = 1.5707963267948966 * (f32)(work->camTimer & 3);
        shake = shake MUL_SHAKE;
        Center.x += shake * sin(t);
        Center.z += shake * cos(t);
    }
}

OMOBJFUNC fn_1_1DF4(OMOBJMAN *objman, OMOBJ *obj)
{
    M534Work *work;
    s32 i;

    work = obj->data;
    switch (fn_1_4624()) {
        case 1:
            work->winSide = 1;
            break;
        case -1:
            work->winSide = 2;
            break;
        case 0:
        default:
            work->winSide = 0;
            break;
    }
    for (i = 0; i < 4; i++) {
        work->winner[i] = -1;
        if ((work->winSide == 1 && work->side[i] == 0) || (work->winSide == 2 && work->side[i] == 1)) {
            work->winner[i] = work->team[i];
        }
    }
    work->resultState = 1;
    work->resultTimer = 0;
    lbl_1_bss_2C = -1;
    return fn_1_1F1C;
}

void fn_1_1F1C(OMOBJ *obj)
{
    M534Work *work;
    s32 i;

    work = obj->data;
    fn_1_444(obj);
    switch (work->resultState) {
        case 1:
            if (fn_1_49BC() != 0) {
                work->resultTimer = 0;
                if (work->winSide == 0) {
                    lbl_1_bss_2C = GameMesCreate(2, 2);
                    work->resultState = 4;
                    HuAudJinglePlay(0x7B);
                    return;
                }
                work->resultState = 2;
            }
            break;
        case 2:
            work->resultState = 3;
            work->resultTimer = 0;
            break;
        case 3:
            if (!((f64)work->resultTimer < 12.0)) {
                lbl_1_bss_2C = GameMesCreate(4, 3, work->winner[0], work->winner[1], work->winner[2], work->winner[3]);
                work->resultState = 4;
                work->resultTimer = 0;
                for (i = 0; i < 4; i++) {
                    if (work->winner[i] >= 0) {
                        GWMgCoinBonusSet(i, GWMgCoinBonusGet(i) + 10);
                    }
                }
                HuAudJinglePlay(0x79);
                return;
            }
            break;
        case 4:
            if (!((f64)work->resultTimer < 210.0)) {
                work->resultState = 5;
                fn_1_518(obj);
            }
            break;
    }
}

void fn_1_2130(s32 from, s32 to, f32 t)
{
    Vec v;
    M534CamKey *a;
    M534CamKey *b;

    if (from < 0) {
        if (to >= 0) {
            from = to;
            goto set;
        }
    }
    else {
set:
        if (to < 0) {
            to = from;
        }
        a = &lbl_1_data_50[from];
        b = &lbl_1_data_50[to];
        PSVECSubtract(&b->center, &a->center, &v);
        PSVECScale(&v, &v, t);
        PSVECAdd(&a->center, &v, &v);
        Center = v;
        PSVECSubtract(&b->rotZoom, &a->rotZoom, &v);
        PSVECScale(&v, &v, t);
        PSVECAdd(&a->rotZoom, &v, &v);
        CRot.x = v.x;
        CRot.y = v.y;
        CRot.z = 0.0f;
        CZoom = v.z;
    }
}

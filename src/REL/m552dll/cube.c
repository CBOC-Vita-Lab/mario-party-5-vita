#define _MATH_H
#include "REL/m552dll.h"

#include "game/frand.h"
#include "game/hsfformat.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "dolphin/mtx.h"
#include "string.h"

// Piece sizes: (w, h) per shape.
s32 lbl_1_data_410[0x16] = {
    1, 1,
    1, 2,
    1, 3,
    1, 4,
    2, 2,
    2, 3,
    2, 4,
    3, 3,
    3, 4,
    4, 4,
    5, 5,
};
// Shape centre offsets (x, y) per shape.
f32 lbl_1_data_468[0xC] = {
    0.0f, 0.0f,
    0.0f, 50.0f,
    0.0f, 0.0f,
    0.0f, 50.0f,
    50.0f, 50.0f,
    50.0f, 0.0f,
};
// Piece heights (used for spawn spacing).
f32 lbl_1_data_498[6] = { 100.0f, 200.0f, 300.0f, 400.0f, 200.0f, 300.0f };
#ifdef TARGET_PC /* -1: no piece there yet; the original read the 0.0f in front of the table */
#define PIECE_H(type) (((type) < 0) ? 0.0f : lbl_1_data_498[type])
#else
#define PIECE_H(type) lbl_1_data_498[type]
#endif
// 5x5 cell masks of the six piece shapes (1 = filled).
s8 lbl_1_data_4B0[6][25] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0 },
};
// Last shape picked and how many times in a row.
s32 lbl_1_data_548[2] = { -1, 0 };

s32 lbl_1_bss_4920;

#define PLY(i) (lbl_1_bss_3700.p[(i)])
#define HELD(i) (*(M552Cube *)&lbl_1_bss_3700.p[(i)].held)

static u8 fn_1_78EC(void);
static s32 fn_1_7CBC(s16 arg0, s8 arg1);
s32 fn_1_8C88(s32 arg0);

void fn_1_7888(void);
s32 fn_1_7A40(void);
void fn_1_7DE4(s16 arg0);
void fn_1_82BC(s32 arg0);
void fn_1_8644(s32 arg0, s32 arg1);
void fn_1_879C(s32 arg0, s32 arg1);
void fn_1_88EC(void);
s32 fn_1_8D4C(s32 arg0, s32 arg1, f32 arg2);
void fn_1_8F2C(s32 arg0, s32 arg1);

void fn_1_7888(void)
{
    s32 i;

    memset(&lbl_1_bss_3700, 0, 0x1094);
    for (i = 0; i < 0x14; i++) {
        lbl_1_bss_3700.cube[i].type = -1;
    }
}

// Picks a random piece shape, weighted, avoiding the same shape more than three times in a row.
static u8 fn_1_78EC(void)
{
    u8 w[6] = { 0x25, 0x1E, 0x1E, 0x0A, 0x0B, 0x0A };
    u8 sum;
    u8 i;
    u8 r;

    r = rand8() % 0x80;
    i = 0;
    sum = 0;
    for (; i < 6; i++) {
        sum += w[i];
        if (sum > r) {
            break;
        }
    }
    if (i == lbl_1_data_548[0]) {
        lbl_1_data_548[1]++;
        if (lbl_1_data_548[1] == 3) {
            i = (i + 1) % 3;
        }
    } else {
        lbl_1_data_548[0] = i;
        lbl_1_data_548[1] = 0;
    }
    return i;
}

s32 fn_1_7A40(void)
{
    s32 ret;
    s32 prev;
    M552Cube *c;

    ret = 0;
    c = &lbl_1_bss_3700.cube[lbl_1_bss_3700.cubeIdx];
    if (c->type < 0) {
        c->type = fn_1_78EC();
    }
    prev = lbl_1_bss_3700.cubeIdx - 1;
    if (prev < 0) {
        prev = 0x13;
    }
    if (lbl_1_bss_3700.cube[prev].on == 0) {
        lbl_1_bss_3700.cube[prev].y -= 8.5f;
    }
    if (lbl_1_bss_3700.cube[prev].y
        < 1050.0f - (155.0f + (PIECE_H(lbl_1_bss_3700.cube[prev].type) + lbl_1_data_498[c->type]) * 0.5f)) {
        ret = c->type + 1;
    }
    return ret;
}

// Checks that enough free effect slots of colour arg1 exist for a piece of shape arg0.
static s32 fn_1_7CBC(s16 arg0, s8 arg1)
{
    s32 need[6] = { 1, 2, 3, 4, 4, 6 };
    s32 free;
    s32 i;
    M552Cube *h;

    free = 0;
    for (i = 0; i < 0x28; i++) {
        if (lbl_1_bss_1340[i + arg1 * 0x28].state == 0) {
            free++;
        }
    }
    for (i = 0; i < 2; i++) {
        h = &HELD(i);
        if (h->on != 0 && h->grid[12] == arg1 + 1) {
            free -= need[h->type];
        }
    }
    if (free - need[arg0] >= 0) {
        return 1;
    }
    return 0;
}

// Spawns the next piece(s) of shape arg0.
void fn_1_7DE4(s16 arg0)
{
    s32 sp8;
    s32 cnt;
    s32 j;
    s32 i;
    s8 color;
    M552Cube *c;
    M552Cube *h;

    cnt = 1;
    sp8 = 0;
    color = rand8() % 4;
    while (1) {
        if (fn_1_7CBC(arg0, color) != 0) {
            break;
        }
        color = (color + 1) % 4;
    }
    if (arg0 == 0) {
        if (rand8() < 0x80) {
            cnt++;
        }
    }
    if (arg0 == 1) {
        if (rand8() < 0x60) {
            cnt++;
        }
    }
    if (arg0 == 2) {
        if (rand8() < 0x40) {
            cnt++;
        }
    }
    if (arg0 == 3) {
        if (rand8() < 0x20) {
            cnt++;
        }
    }
    if (cnt == 2) {
        lbl_1_bss_4920++;
    } else {
        lbl_1_bss_4920 = 0;
    }
    for (j = 0; j < cnt; j++) {
        c = &lbl_1_bss_3700.cube[lbl_1_bss_3700.cubeIdx];
        c->on = 1;
        c->type = arg0;
        for (i = 0; i < 0x19; i++) {
            c->grid[i] = lbl_1_data_4B0[c->type][i];
            if (c->grid[i] != 0) {
                c->grid[i] = color + 1;
            }
        }
        c->y = 1050.0f;
        if (cnt > 1) {
            c->x = (f32)(j * 0xC8 - 0x64);
            color = (color + 1) % 4;
            while (1) {
                if (fn_1_7CBC(arg0, color) != 0) {
                    break;
                }
                color = (color + 1) % 4;
            }
        } else {
            c->x = 0.0f;
        }
        fn_1_8C88(lbl_1_bss_3700.cubeIdx);
        fn_1_8F2C(lbl_1_bss_3700.cubeIdx, 0);
        lbl_1_bss_3700.cubeIdx = (lbl_1_bss_3700.cubeIdx + 1) % 20;
    }
}

// Converts the fighter's dropped/held piece into the dedicated 'ghost' effect models.
void fn_1_82BC(s32 arg0)
{
    f32 time;
    s32 col;
    s32 i;
    s32 n;
    M552Eff *eff;

    time = -1.0f;
    n = 0;
    for (i = 0; i < 0x19; i++) {
        if (HELD(arg0).grid[i] != 0) {
            eff = &lbl_1_bss_1340[HELD(arg0).mdl[i].idx];
            if (n == 0) {
                time = Hu3DMotionTimeGet(eff->mdl);
                col = HELD(arg0).grid[i] - 1;
            }
            if (lbl_1_bss_530[n + arg0 * 6].state != 0) {
                Hu3DModelKill(lbl_1_bss_530[n + arg0 * 6].mdl);
            }
            lbl_1_bss_530[n + arg0 * 6].state = 1;
            lbl_1_bss_530[n + arg0 * 6].mdl = Hu3DModelLink(lbl_1_bss_490[col].mdl);
            Hu3DModelAttrSet(lbl_1_bss_530[n + arg0 * 6].mdl, 1);
            Hu3DModelPosSetV(lbl_1_bss_530[n + arg0 * 6].mdl, &lbl_1_bss_1340[HELD(arg0).mdl[i].idx].pos);
            lbl_1_bss_530[n + arg0 * 6].pos.x = lbl_1_bss_1340[HELD(arg0).mdl[i].idx].pos.x;
            lbl_1_bss_530[n + arg0 * 6].pos.y = lbl_1_bss_1340[HELD(arg0).mdl[i].idx].pos.y;
            lbl_1_bss_530[n + arg0 * 6].pos.z = lbl_1_bss_1340[HELD(arg0).mdl[i].idx].pos.z;
            Hu3DMotionTimeSet(lbl_1_bss_530[n + arg0 * 6].mdl, time);
            Hu3DMotionSpeedSet(lbl_1_bss_530[n + arg0 * 6].mdl, 2.0f);
            Hu3DModelAttrReset(lbl_1_bss_530[n + arg0 * 6].mdl, 0x40000001);
            eff->cnt = 0;
            Hu3DModelCameraSet(lbl_1_bss_530[n + arg0 * 6].mdl, 2);
            n++;
        }
        if (n >= 6) {
            break;
        }
    }
}

void fn_1_8644(s32 arg0, s32 arg1)
{
    s32 i;
    M552Eff *eff;

    for (i = 0; i < 0x19; i++) {
        if (HELD(arg0).grid[i] != 0) {
            eff = &lbl_1_bss_1340[HELD(arg0).mdl[i].idx];
            if (arg1 != 0) {
                Hu3DModelAttrReset(eff->mdl, 1);
            } else {
                Hu3DModelAttrSet(eff->mdl, 1);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_530[i + arg0 * 6].state != 0) {
            if (arg1 != 0) {
                Hu3DModelAttrSet(lbl_1_bss_530[i + arg0 * 6].mdl, 1);
            } else {
                Hu3DModelAttrReset(lbl_1_bss_530[i + arg0 * 6].mdl, 1);
            }
        }
    }
}

// Releases a piece (arg1 == 0: pool piece arg0, otherwise fighter arg0's held piece).
void fn_1_879C(s32 arg0, s32 arg1)
{
    M552Cube *c;
    s32 i;
    M552Eff *eff;

    if (arg1 == 0) {
        c = &lbl_1_bss_3700.cube[arg0];
        c->type = -1;
    } else {
        c = &HELD(arg0);
    }
    c->on = 0;
    for (i = 0; i < 0x19; i++) {
        if (c->grid[i] != 0) {
            eff = &lbl_1_bss_1340[c->mdl[i].idx];
            eff->state = 0;
            Hu3DModelAttrSet(eff->mdl, 1);
        }
    }
    if (arg1 != 0) {
        for (i = 0; i < 6; i++) {
            if (lbl_1_bss_530[i + arg0 * 6].state != 0) {
                Hu3DModelKill(lbl_1_bss_530[i + arg0 * 6].mdl);
                lbl_1_bss_530[i + arg0 * 6].state = 0;
            }
        }
    }
}

// Scrolls the falling pieces and spawns new ones.
void fn_1_88EC(void)
{
    s32 i;
    s32 k;
    s32 ret;
    s32 prev;
    M552Cube *c;
    M552Eff *eff;

    for (i = 0; i < 0x14; i++) {
        if (lbl_1_bss_3700.cube[i].on != 0) {
            lbl_1_bss_3700.cube[i].y -= 8.5f;
            fn_1_8F2C(i, 0);
            if (lbl_1_bss_3700.cube[i].y < -1050.0f) {
                c = &lbl_1_bss_3700.cube[i];
                c->type = -1;
                c->on = 0;
                for (k = 0; k < 0x19; k++) {
                    if (c->grid[k] != 0) {
                        eff = &lbl_1_bss_1340[c->mdl[k].idx];
                        eff->state = 0;
                        Hu3DModelAttrSet(eff->mdl, 1);
                    }
                }
            }
        }
    }
    ret = 0;
    c = &lbl_1_bss_3700.cube[lbl_1_bss_3700.cubeIdx];
    if (c->type < 0) {
        c->type = fn_1_78EC();
    }
    prev = lbl_1_bss_3700.cubeIdx - 1;
    if (prev < 0) {
        prev = 0x13;
    }
    if (lbl_1_bss_3700.cube[prev].on == 0) {
        lbl_1_bss_3700.cube[prev].y -= 8.5f;
    }
    if (lbl_1_bss_3700.cube[prev].y
        < 1050.0f - (155.0f + (PIECE_H(lbl_1_bss_3700.cube[prev].type) + lbl_1_data_498[c->type]) * 0.5f)) {
        ret = c->type + 1;
    }
    if (ret != 0) {
        fn_1_7DE4(ret - 1);
    }
}

// Creates the effect models for all cells of pool piece arg0; returns 1 if a slot was unavailable.
s32 fn_1_8C88(s32 arg0)
{
    s32 sp8;
    s32 ret;
    s32 i;
    M552Cube *c;

    sp8 = arg0;
    ret = 0;
    c = &lbl_1_bss_3700.cube[sp8];
    for (i = 0; i < 0x19; i++) {
        if (c->grid[i] != 0) {
            c->mdl[i].idx = fn_1_8D4C(c->grid[i], 0, -1.0f);
            if (c->mdl[i].idx < 0) {
                ret = 1;
#ifdef TARGET_PC
                // ORIGINAL BUG: -1 (no free effect slot) is later used as an index into lbl_1_bss_1340
                c->mdl[i].idx = 0;
#endif
            }
        }
    }
    return ret;
}

// Takes a free effect model of colour arg0 (arg1 != 0: from the second bank) and starts it; returns its slot or -1.
s32 fn_1_8D4C(s32 arg0, s32 arg1, f32 arg2)
{
    s32 j;
    s32 n;
    s32 i;
    M552Eff *e;
    HU3DMODEL *m;
    HSFDATA *hsf;
    HSFMATERIAL *mat;

    if (arg1 != 0) {
        n = 0xC;
        e = &lbl_1_bss_1340[(arg0 - 1) * 0xC + 0xA0];
    } else {
        n = 0x28;
        e = &lbl_1_bss_1340[(arg0 - 1) * 0x28];
    }
    for (i = 0; i < n; i++, e++) {
        if (e->state == 0) {
            break;
        }
    }
    if (i == n) {
        return -1;
    }
    e->state = 1;
    Hu3DModelPosSet(e->mdl, 0.0f, 0.0f, -500.0f);
    Hu3DModelAttrReset(e->mdl, 1);
    if (arg2 < 0.0f) {
        Hu3DMotionTimeSet(e->mdl, 0.0f);
    } else {
        Hu3DMotionTimeSet(e->mdl, arg2);
    }
    Hu3DMotionSpeedSet(e->mdl, 2.0f);
    Hu3DModelAttrReset(e->mdl, 0x40000001);
    e->cnt = 0;
    m = &Hu3DData[e->mdl];
    hsf = m->hsf;
    mat = hsf->material;
    for (j = 0; j < m->hsf->materialNum; j++, mat++) {
        mat->invAlpha = 0.0f;
    }
    if (arg1 != 0) {
        i += (arg0 - 1) * 0xC + 0xA0;
    } else {
        i += (arg0 - 1) * 0x28;
    }
    return i;
}

// Positions all cell effect models of a piece (arg1 == 0: pool piece arg0, else fighter arg0's held piece).
void fn_1_8F2C(s32 arg0, s32 arg1)
{
    Mtx rot;
    Mtx trans;
    s32 n;
    s32 y;
    s32 x;
    M552Cube *c;
    M552Eff *eff;

    if (arg1 == 0) {
        c = &lbl_1_bss_3700.cube[arg0];
    } else {
        c = &HELD(arg0);
    }
    PSMTXRotRad(rot, 'z', 0.017453292f * c->ang);
    n = 0;
    for (y = 0; y < 5; y++) {
        for (x = 0; x < 5; x++) {
            if (c->grid[x + y * 5] != 0) {
                eff = &lbl_1_bss_1340[c->mdl[x + y * 5].idx];
                eff->pos.x = (-200.0f + 100.0f * (f32)x) - lbl_1_data_468[c->type * 2];
                eff->pos.y = -200.0f + 100.0f * (f32)y + lbl_1_data_468[c->type * 2 + 1];
                PSMTXTrans(trans, eff->pos.x, eff->pos.y, c->z);
                PSMTXConcat(rot, trans, trans);
                eff->pos.x = trans[0][3];
                eff->pos.y = trans[1][3];
                eff->pos.z = trans[2][3];
                eff->pos.x += c->x;
                eff->pos.y += c->y;
                if (arg1 != 0) {
                    lbl_1_bss_530[n + arg0 * 6].pos.x = eff->pos.x;
                    lbl_1_bss_530[n + arg0 * 6].pos.y = eff->pos.y;
                    lbl_1_bss_530[n + arg0 * 6].pos.z = eff->pos.z;
                    n++;
                }
            }
        }
    }
}

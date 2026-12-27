#define _MATH_H
#include "REL/m552dll.h"

#include "game/frand.h"
#include "string.h"

// CPU player state (0x7C bytes), one per fighter.
typedef struct M552Com {
    s32 lvl;            /* 0x00 CPU level (difficulty + 1) */
    s32 mode;           /* 0x04 0 = pick wait, 1 = play, 3 = countdown */
    s32 st;             /* 0x08 play step */
    u8 padC[4];
    s32 next;           /* 0x10 mode after the countdown */
    s32 timer;          /* 0x14 */
    u8 pad18[0xC];
    s32 target;         /* 0x24 pool piece being chased (-1 none) */
    s32 cell;           /* 0x28 target board cell */
    u8 pad2C[0x40];
    s32 type;           /* 0x6C piece shape picked up */
    u8 pad70[0xC];
} M552Com;              /* size 0x7C */

extern s32 lbl_1_data_410[];

void fn_1_91BC(void);
void fn_1_9238(s32 arg0);
static s32 fn_1_92BC(s32 arg0, s32 arg1);
s32 fn_1_9460(s32 arg0, s32 arg1, s32 arg2);
s32 fn_1_9718(s32 arg0, s32 arg1); // arg1 is unused; the original caller passes 0
s32 fn_1_9EE8(s32 arg0, s32 arg1);
void fn_1_A7AC(s32 arg0);
void fn_1_A8F4(s32 arg0);
void fn_1_B2C0(s32 arg0);

s32 lbl_1_data_550[2][2] = { { 0, 0 }, { 0, 0 } };
s32 lbl_1_data_560[2] = { 0, 0 };

f32 lbl_1_bss_4928[2];
M552Com lbl_1_bss_4930[2];

#define PLY(i) (lbl_1_bss_3700.p[(i)])
#define WK lbl_1_bss_4794
#define COM(i) (lbl_1_bss_4930[(i)])

void fn_1_91BC(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        memset(&lbl_1_bss_4930[i], 0, 0x7C);
        lbl_1_bss_4930[i].lvl = WK.rec[i].dif;
    }
}

void fn_1_9238(s32 arg0)
{
    switch (COM(arg0).mode) {
        case 0:
            fn_1_A7AC(arg0);
            return;
        case 1:
            fn_1_A8F4(arg0);
            return;
        case 3:
            fn_1_B2C0(arg0);
        case 2:
            return;
    }
}

static s32 fn_1_92BC(s32 arg0, s32 arg1)
{
    s32 tblA[4] = { 0x4B, 0x1E, 0xA, 0x0 };
    s32 tblB[4] = { 0x4B, 0xF, 0xA, 0x0 };
    s32 tblC[4] = { 0x4B, 0x5, 0x1, 0x1 };
    s32 ret = 0;

    switch (arg1) {
        case 0:
            ret = tblA[COM(arg0).lvl - 1];
            ret += rand8() % 10;
            break;
        case 1:
            ret = tblB[COM(arg0).lvl - 1];
            ret += rand8() % 10;
            break;
        case 2:
            ret = tblC[COM(arg0).lvl - 1];
            ret += 2;
            break;
    }
    return ret;
}

// arg2 < 0: bit mask (bit k = shape k) of shapes that fit at board cell arg1; otherwise 0/1 = orientation
// that fits shape arg2 there, 2 = does not fit.
s32 fn_1_9460(s32 arg0, s32 arg1, s32 arg2)
{
    s32 col;
    s32 row;
    s32 mask;
    s32 bit;
    s32 s;
    s32 r;
    s32 w;
    s32 h;
    s32 sum;
    s32 x;
    s32 y;

    col = arg1 % 5;
    row = arg1 / 5;
    mask = 0;
    if (arg2 < 0) {
        s = 1;
        bit = 2;
        for (; s < 6; s++, bit *= 2) {
            for (r = 0; r < 2; r++) {
                if (r == 0) {
                    w = lbl_1_data_410[s * 2];
                    h = lbl_1_data_410[s * 2 + 1];
                } else {
                    w = lbl_1_data_410[s * 2 + 1];
                    h = lbl_1_data_410[s * 2];
                }
                sum = 1;
                if (col + w <= 5 && row + h <= 7) {
                    sum = 0;
                    for (y = row; y < row + h; y++) {
                        for (x = col; x < col + w; x++) {
                            sum += PLY(arg0).board[x + y * 5];
                        }
                    }
                    if (sum == 0) {
                        break;
                    }
                }
            }
            if (sum == 0) {
                mask += bit;
            }
        }
        return mask;
    }
    for (r = 0; r < 2; r++) {
        if (r == 0) {
            w = lbl_1_data_410[arg2 * 2];
            h = lbl_1_data_410[arg2 * 2 + 1];
        } else {
            w = lbl_1_data_410[arg2 * 2 + 1];
            h = lbl_1_data_410[arg2 * 2];
        }
        if (col + w <= 5 && row + h <= 7) {
            sum = 0;
            for (y = row; y < row + h; y++) {
                for (x = col; x < col + w; x++) {
                    sum += PLY(arg0).board[x + y * 5];
                }
            }
            if (sum == 0) {
                break;
            }
        }
    }
    return r;
}

// Chooses a pool piece for the CPU and its destination cell (stored in COM(arg0).cell); returns the pool index or -1.
s32 fn_1_9718(s32 arg0, s32 arg1)
{
    f32 best = -1.0f;
    volatile s32 sp8;
    s32 bits[7] = { 1, 2, 4, 8, 0x10, 0x20, 0x40 };
    s8 idx[8];
    f32 miny;
    f32 dx;
    f32 dy;
    s32 i;
    s32 c;
    s32 cell;
    s8 n;
    s32 acc;
    s32 mask;
    s32 shape;

    miny = PLY(arg0).pos.y - 350.0f;
    if (miny < -400.0f) {
        miny = -400.0f;
    }
    i = 0;
    mask = 0;
    n = 0;
    for (; i < 0x14; i++) {
        if (lbl_1_bss_3700.cube[i].on != 0 && lbl_1_bss_3700.cube[i].y > miny && lbl_1_bss_3700.cube[i].y < 300.0f) {
            idx[n] = i;
            n++;
            mask |= bits[lbl_1_bss_3700.cube[i].type];
            if (n >= 8) {
                break;
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    i = 0;
    cell = -1;
    acc = 0;
    for (; i < 0x23; i++) {
        if (arg0 != 0) {
            c = i;
        } else {
            c = (4 - i % 5) + i / 5 * 5;
        }
        if (PLY(arg0).board[c] == 0) {
            cell = c;
            acc |= fn_1_9460(arg0, c, -1);
        }
    }
    if ((acc & mask) != 0) {
        cell = -1;
    }
    if (cell < 0) {
        acc &= mask;
        i = 0;
        cell = 2;
        for (; i < 5; i++, cell *= 2) {
            if ((acc & cell) != 0) {
                shape = i + 1;
            }
        }
        i = 0;
        cell = 0;
        for (; i < n; i++) {
            if (shape == lbl_1_bss_3700.cube[idx[i]].type) {
                dx = lbl_1_bss_3700.cube[idx[i]].x - PLY(arg0).pos.x;
                dy = lbl_1_bss_3700.cube[idx[i]].y - PLY(arg0).pos.y;
                miny = dy * dy + dx * dx;
                if (best == -1.0 || best > miny) {
                    best = miny;
                    cell = i;
                }
            }
        }
        i = 0;
        for (; i < 0x23; i++) {
            if (arg0 != 0) {
                if (i < 0x15) {
                    c = i % 3 + i / 3 * 5;
                } else {
                    c = (i - 0x15) / 7 + (i - 0x15) % 7 * 5 + 3;
                }
            } else if (i < 0x15) {
                c = i / 3 * 5 + 4 - i % 3;
            } else {
                c = (i - 0x15) % 7 * 5 + 1 - (i - 0x15) / 7;
            }
            sp8 = fn_1_9460(arg0, c, shape);
            if (sp8 != 2) {
                break;
            }
        }
        COM(arg0).cell = c;
        return idx[cell];
    }
    i = 0;
    for (; i < 0x23; i++) {
        if (arg0 != 0) {
            if (i < 0x15) {
                c = i % 3 + i / 3 * 5;
            } else {
                c = (i - 0x15) / 7 + (i - 0x15) % 7 * 5 + 3;
            }
        } else if (i < 0x15) {
            c = i / 3 * 5 + 4 - i % 3;
        } else {
            c = (i - 0x15) % 7 * 5 + 1 - (i - 0x15) / 7;
        }
        if (PLY(arg0).board[c] == 0) {
            break;
        }
    }
    COM(arg0).cell = c;
    cell = n;
    i = 0;
    for (; i < n; i++) {
        if (lbl_1_bss_3700.cube[idx[i]].type == 0) {
            dx = lbl_1_bss_3700.cube[idx[i]].x - PLY(arg0).pos.x;
            dy = lbl_1_bss_3700.cube[idx[i]].y - PLY(arg0).pos.y;
            miny = dy * dy + dx * dx;
            if (best == -1.0 || best > miny) {
                best = miny;
                cell = i;
            }
        }
    }
    if (cell < n) {
        return idx[cell];
    }
    return -1;
}

// Steers the CPU's stick towards its current goal (arg1: 0 piece, 1 board cell, 2 centre, 3 trash); returns 1 on arrival.
s32 fn_1_9EE8(s32 arg0, s32 arg1)
{
    f32 dx;
    f32 dy;
    s32 w;
    s32 h;
    s32 a;
    s32 b;

    switch (arg1) {
        case 0:
            w = lbl_1_data_410[PLY(arg0).type * 2];
            h = lbl_1_data_410[PLY(arg0).type * 2 + 1]; // dead in the original too
            if (arg0 != 0) {
                dx = lbl_1_bss_3700.cube[COM(arg0).target].x + (f32)(w * 0x32);
            } else {
                dx = lbl_1_bss_3700.cube[COM(arg0).target].x - (f32)(w * 0x32);
            }
            dx -= PLY(arg0).pos.x;
            dy = lbl_1_bss_3700.cube[COM(arg0).target].y;
            dy -= PLY(arg0).pos.y;
            if (PLY(arg0).pos.y < 50.0f + lbl_1_bss_3700.cube[COM(arg0).target].y
                && PLY(arg0).pos.y > lbl_1_bss_3700.cube[COM(arg0).target].y - 50.0f) {
                dy = 0.0f;
            }
            if (lbl_1_data_550[arg0][0] != 0) {
                dy = lbl_1_bss_4928[arg0];
                lbl_1_data_550[arg0][0]++;
                if (lbl_1_data_550[arg0][0] == 5) {
                    lbl_1_data_550[arg0][0] = 0;
                }
            } else {
                lbl_1_data_550[arg0][0]++;
                lbl_1_bss_4928[arg0] = dy;
            }
            break;
        case 1:
            if (fn_1_9460(arg0, COM(arg0).cell, PLY(arg0).type) == 1) {
                if (WK.flow[arg0 + 2] == 2 && PLY(arg0).ang == 0.0f) {
                    WK.rec[arg0].btnDown = 0x40;
                }
                a = lbl_1_data_410[PLY(arg0).type * 2 + 1] - 1;
                b = lbl_1_data_410[PLY(arg0).type * 2] - 1;
            } else {
                a = lbl_1_data_410[PLY(arg0).type * 2] - 1;
                b = lbl_1_data_410[PLY(arg0).type * 2 + 1] - 1;
            }
            dx = (50.0f * (f32)a + (-750.0f + 1100.0f * (f32)arg0 + 100.0f * (f32)(COM(arg0).cell % 5))) - PLY(arg0).pos.x;
            dy = ((250.0f - 100.0f * (f32)(COM(arg0).cell / 5)) - 50.0f * (f32)b) - PLY(arg0).pos.y;
            break;
        case 2:
            dx = (-250.0f + 500.0f * (f32)arg0) - PLY(arg0).pos.x;
            dy = 150.0f - PLY(arg0).pos.y;
            break;
        case 3:
            dx = (f32)(arg0 * 0x4B0 - 0x258) - PLY(arg0).pos.x;
            dy = -525.0f - PLY(arg0).pos.y;
            break;
    }
    if (dx > 10.0f) {
        WK.rec[arg0].stkX = 0xA;
    } else if (dx < -10.0f) {
        WK.rec[arg0].stkX = -0xA;
    }
    if (dy > 10.0f) {
        WK.rec[arg0].stkY = 0xA;
    } else if (dy < -10.0f) {
        WK.rec[arg0].stkY = -0xA;
    }
    if (dx > -12.0f && dx < 12.0f && dy > -11.5 && dy < 11.5) {
        if (arg1 != 2) {
            if (WK.cnt[arg0 + 2] == 0) {
                WK.rec[arg0].btnDown = 0x100;
                return 1;
            }
        } else {
            return 1;
        }
    }
    return 0;
}

void fn_1_A7AC(s32 arg0)
{
    COM(arg0).mode = 3;
    COM(arg0).timer = fn_1_92BC(arg0, 0);
    COM(arg0).next = 1;
}

void fn_1_A8F4(s32 arg0)
{
    switch (COM(arg0).st) {
        case 0:
            if (WK.flow[arg0 + 2] == 4 || WK.flow[arg0 + 2] == 5 || WK.flow[arg0 + 2] == 6) {
                COM(arg0).st = 3;
                COM(arg0).target = -1;
            } else if (WK.flow[arg0 + 2] == 0) {
                COM(arg0).target = fn_1_9718(arg0, 0);
            } else {
                if (WK.flow[arg0 + 2] != 3) {
                    COM(arg0).st = 5;
                }
                break;
            }
            lbl_1_data_560[arg0] = 0;
            if (COM(arg0).target < 0) {
                COM(arg0).st = 3;
                break;
            }
            COM(arg0).st++;
            COM(arg0).type = lbl_1_bss_3700.cube[COM(arg0).target].type;
            break;
        case 1:
            if (WK.flow[arg0 + 2] == 0
                && (lbl_1_bss_3700.cube[COM(arg0).target].on == 0 || lbl_1_bss_3700.cube[COM(arg0).target].y < -525.0f)) {
                COM(arg0).mode = 3;
                COM(arg0).next = 1;
                COM(arg0).timer = fn_1_92BC(arg0, 1);
                return;
            }
            if (fn_1_9EE8(arg0, 0) == 0) {
                if (WK.flow[arg0 + 2] == 4 || WK.flow[arg0 + 2] == 5 || WK.flow[arg0 + 2] == 6) {
                    COM(arg0).st = 3;
                    COM(arg0).target = -1;
                    return;
                }
            } else {
                COM(arg0).st++;
                return;
            }
            break;
        case 2:
            if (WK.flow[arg0 + 2] == 1 || WK.flow[arg0 + 2] == 2) {
                if (PLY(arg0).type != COM(arg0).type) {
                    COM(arg0).st = 5;
                    return;
                }
                if (fn_1_9EE8(arg0, 1) != 0) {
                    COM(arg0).mode = 3;
                    COM(arg0).next = 1;
                    COM(arg0).timer = fn_1_92BC(arg0, 2);
                    return;
                }
            } else {
                if (COM(arg0).timer++ > 0x14) {
                    COM(arg0).mode = 3;
                    COM(arg0).next = 1;
                    COM(arg0).timer = fn_1_92BC(arg0, 1);
                    return;
                }
            }
            break;
        case 3:
            if (fn_1_9EE8(arg0, 2) != 0) {
                COM(arg0).st++;
                COM(arg0).timer = fn_1_92BC(arg0, 2);
                return;
            }
            break;
        case 4:
            COM(arg0).timer--;
            if (COM(arg0).timer <= 0) {
                COM(arg0).st = 0;
                return;
            }
            break;
        case 5:
            if (fn_1_9EE8(arg0, 3) != 0) {
                COM(arg0).st = 0;
                COM(arg0).timer = fn_1_92BC(arg0, 1);
            }
            break;
    }
}

void fn_1_B2C0(s32 arg0)
{
    COM(arg0).timer--;
    if (COM(arg0).timer <= 0) {
        COM(arg0).mode = COM(arg0).next;
        COM(arg0).st = 0;
    }
}

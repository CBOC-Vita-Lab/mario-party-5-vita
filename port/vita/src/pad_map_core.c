/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad_map_core.h"
#include "ui/controls_layout.h"

/* What the game can get from a GameCube controller: it runs PADClampCircle (src/game/pad.c), which limits the main stick to a radius of 56 and
 * the C stick to 44 (the SDK's ClampRegion in the disc's main.dol: 30,180, 15,72,40, 15,59,31, 56,44), and the game divides by 56 (m513, sd00,
 * MgActor stick / 5.6).  The port's PADClampCircle is empty, so the limit is here: without it characters moved up to 29 % faster than on the
 * GameCube.  MAIN_RAMP / C_RAMP keep the old response below the limit (full speed at about 80 % of the stick's travel). */
#define MAIN_MAX 56
#define C_MAX 44
#define MAIN_RAMP 72
#define C_RAMP 59
#define DEAD 16                   /* of 127 */
#define TRIG_DEADZONE 16u
#define TRIG_DIGITAL  64u
#define TRIG_HARD    200u

/* Radial dead zone and scale: keeps the direction, so diagonals are not squashed.  A higher pct reaches full speed (maxv) earlier in the travel;
 * below 100 the ramp goes down to exactly maxv at the end of travel (pct 60), so every sensitivity can still run at full speed. */
static void stick2(int rx, int ry, int maxv, int ramp, int pct, int deadzone_pct, int8_t* ox, int8_t* oy)
{
    int x = rx - 128, y = 128 - ry;
    long m2;
    int m, r, dead = DEAD;
    int peak = pct >= 100 ? ramp * pct / 100 : maxv + (ramp - maxv) * (pct > 60 ? pct - 60 : 0) / 40;
    if (deadzone_pct > 0) {
        int p = deadzone_pct > 50 ? 50 : deadzone_pct;
        dead = (127 * p + 50) / 100;
        if (dead < 1) dead = 1;
    }
    if (x < -127) x = -127;
    if (y > 127) y = 127;
    m2 = (long) x * x + (long) y * y;
    if (m2 <= (long) dead * dead) { *ox = *oy = 0; return; }
    /* integer sqrt */
    m = 0; while ((long) (m + 1) * (m + 1) <= m2) m++;
    r = ((m > 127 ? 127 : m) - dead) * peak / (127 - dead);
    if (r > maxv) r = maxv;
    *ox = (int8_t) (x * r / m);
    *oy = (int8_t) (y * r / m);
}

static int trig_held(uint8_t raw, uint32_t buttons, uint32_t bit, int as_analog, unsigned* analog)
{
    if (raw >= TRIG_DEADZONE) {
        if (as_analog) {
            *analog = raw;
            return raw >= TRIG_HARD;
        }
        return raw >= TRIG_DIGITAL;
    }
    return (buttons & bit) != 0u;
}

static int src_held(int vs, const mp5_hw_sample* hw, int as_analog, unsigned* analog)
{
    uint32_t b = hw->buttons;
    int pstv = hw->pstv;
    switch (vs) {
        case VS_CROSS: return (b & MPB_CROSS) != 0;
        case VS_CIRCLE: return (b & MPB_CIRCLE) != 0;
        case VS_SQUARE: return (b & MPB_SQUARE) != 0;
        case VS_TRIANGLE: return (b & MPB_TRIANGLE) != 0;
        case VS_START: return (b & MPB_START) != 0;
        case VS_SELECT: return (b & MPB_SELECT) != 0 || (pstv && trig_held(hw->rt, b, MPB_R2, as_analog, analog));
        case VS_L:
            if (pstv || hw->lt > 0u) return (b & MPB_L1) != 0 || trig_held(hw->lt, b, MPB_L2, as_analog, analog);
            return (b & (MPB_L2 | MPB_L1)) != 0;      /* handheld: the L shoulder; L1 only ever comes from a paired pad that merges into port 0 (ds34vita) */
        case VS_R:
            if (pstv) return (b & MPB_R1) != 0;
            if (hw->rt > 0u) return (b & MPB_R1) != 0 || trig_held(hw->rt, b, MPB_R2, as_analog, analog);
            return (b & (MPB_R2 | MPB_R1)) != 0;
        case VS_REAR: return hw->rear != 0;
    }
    return 0;
}

uint32_t mp5_tap_latch(mp5_tap_state* s, const uint32_t* samples, int n)
{
    uint32_t down = 0, rising = 0, repress, out;
    int i;
    if (n <= 0) down = s->raw;
    for (i = 0; i < n; i++) {
        down |= samples[i];
        rising |= samples[i] & ~s->raw;
        s->raw = samples[i];
    }
    repress = rising & s->out;                     /* held for the game, but there was a new press: needs a released step first */
    out = (down | s->pending) & ~repress;
    s->pending = repress;
    s->out = out;
    return out;
}

uint8_t mp5_touch_zones(int x, int y, int w, int h)
{
    if (w <= 0 || h <= 0 || y * 100 >= h * 14) return 0;
    if (x * 100 < w * 16) return MP5_TOUCH_TL;
    if (x * 100 >= w * 84) return MP5_TOUCH_TR;
    return 0;
}

void mp5_pad_map(const mp5_hw_sample* hw, int layout, int rear, int stick_pct, mp5_gcpad* o)
{
    mp5_map_opts op;
    op.layout = layout; op.rear = rear; op.stick_pct = stick_pct; op.dpad_stick = 0;
    op.deadzone_pct = 0; op.custom_binds = 0;
    mp5_pad_map_ex(hw, &op, o);
}

void mp5_pad_map_ex(const mp5_hw_sample* hw, const mp5_map_opts* op, mp5_gcpad* o)
{
    int layout = op->layout, rear = op->rear, stick_pct = op->stick_pct;
    static const struct { int gcb; uint16_t bit; } kMap[] = {
        { GCB_A, MPG_A }, { GCB_B, MPG_B }, { GCB_X, MPG_X }, { GCB_Y, MPG_Y }, { GCB_Z, MPG_Z }, { GCB_L, MPG_L }, { GCB_R, MPG_R }, { GCB_START, MPG_START },
    };
    unsigned i, g = 0, analog;
    o->tl = o->tr = o->ax = o->ay = 0;
    for (i = 0; i < sizeof kMap / sizeof kMap[0]; i++) {
        int gcb = kMap[i].gcb;
        int vs = (layout == 2 && op->custom_binds && gcb >= 0 && gcb < 8)
                 ? op->custom_binds[gcb]
                 : mp5_layout_source(layout, rear, gcb);
        int as_analog = (kMap[i].bit == MPG_L || kMap[i].bit == MPG_R);
        analog = 0;
        if (src_held(vs, hw, as_analog, &analog)) {
            g |= kMap[i].bit;
            if (kMap[i].bit == MPG_A) o->ax = 255;
            if (kMap[i].bit == MPG_B) o->ay = 255;
        } else if (analog > TRIG_DEADZONE) {
            if (kMap[i].bit == MPG_L && analog > o->tl) o->tl = (uint8_t) analog;
            if (kMap[i].bit == MPG_R && analog > o->tr) o->tr = (uint8_t) analog;
        }
    }
    /* Z: the rear panel (Z mode) as well as the layout's own source; Select / PS TV R2 always count for Standard / Nintendo-style */
    if (rear == 1 && hw->rear) g |= MPG_Z;
    if (layout != 2 && ((hw->buttons & MPB_SELECT) || (hw->pstv && trig_held(hw->rt, hw->buttons, MPB_R2, 0, 0)))) g |= MPG_Z;
    /* L / R: rear halves (L and R mode) */
    if (rear == 2) { if (hw->rear & 1) g |= MPG_L; if (hw->rear & 2) g |= MPG_R; }
    if (g & MPG_L) o->tl = 255;
    if (g & MPG_R) o->tr = 255;
    if (hw->touch & MP5_TOUCH_TL) g |= MPG_START;
    if (hw->touch & MP5_TOUCH_TR) { g |= MPG_B; o->ay = 255; }
    if (hw->buttons & MPB_UP) g |= MPG_UP;
    if (hw->buttons & MPB_DOWN) g |= MPG_DOWN;
    if (hw->buttons & MPB_LEFT) g |= MPG_LEFT;
    if (hw->buttons & MPB_RIGHT) g |= MPG_RIGHT;
    o->buttons = (uint16_t) g;
    stick2(hw->lx, hw->ly, MAIN_MAX, MAIN_RAMP, stick_pct, op->deadzone_pct, &o->sx, &o->sy);
    stick2(hw->rx, hw->ry, C_MAX, C_RAMP, stick_pct, op->deadzone_pct, &o->cx, &o->cy);
    /* The GameCube game never reads the D-pad (HuPadBtn masks it, menus and minigames use the stick), so on the Vita the D-pad drives the main
     * stick whenever the analog stick rests: full deflection, diagonals on the circle.  Setting: D-pad Moves. */
    if (op->dpad_stick && o->sx == 0 && o->sy == 0) {
        int dx = ((hw->buttons & MPB_RIGHT) != 0) - ((hw->buttons & MPB_LEFT) != 0);
        int dy = ((hw->buttons & MPB_UP) != 0) - ((hw->buttons & MPB_DOWN) != 0);
        int v = (dx && dy) ? MAIN_MAX * 7071 / 10000 : MAIN_MAX;
        o->sx = (int8_t) (dx * v);
        o->sy = (int8_t) (dy * v);
    }
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Touch in the menus, see port/touch_ui.h.  Plain C without platform calls: the Vita feeds the front panel (pad_map.c), the PC a script ("tap X Y"). */
#include "port/touch_ui.h"
#include "port/widescreen.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define PRESS_TICKS 3        /* a press is held, and then released, this many retraces: a 30 fps menu sees both */
#define TAP_AGE 5            /* retraces a tap waits for a screen that offers something, before the fallback */
#define TAP_MAX_TICKS 45     /* longer: a finger that rests, not a tap */
#define TAP_MOVE 26.0f       /* screen pixels */
#define SWIPE_MIN 90.0f
#define STEP_WAIT 18         /* retraces until a step that changed nothing is tried again (a network session answers a few frames late) */
#define STEPS_MAX 40
#define TRIES_MAX 3
#define PRESS_QUEUE 4

#define DIRS (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_UP | PAD_BUTTON_DOWN)

static int s_on = 1;
static int s_trace;                                   /* PC tests: MP5_TOUCH_TRACE=1 */
static u32 s_tick;                                    /* retraces seen by PortTouchPad */
static struct { int down, bad; float x0, y0, x, y; u32 t0; } s_finger;
static struct { int have; float x, y; u32 t; } s_tap;      /* sprite space */
static struct { u16 q[PRESS_QUEUE]; int n, phase; u16 cur; } s_out;
static struct { int id, target, confirm, cur, steps, tries; u32 seen, t; } s_job;

int PortTouchScene(void)
{
    const char *o = PortWsOvlName(omcurovl);
    if (!o || PortWsIsMinigame()) return PORT_TOUCH_SC_NONE;
    if ((o[0] == 'w' || o[0] == 'W') && o[1] >= '0' && o[1] <= '9') return PORT_TOUCH_SC_BOARD;
    if (!strcasecmp(o, "carddll")) return PORT_TOUCH_SC_BOARD;
    if (!strncasecmp(o, "md", 2) || !strncasecmp(o, "mg", 2) || !strcasecmp(o, "fileseldll") || !strcasecmp(o, "instdll") || !strcasecmp(o, "partyresultdll") ||
        !strcasecmp(o, "resultdll") || !strcasecmp(o, "rescarddll") || !strcasecmp(o, "storymodedll") || !strcasecmp(o, "storyresultdll") ||
        !strcasecmp(o, "sdroomdll") || !strcasecmp(o, "decathlondll")) return PORT_TOUCH_SC_MENU;
    return PORT_TOUCH_SC_NONE;
}

void PortTouchReset(void)
{
    memset(&s_finger, 0, sizeof s_finger); memset(&s_tap, 0, sizeof s_tap); memset(&s_out, 0, sizeof s_out); memset(&s_job, 0, sizeof s_job);
}
void PortTouchEnable(int on)
{
    if (s_on && !on) PortTouchReset();
    s_on = on != 0;
}
int PortTouchGesture(void) { return s_on; }

/* the wide picture (576 + 2 pads wide) and the centred 4:3 one have the same scale and centre on a 960x544 screen */
static float sprite_x(float px) { return px * ((PORT_WS_LOGICAL_W + 2.0f * PORT_WS_PAD) / 960.0f) - PORT_WS_PAD; }
static float sprite_y(float py) { return py * (480.0f / 544.0f); }

void PortTouchPress(u16 btn)
{
    if (s_trace) fprintf(stderr, "[touch] press %04x\n", btn);
    if (s_out.n < PRESS_QUEUE) s_out.q[s_out.n++] = btn;
}

/* ---- arrows ---- */
#define ARROW_R 36.0f
static struct { s16 grp; OMOVL ovl; ANIMDATA *anim; } s_arrows;

void PortTouchArrows(s16 grpId)
{
    HUSPRGRP *g = &HuSprGrpData[grpId];
    s_arrows.grp = grpId; s_arrows.ovl = omcurovl; s_arrows.anim = NULL;
    if (g->sprNum > 0 && g->sprId[0] != HUSPR_NONE) s_arrows.anim = HuSprData[g->sprId[0]].data;
}

static u16 arrow_at(float x, float y)
{
    static const u16 dir[4] = { PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_RIGHT, PAD_BUTTON_LEFT };   /* the pictures of the arrow file */
    HUSPRGRP *g;
    float best = ARROW_R * ARROW_R;
    u16 b = 0;
    int i;
    if (!s_arrows.anim || s_arrows.ovl != omcurovl) return 0;
    g = &HuSprGrpData[s_arrows.grp];
    for (i = 0; i < g->sprNum; i++) {
        HUSPRITE *s;
        float dx, dy, d;
        if (g->sprId[i] == HUSPR_NONE) continue;
        s = &HuSprData[g->sprId[i]];
        if (s->data != s_arrows.anim || (s->attr & HUSPR_ATTR_DISPOFF) || s->bank < 0 || s->bank > 3) continue;
        dx = x - (g->pos.x + s->pos.x + PortWsGroupShift(s_arrows.grp)); dy = y - (g->pos.y + s->pos.y);
        d = dx * dx + dy * dy;
        if (d < best) { best = d; b = dir[s->bank]; }
    }
    return b;
}

void PortTouchFinger(int down, float px, float py)
{
    if (!s_on) return;
    if (down) {
        if (!s_finger.down) { s_finger.down = 1; s_finger.x0 = px; s_finger.y0 = py; s_finger.t0 = s_tick; }
        s_finger.x = px; s_finger.y = py;
        return;
    }
    if (!s_finger.down) return;
    s_finger.down = 0;
    {
        const float dx = s_finger.x - s_finger.x0, dy = s_finger.y - s_finger.y0, ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
        const u32 t = s_tick - s_finger.t0;
        s_job.id = 0;                                 /* a new gesture ends the walk of the last one */
        if (t <= TAP_MAX_TICKS && ax < TAP_MOVE && ay < TAP_MOVE) {
            s_tap.have = 1;
            s_tap.x = sprite_x(s_finger.x0); s_tap.y = sprite_y(s_finger.y0); s_tap.t = s_tick;
            if (s_trace) fprintf(stderr, "[touch] tap %.0f %.0f\n", s_tap.x, s_tap.y);
            {
                const u16 b = arrow_at(s_tap.x, s_tap.y);
                if (b) { s_tap.have = 0; PortTouchPress(b); }
            }
        } else if (t <= TAP_MAX_TICKS && PortTouchScene() != PORT_TOUCH_SC_NONE) {
            /* a swipe moves the picture with the finger: to the left shows what is on the right */
            if (ax >= SWIPE_MIN && ax > 1.5f * ay) PortTouchPress(dx < 0 ? PAD_BUTTON_RIGHT : PAD_BUTTON_LEFT);
            else if (ay >= SWIPE_MIN && ay > 1.5f * ax) PortTouchPress(dy < 0 ? PAD_BUTTON_DOWN : PAD_BUTTON_UP);
        }
    }
}

void PortTouchDrop(void) { s_finger.down = 0; }

int PortTouchPeek(float *x, float *y)
{
    if (!s_tap.have) return 0;
    *x = s_tap.x; *y = s_tap.y;
    return 1;
}
void PortTouchUse(void) { s_tap.have = 0; }

void PortTouchGoto(int id, int target, int confirm)
{
    memset(&s_job, 0, sizeof s_job);
    s_job.id = id; s_job.target = target; s_job.confirm = confirm; s_job.cur = -1; s_job.seen = s_tick; s_job.t = s_tick - STEP_WAIT;
}
int PortTouchGoal(int id) { return s_job.id == id ? s_job.target : -1; }

void PortTouchDrive(int id, int cur, u16 dir)
{
    if (s_job.id != id) return;
    s_job.seen = s_tick;
    if (s_out.n || s_out.cur || s_out.phase) return;          /* a press is on its way */
    if (!dir) {
        if (s_job.confirm) PortTouchPress(PAD_BUTTON_A);
        s_job.id = 0;
        return;
    }
    if (cur == s_job.cur) {
        if (s_tick - s_job.t < STEP_WAIT) return;
        if (++s_job.tries > TRIES_MAX) { s_job.id = 0; return; }
    } else s_job.tries = 0;
    if (++s_job.steps > STEPS_MAX) { s_job.id = 0; return; }
    s_job.cur = cur; s_job.t = s_tick;
    PortTouchPress(dir);
}

int PortTouchHit(const PORT_TOUCH_ITEM *it, int n, float x, float y)
{
    int i, best = -1;
    float bestD = 0.0f;
    for (i = 0; i < n; i++) {
        const float dx = x - it[i].x, dy = y - it[i].y;
        if (dx < -it[i].hw || dx > it[i].hw || dy < -it[i].hh || dy > it[i].hh) continue;
        if (best < 0 || dx * dx + dy * dy < bestD) { best = i; bestD = dx * dx + dy * dy; }
    }
    return best;
}

void PortTouchPick(int id, int cur, const PORT_TOUCH_ITEM *it, int n, int cols, int confirm)
{
    float x, y;
    int goal;
    if (PortTouchPeek(&x, &y)) {
        int k = PortTouchHit(it, n, x, y), i;
        for (i = 0; cols < 0 && i < n; i++)           /* a ring: the chosen one stands in front of the others */
            if (it[i].idx == cur && PortTouchHit(&it[i], 1, x, y) == 0) k = i;
        if (k >= 0) { PortTouchUse(); PortTouchGoto(id, it[k].idx, confirm); }
    }
    goal = PortTouchGoal(id);
    if (goal >= 0) {
        u16 dir = 0;
        if (goal != cur) {
            if (cols < 0) {
                const int right = (goal - cur - cols) % -cols;
                dir = right * 2 <= -cols ? PAD_BUTTON_RIGHT : PAD_BUTTON_LEFT;
            }
            else if (cols > 0 && goal / cols != cur / cols) dir = goal > cur ? PAD_BUTTON_DOWN : PAD_BUTTON_UP;
            else dir = goal > cur ? PAD_BUTTON_RIGHT : PAD_BUTTON_LEFT;
        }
        PortTouchDrive(id, cur, dir);
    }
}

/* the seat this console's own pad plays (pad_seats.c; the PC: the first) */
extern int mp5_seats_seat_of_dev(int dev) __attribute__((weak));
#define CHR_R 74.0f          /* a character's bubble with a little margin, world units */

void PortTouchPick3D(int id, int cur, HuVecF *const *pos, int n, int cols, float up, float w, float h, s16 cameraBit, int confirm)
{
    PORT_TOUCH_ITEM it[16];
    int i, num = 0;
    for (i = 0; i < n && i < 16; i++) {
        HuVecF p, a, b;
        if (!pos[i]) continue;
        p = *pos[i]; p.y += up;
        Hu3D3Dto2D(&p, cameraBit, &a);
        p.x += w; p.y += h;
        Hu3D3Dto2D(&p, cameraBit, &b);
        it[num].idx = i; it[num].x = a.x; it[num].y = a.y;
        it[num].hw = b.x > a.x ? b.x - a.x : a.x - b.x; it[num].hh = a.y > b.y ? a.y - b.y : b.y - a.y;
        if (s_trace && s_tap.have) fprintf(stderr, "[touch] id %d item %d at %.0f %.0f half %.0f %.0f, cursor %d\n", id, i, it[num].x, it[num].y, it[num].hw, it[num].hh, cur);
        num++;
    }
    PortTouchPick(id, cur, it, num, cols, confirm);
}

void PortTouchChars(int seat, int cur, HuVecF **posP, int n, int cols, u32 takenMask, s16 cameraBit)
{
    HuVecF *pos[12];
    int i;
    if (seat != (mp5_seats_seat_of_dev ? mp5_seats_seat_of_dev(0) : 0)) return;
    for (i = 0; i < n && i < 12; i++) pos[i] = (takenMask & (1u << i)) ? NULL : posP[i];
    PortTouchPick3D(PORT_TOUCH_ID_CHR, cur, pos, i, cols, 0.0f, CHR_R, CHR_R, cameraBit, PORT_TOUCH_CONFIRM);
    {   /* between two bubbles: nothing, rather than the marked one */
        float x, y;
        if (PortTouchPeek(&x, &y) && y < 330.0f) PortTouchUse();
    }
}

/* nobody offered anything where the finger was */
static void fallback(void)
{
    const int sc = PortTouchScene();
    s_tap.have = 0;
    if (sc == PORT_TOUCH_SC_BOARD) PortTouchPress(PAD_BUTTON_A);
    else if (sc == PORT_TOUCH_SC_MENU) {
        const char *o = PortWsOvlName(omcurovl);
        if (o && !strcasecmp(o, "instdll")) {
            /* the guide's two bubbles: PRACTICE, and START, which is also what a tap anywhere else does */
            const float left = PortWsGetMode() != 0 ? 0.0f : PORT_WS_PAD, px = s_tap.x - left - 10.0f, py = s_tap.y - 296.0f, qx = s_tap.x - left - 83.0f, qy = s_tap.y - 262.0f;
            const float dp = px * px + py * py, dq = qx * qx + qy * qy;
            PortTouchPress(dp < 58.0f * 58.0f && dp < dq ? PAD_TRIGGER_Z : PAD_BUTTON_START);
        }
        else if (s_tap.x < 100.0f) PortTouchPress(PAD_BUTTON_LEFT);
        else if (s_tap.x > 476.0f) PortTouchPress(PAD_BUTTON_RIGHT);
        else PortTouchPress(PAD_BUTTON_A);
    }
}

u16 PortTouchPad(s8 *sx, s8 *sy)
{
    static u32 last;
    const u32 now = VIGetRetraceCount();
    u16 b;
    if (!s_on) return 0;
#ifndef __vita__
    { static int once; if (!once) { const char *e = getenv("MP5_TOUCH_TRACE"); once = 1; s_trace = e && *e == '1'; } }
#endif
    if (now != last) {                                /* the pad is read two or three times in one retrace */
        last = now;
        s_tick++;
        if (s_out.phase > 0 && --s_out.phase == PRESS_TICKS) s_out.cur = 0;
        if (s_out.phase == 0 && s_out.n) {
            s_out.cur = s_out.q[0];
            memmove(&s_out.q[0], &s_out.q[1], sizeof s_out.q - sizeof s_out.q[0]);
            s_out.n--;
            s_out.phase = 2 * PRESS_TICKS;
        }
        if (s_tap.have && s_tick - s_tap.t > TAP_AGE) fallback();
        if (s_job.id && s_tick - s_job.seen > 40) s_job.id = 0;   /* the screen is gone */
    }
    b = s_out.cur;
    if (b & PAD_BUTTON_LEFT) *sx = -80;
    if (b & PAD_BUTTON_RIGHT) *sx = 80;
    if (b & PAD_BUTTON_UP) *sy = 80;
    if (b & PAD_BUTTON_DOWN) *sy = -80;
    return (u16) (b & ~DIRS);
}

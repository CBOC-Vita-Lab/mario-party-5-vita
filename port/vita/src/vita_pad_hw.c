/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita controls -> GameCube pad.  Plain psp2 + stdint (no Dolphin headers): vita_glue.c fills PADStatus from this.
 * Mapping (the order Melee HD uses for the face buttons):
 *   Cross A, Circle B, Square X, Triangle Y, L / R shoulders = L / R (digital bit + full analog trigger), Start = START,
 *   Select = Z (PS TV: R2 = Z, L2 = analog L as well), D-pad = D-pad, left stick = main stick, right stick = C stick.
 * The sticks are scaled to the GameCube's +-76 range with a dead zone; the game's own PADClamp-style handling does the rest. */
#include "vita_pad_hw.h"
#include <psp2/ctrl.h>
#include <stdlib.h>
#include <string.h>

#define GC_LEFT 0x0001
#define GC_RIGHT 0x0002
#define GC_DOWN 0x0004
#define GC_UP 0x0008
#define GC_Z 0x0010
#define GC_R 0x0020
#define GC_L 0x0040
#define GC_A 0x0100
#define GC_B 0x0200
#define GC_X 0x0400
#define GC_Y 0x0800
#define GC_START 0x1000

static int s_inited;

void mp5_vita_pad_init(void)
{
    if (s_inited) return;
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    s_inited = 1;
}

void mp5_vita_pad_power_suspend(void)
{
    SceCtrlActuator act;
    int port;
    memset(&act, 0, sizeof act);
    for (port = 1; port <= 4; ++port) sceCtrlSetActuator(port, &act);
}

static int stick(int v, int dead)
{
    int d = v - 128;
    if (d > -dead && d < dead) return 0;
    d += d > 0 ? -dead : dead;
    d = d * 76 / (127 - dead);
    return d > 76 ? 76 : d < -76 ? -76 : d;
}

/* Players 2-4: controllers on ports 1..3 (PS TV / paired DualShock 4); a port counts only while sceCtrlGetControllerPortInfo says one is connected. */
int mp5_vita_pad_read_port(int port, uint16_t* buttons, int8_t* sx, int8_t* sy, int8_t* cx, int8_t* cy, uint8_t* tl, uint8_t* tr);
int mp5_vita_pad_read(uint16_t* buttons, int8_t* sx, int8_t* sy, int8_t* cx, int8_t* cy, uint8_t* tl, uint8_t* tr)
{
    return mp5_vita_pad_read_port(0, buttons, sx, sy, cx, cy, tl, tr);
}
int mp5_vita_pad_read_port(int port, uint16_t* buttons, int8_t* sx, int8_t* sy, int8_t* cx, int8_t* cy, uint8_t* tl, uint8_t* tr)
{
    SceCtrlData pad;
    unsigned b, gc = 0;
    mp5_vita_pad_init();
    if (port > 0) {
        SceCtrlPortInfo pi;
        if (sceCtrlGetControllerPortInfo(&pi) < 0 || port > 4 || pi.port[port] == 0) return 0;   /* 0 = SCE_CTRL_TYPE_UNPAIRED */
    }
    if (sceCtrlPeekBufferPositive(port, &pad, 1) <= 0) return 0;
    b = pad.buttons;
    if (b & SCE_CTRL_CROSS) gc |= GC_A;
    if (b & SCE_CTRL_CIRCLE) gc |= GC_B;
    if (b & SCE_CTRL_SQUARE) gc |= GC_X;
    if (b & SCE_CTRL_TRIANGLE) gc |= GC_Y;
    if (b & SCE_CTRL_START) gc |= GC_START;
    if (b & (SCE_CTRL_SELECT | SCE_CTRL_R2)) gc |= GC_Z;
    if (b & SCE_CTRL_UP) gc |= GC_UP;
    if (b & SCE_CTRL_DOWN) gc |= GC_DOWN;
    if (b & SCE_CTRL_LEFT) gc |= GC_LEFT;
    if (b & SCE_CTRL_RIGHT) gc |= GC_RIGHT;
    *tl = *tr = 0;
    if (b & (SCE_CTRL_LTRIGGER | SCE_CTRL_L2)) { gc |= GC_L; *tl = 255; }
    if (b & SCE_CTRL_RTRIGGER) { gc |= GC_R; *tr = 255; }
    *buttons = (uint16_t) gc;
    *sx = (int8_t) stick(pad.lx, 16);
    *sy = (int8_t) -stick(pad.ly, 16);   /* Vita y grows downwards, the pad's grows upwards */
    *cx = (int8_t) stick(pad.rx, 16);
    *cy = (int8_t) -stick(pad.ry, 16);
    return 1;
}

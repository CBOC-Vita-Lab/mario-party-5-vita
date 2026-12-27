/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "controls_layout.h"

#ifndef MP5_SETTINGS_H
#ifdef __GNUC__
extern int mp5s_custom_bind_get(int gc_role) __attribute__((weak));   /* mp5_settings.c; absent in standalone unit tests */
#endif
#endif

/* Standard: the PlayStation way (Cross confirms = A, Circle cancels = B).  Nintendo-style: the physical positions of the GameCube pad
 * (the big A on the right = Circle, B below it = Cross, X above = Triangle, Y left = Square).  Custom: player-assigned bindings from
 * mp5s_custom_bind_get().  Z is Select (PS TV: R2), or the rear panel when Rear Touch is "Z".  Stick = left stick, C stick = right stick,
 * D-pad = D-pad, Start = Start. */
int mp5_layout_source(int layout, int rear, int gcb)
{
    int nin = layout == 1;
    if (layout == 2 && gcb >= GCB_A && gcb <= GCB_START) {
#ifdef MP5_SETTINGS_H
        int vs = mp5s_custom_bind_get(gcb);
        if (vs > VS_NONE && vs < VS_COUNT) return vs;
#elif defined(__GNUC__)
        if (mp5s_custom_bind_get) {
            int vs = mp5s_custom_bind_get(gcb);
            if (vs > VS_NONE && vs < VS_COUNT) return vs;
        }
#endif
    }
    switch (gcb) {
        case GCB_A: return nin ? VS_CIRCLE : VS_CROSS;
        case GCB_B: return nin ? VS_CROSS : VS_CIRCLE;
        case GCB_X: return nin ? VS_TRIANGLE : VS_SQUARE;
        case GCB_Y: return nin ? VS_SQUARE : VS_TRIANGLE;
        case GCB_Z: return rear == 1 ? VS_REAR : VS_SELECT;
        case GCB_L: return VS_L;
        case GCB_R: return VS_R;
        case GCB_START: return VS_START;
        case GCB_STICK: return VS_LSTICK;
        case GCB_CSTICK: return VS_RSTICK;
        case GCB_DPAD: return VS_DPAD;
    }
    return VS_NONE;
}

const char* mp5_vs_name(int vs)
{
    static const char* const n[VS_COUNT] = { "none", "Cross", "Circle", "Square", "Triangle", "L", "R", "Start", "Select", "Left Stick", "Right Stick", "D-pad", "Rear Touch" };
    return (vs >= 0 && vs < VS_COUNT) ? n[vs] : "none";
}

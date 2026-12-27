/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Control layouts (V2b): which Vita control plays each GameCube-pad role.  Hardware free: used by the pad mapper (pad_map_core.c) and,
 * through mp5_layout_source(), by the prompt glyphs so a message that says "press A" shows the Vita button the player must press now. */
#ifndef MP5_CONTROLS_LAYOUT_H
#define MP5_CONTROLS_LAYOUT_H
#ifdef __cplusplus
extern "C" {
#endif

/* roles of the GameCube pad the game reads */
enum { GCB_A, GCB_B, GCB_X, GCB_Y, GCB_Z, GCB_L, GCB_R, GCB_START, GCB_STICK, GCB_CSTICK, GCB_DPAD, GCB_COUNT };

/* Vita sources (also the glyph ids of the prompt sheet) */
typedef enum { VS_NONE = 0, VS_CROSS, VS_CIRCLE, VS_SQUARE, VS_TRIANGLE, VS_L, VS_R, VS_START, VS_SELECT, VS_LSTICK, VS_RSTICK, VS_DPAD, VS_REAR, VS_COUNT } mp5_vsrc;

/* layout: MP5_LAYOUT_*, rear: MP5_REAR_* (mp5_settings.h) */
int mp5_layout_source(int layout, int rear, int gcb);
const char* mp5_vs_name(int vs);

#ifdef __cplusplus
}
#endif
#endif

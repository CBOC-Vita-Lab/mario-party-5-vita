/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita controller sample -> GameCube pad status, hardware free (V2b).  pad_map.c feeds it from sceCtrl / sceTouch; the host test feeds it by hand. */
#ifndef MP5_PAD_MAP_CORE_H
#define MP5_PAD_MAP_CORE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* bit values of SceCtrlButtons (psp2common/ctrl.h) so pad_map.c copies the mask unchanged */
#define MPB_SELECT   0x00000001u
#define MPB_L3       0x00000002u
#define MPB_R3       0x00000004u
#define MPB_START    0x00000008u
#define MPB_UP       0x00000010u
#define MPB_RIGHT    0x00000020u
#define MPB_DOWN     0x00000040u
#define MPB_LEFT     0x00000080u
#define MPB_L2       0x00000100u   /* handheld: the L shoulder; PS TV: L2 trigger */
#define MPB_R2       0x00000200u   /* handheld: the R shoulder; PS TV: R2 trigger */
#define MPB_L1       0x00000400u
#define MPB_R1       0x00000800u
#define MPB_TRIANGLE 0x00001000u
#define MPB_CIRCLE   0x00002000u
#define MPB_CROSS    0x00004000u
#define MPB_SQUARE   0x00008000u

typedef struct {
    uint32_t buttons;
    uint8_t lx, ly, rx, ry;   /* 0..255, 128 centre, y grows downwards */
    uint8_t lt, rt;           /* analog L2 / R2 (PS TV), 0 when the pad has none */
    uint8_t rear;             /* bit 0 left half, bit 1 right half of the rear panel */
    uint8_t pstv;             /* 1: PS TV / Vita TV (L1/R1 are the shoulders, L2/R2 triggers) */
    uint8_t touch;            /* front-screen shortcut zones held (MP5_TOUCH_*), 0 when Touch Controls is off */
} mp5_hw_sample;

typedef struct {
    uint16_t buttons;         /* GameCube PADStatus.button bits */
    int8_t sx, sy, cx, cy;    /* main stick, C stick (y up) */
    uint8_t tl, tr;           /* analog triggers */
    uint8_t ax, ay;           /* analog A / B */
} mp5_gcpad;

/* GameCube button bits */
#define MPG_LEFT 0x0001
#define MPG_RIGHT 0x0002
#define MPG_DOWN 0x0004
#define MPG_UP 0x0008
#define MPG_Z 0x0010
#define MPG_R 0x0020
#define MPG_L 0x0040
#define MPG_A 0x0100
#define MPG_B 0x0200
#define MPG_X 0x0400
#define MPG_Y 0x0800
#define MPG_START 0x1000

/* Button latch for a game step that is longer than one controller sample (sceCtrl samples at 60 Hz; a step can take 70 ms and more).
 * samples: the button masks that arrived since the previous call, oldest first.  Result: what the game should see this step.
 *   - a press that came and went between two steps is still reported for one step;
 *   - a button the game already sees held, released and pressed again between two steps, is reported released for this step and pressed on
 *     the next, so a mashing press is not swallowed by a long step. */
typedef struct { uint32_t raw, out, pending; } mp5_tap_state;
uint32_t mp5_tap_latch(mp5_tap_state* s, const uint32_t* samples, int n);

/* front-screen shortcut zones for menus (a finger resting in the zone counts as the button): corners, 16 % x 14 % of the screen */
#define MP5_TOUCH_TL 1u           /* top left  = Start (pause / skip) */
#define MP5_TOUCH_TR 2u           /* top right = B (back / cancel) */
uint8_t mp5_touch_zones(int x, int y, int w, int h);   /* one finger at panel position x, y of a w x h panel: the zone bit or 0 */

typedef struct {
    int layout;              /* MP5_LAYOUT_* */
    int rear;                /* MP5_REAR_* */
    int stick_pct;           /* 60..150 */
    int dpad_stick;          /* 1: the D-pad drives the main stick while the analog stick rests (setting D-pad Moves) */
    int deadzone_pct;        /* 0: default (16/127), else stick deadzone percent (6..24) */
    const int* custom_binds; /* NULL or 8-element VS_* table for MP5_LAYOUT_CUSTOM */
} mp5_map_opts;
void mp5_pad_map_ex(const mp5_hw_sample* hw, const mp5_map_opts* opts, mp5_gcpad* out);

/* layout / rear: MP5_LAYOUT_* / MP5_REAR_*; stick_pct 60..150 (100 normal) */
void mp5_pad_map(const mp5_hw_sample* hw, int layout, int rear, int stick_pct, mp5_gcpad* out);

#ifdef __cplusplus
}
#endif
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Who plays on which GameCube channel (V2b "multipad planner"), hardware free so the host test drives it with scripted samples.
 *
 *   PS TV / Vita TV / MiniVitaTV : sceCtrl ports 1..4 are the four players (port 0 only mirrors port 1).
 *   Handheld Vita                : player 1 is the Vita itself (port 0).  Bluetooth pads that a community plugin (ds34vita, MiniVitaTV) adds appear as
 *                                  sceCtrl ports 1..4.  ds34vita also MERGES the first pad into port 0, so that pad "mirrors" player 1: counting it as player 2
 *                                  would make one person play two characters.  Extra Pads setting: Auto detects the mirror from the input (a press on the pad
 *                                  that port 0 does not show means it is its own player), Mirror Player 1 / Own Players force it.
 * Players 2..4 are the remaining pads in port order. */
#ifndef MP5_PAD_PLAN_CORE_H
#define MP5_PAD_PLAN_CORE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { MP5_PADS_AUTO = 0, MP5_PADS_MIRROR = 1, MP5_PADS_OWN = 2 };   /* Extra Pads setting values */

typedef struct {
    uint8_t pstv;
    uint8_t mode;             /* MP5_PADS_* */
    uint8_t paired[5];        /* [1..4]: a controller is paired to that sceCtrl port */
    uint32_t buttons[5];      /* raw SceCtrl buttons of ports 0..4 this frame (0 when unpaired) */
} mp5_plan_in;

typedef struct {
    int8_t src[4];            /* GameCube channel -> sceCtrl port to read (0 = port 0, the Vita itself); -1 = nobody */
    int8_t mirror;            /* handheld: pad port merged into player 1 (its analog triggers and rumble belong to player 1); -1 none */
    uint8_t separate_learned; /* Auto decided that the first pad is its own player */
} mp5_plan_out;

void mp5_plan_reset(void);
void mp5_plan_step(const mp5_plan_in* in, mp5_plan_out* out);   /* once per frame */

#ifdef __cplusplus
}
#endif
#endif

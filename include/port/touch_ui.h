/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Touch in the game's menus: a finger becomes presses of the player's own pad, so every screen, sound and network session sees ordinary input.
 *
 * The platform reports the finger (PortTouchFinger, screen pixels 960x544) and mixes PortTouchPad() into this console's first pad.  Screens that show things to
 * pick offer them while they read input (PortTouchPick); the core then walks the cursor there with the stick and confirms.  All text windows are covered by
 * window.c (choices, button hints, the port's own pages).  What nobody offers falls back to: left / right part of the screen = left / right, the middle = A. */
#ifndef PORT_TOUCH_UI_H
#define PORT_TOUCH_UI_H
#include <dolphin.h>
#include "humath.h"
#include "port/touch_pad.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct { int idx; float x, y, hw, hh; } PORT_TOUCH_ITEM;   /* centre and half size in the game's sprite space (576x480, wide picture -93..669) */
enum { PORT_TOUCH_SELECT = 0, PORT_TOUCH_CONFIRM = 1 };
enum { PORT_TOUCH_ID_FILE = 1, PORT_TOUCH_ID_CHR, PORT_TOUCH_ID_KEYS, PORT_TOUCH_ID_LIST, PORT_TOUCH_ID_WIN = 100 };

/* screens (game thread, once per frame while they read input) */
int  PortTouchPeek(float *x, float *y);               /* a fresh tap nobody used */
void PortTouchUse(void);
void PortTouchPress(u16 btn);                         /* one press: PAD_BUTTON_A ..., or a direction */
void PortTouchGoto(int id, int target, int confirm);
int  PortTouchGoal(int id);                           /* the target being walked to, or -1 */
void PortTouchDrive(int id, int cur, u16 dir);        /* cur: where the cursor is; dir: the press that brings it closer, 0 = there */
int  PortTouchHit(const PORT_TOUCH_ITEM *it, int n, float x, float y);   /* the item under the point (nearest centre), or -1 */
/* a whole screen in one call: offers the items, walks from cur (cols > 0: a grid of rows of cols, else a left / right row) */
/* cols = -count: a ring of count entries (left / right, the shorter way round) */
void PortTouchPick(int id, int cur, const PORT_TOUCH_ITEM *it, int n, int cols, int confirm);
/* the same for things that stand in the 3D scene: pos[i] is where item i stands (NULL: not there), up: from there to its middle, w / h: half its size (world units) */
void PortTouchPick3D(int id, int cur, HuVecF *const *pos, int n, int cols, float up, float w, float h, s16 cameraBit, int confirm);
/* the yellow arrows of the menus (one sprite group with the pictures up, down, left, right): a tap on one is that direction */
void PortTouchArrows(s16 grpId);
/* the character line-up of the menus: posP: where they stand, takenMask: not to be picked; seat: the player who chooses (only this console's own is offered) */
void PortTouchChars(int seat, int cur, HuVecF **posP, int n, int cols, u32 takenMask, s16 cameraBit);
int  PortTouchScene(void);                            /* PORT_TOUCH_SC_* of the running module */
enum { PORT_TOUCH_SC_NONE, PORT_TOUCH_SC_MENU, PORT_TOUCH_SC_BOARD };

#ifdef __cplusplus
}
#endif
#endif

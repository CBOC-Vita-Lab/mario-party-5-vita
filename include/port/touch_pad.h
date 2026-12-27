/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Touch in the menus: the platform's side of port/touch_ui.h (no game headers, so it goes with the console's own). */
#ifndef PORT_TOUCH_PAD_H
#define PORT_TOUCH_PAD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void PortTouchFinger(int down, float px, float py);   /* once per pad read; px, py: 960x544 */
void PortTouchDrop(void);                             /* the finger that is down is no gesture after all */
void PortTouchReset(void);
uint16_t PortTouchPad(int8_t *sx, int8_t *sy);                    /* once per pad read: buttons to add; the stick while a direction is due (else unchanged) */
int  PortTouchGesture(void);                          /* 1 while menus take taps (not in a minigame, not switched off) */
void PortTouchEnable(int on);

#ifdef __cplusplus
}
#endif
#endif

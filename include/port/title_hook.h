/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef PORT_TITLE_HOOK_H
#define PORT_TITLE_HOOK_H
#ifdef __cplusplus
extern "C" {
#endif
void PortTitleHookSet(void (*up)(int up), int (*wanted)(void));
void PortTitleUp(int up);              /* 1: the title logo stands still ("PRESS START" may not be there yet); 0: the title goes */
int PortTitlePictureWanted(void);      /* 1: a picture of the title without "PRESS START" is still wanted */
#ifdef __cplusplus
}
#endif
#endif

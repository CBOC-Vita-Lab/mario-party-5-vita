/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The title screen tells the port when its logo has settled (boot.c BootTitleExec), and waits a moment with "PRESS START" while a picture of it is wanted.
 * The Vita uses that for the LiveArea pictures (ui/boot_titleart.cpp).  Without hooks (the PC) the title is as it always was, but for MP5_TEST_TITLE_HOLD=1. */
#include "port/title_hook.h"
#include <stdlib.h>

static void (*s_up)(int up);
static int (*s_wanted)(void);

void PortTitleHookSet(void (*up)(int), int (*wanted)(void)) { s_up = up; s_wanted = wanted; }
void PortTitleUp(int up) { if (s_up) s_up(up); }
int PortTitlePictureWanted(void)
{
#ifndef __vita__
    static int hold = -1;
    if (hold < 0) { const char* e = getenv("MP5_TEST_TITLE_HOLD"); hold = e && *e == '1'; }
    if (hold) return 1;
#endif
    return s_wanted ? s_wanted() : 0;
}

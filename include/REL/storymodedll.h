#ifndef _STORYMODEDLL_H
#define _STORYMODEDLL_H

#include "game/object.h"
#include "game/hu3d.h"
#include "game/gamework.h"

// storymode.c (bss shared with opening.c)
extern s32 lbl_1_bss_C;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14[10];
extern s16 lbl_1_bss_3C;
extern s16 lbl_1_bss_40[2];
extern void fn_1_19C(s32 arg0);
// fn_1_1280(s16 sfx, s16 modelId, s16 cameraBit): called without a prototype in opening.c

// opening.c
extern void fn_1_13E8(void);
extern s32 fn_1_2448(void);

#endif

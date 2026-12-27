#ifndef _GAME_FRAND_H
#define _GAME_FRAND_H

#include "dolphin/types.h"

u32 frand(void);
int rand8(void);
f32 frandf(void);
#if defined(__MWERKS__) && defined(HU_ORIG_frandmod_noproto)
/* some modules were compiled with no prototype: implicit int return, no argument conversion */
int frandmod();
#else
u32 frandmod(u32 arg0);
#endif

#endif
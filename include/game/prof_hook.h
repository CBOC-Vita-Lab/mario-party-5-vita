/* MP5_PROF call-site macros for the decomp sources (see port/include/port/prof.h). On the GameCube (no TARGET_PC) they are empty and leave no tokens. */
#ifndef GAME_PROF_HOOK_H
#define GAME_PROF_HOOK_H
#ifdef TARGET_PC
#include "port/prof.h"
#else
#define PROF_BEGIN(id)
#define PROF_END(id)
#define PROF_LAYER_BEGIN(l)
#define PROF_LAYER_END(l)
#define PROF_MODEL_DRAWN()
#endif
#endif

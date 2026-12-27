#ifndef _SAFDLL_H
#define _SAFDLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/gamework.h"

// Shared declarations of the SAF test module (units saf / safanim / safmotion).

// saf.c
extern void SafObjectSetup(void);
extern void SafMain(void);
extern void SafCameraUpdate(OMOBJ *obj);

// safanim.c
extern void SafAnimMain(void);
extern void SafAnimExit(void);
extern void SafAnimCameraUpdate(void);

// safmotion.c
extern void SafMotionObjectSetup(void);
extern void SafMotionMain(void);
extern void SafMotionCameraUpdate(OMOBJ *obj);

#endif

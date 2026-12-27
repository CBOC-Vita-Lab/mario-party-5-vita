/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Extra passes of a picture (shadow maps, screen copies for water) made for every second picture only (port/runtime/skip_draw.c).
 * The picture in between uses the texture of the one before, with the projection it was made for, so nothing swims: only what moved is
 * one picture late.  Never on a step whose picture the game keeps (wipes, the first steps of a scene, the photo minigame).
 * Drawing only: no game state depends on it.
 * Switches: MP5_SHADOW_HALF=0 a shadow map for every picture; MP5_SHADOW_PX=n a caster faster than n 1/10 pixels (of 544 lines) a step
 * gets a new map every picture (default 50); MP5_SHADOW_TRIM bits: 1 state set once, 2 parts under a texel left out, 4 casters whose
 * shadow is outside the view left out; MP5_COPY_HALF=0 water copies for every picture; MP5_REUSE_LOG=1 counts on stderr. */
#ifndef PORT_PASS_REUSE_H
#define PORT_PASS_REUSE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortPassKeep {
    unsigned made;               /* step the texture was made on */
    int ok, reused;              /* it holds a picture; the last picture used it a second time */
} PortPassKeep;

enum { PORT_PASS_SHADOW, PORT_PASS_COPY, PORT_PASS_KINDS };

extern int gPortDrawForced;      /* the running step's picture is one the game asked for */
int PortShadowTrim(void);        /* MP5_SHADOW_TRIM */
float PortShadowPx(void);        /* MP5_SHADOW_PX in pixels */
/* steps since the texture was made when this picture may use it again, 0 = make it now */
int PortPassAge(int kind, const PortPassKeep* k);
void PortPassNote(int kind, PortPassKeep* k, int reused);   /* drawn steps: what was done */
/* for a screen copy seen through a water surface: 1 = use the last copy (then `mtx` becomes the model-view matrix it was made with) */
int PortCopyReuse(PortPassKeep* k, float mtx[3][4], float kept[3][4]);

#ifdef __cplusplus
}
#endif
#endif

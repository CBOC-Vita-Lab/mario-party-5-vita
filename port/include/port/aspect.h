/* E3: the present-side aspect interface between the game (widescreen.c) and whoever puts the picture on the screen
 * (P5-B: host picture output / --shots, V1: Vita present, vgx_host_vita_mp5.cpp).
 *
 * Every picture the game draws is the logical 640x480 EFB.  When the game drew it "wide" the 3D projections were widened (and the sprite
 * ortho padded) so that the 640x480 EFB holds a true 960:544 image: the present layer must then stretch the EFB over the WHOLE 960x544 screen.
 * When it drew it 4:3 (original aspect, scene not widescreen-capable, split screen, option off) the present layer shows the EFB at 4:3
 * (726x544, centred) with bars of port_present_pillar_style().
 *
 * Contract: the game calls port_present_set_wide() once per picture (start of Hu3DExec).  The present side reads port_present_is_wide()
 * when it handles that picture's display copy (GXCopyDisp, on the game thread: carry the answer with the picture if the present runs on
 * another thread).  Default (never set): 0 = 4:3 with bars. */
#ifndef PORT_ASPECT_H
#define PORT_ASPECT_H
#ifdef __cplusplus
extern "C" {
#endif

void port_present_set_wide(int wide);   /* game side */
int  port_present_is_wide(void);        /* present side: 1 = fill 960x544, 0 = 4:3 centred with bars */

/* what to put in the side bars of a 4:3 picture */
enum { PORT_PILLAR_BLACK = 0, PORT_PILLAR_EDGE_BLUR = 1 };   /* EDGE_BLUR: the picture's left/right edge columns stretched and blurred into the bars (themed by the scene) */
int  port_present_pillar_style(void);   /* default PORT_PILLAR_EDGE_BLUR; MP5_PILLAR=black overrides */

#ifdef __cplusplus
}
#endif
#endif

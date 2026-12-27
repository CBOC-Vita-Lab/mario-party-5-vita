/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita button prompts inside the game's own windows (V2b): the message codes {14:n} draw sprites of window icon bank n-1 (GameCube A, B, X, Y,
 * stick, L, R, Z, Start ...).  The port swaps those bitmaps for Vita glyphs made in the game's icon style, mapped through the current control layout. */
#ifndef MP5_PROMPTS_H
#define MP5_PROMPTS_H
#include "dolphin.h"
#include "game/animdata.h"
#include "game/hsfformat.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Patches the window icon ANIMDATA (HuSprAnimRead result).  w[i] / cx[i]: advance width and centre of special font entry i (0..19), updated for glyphs wider than 24 px. */
void mp5_prompts_patch_icons(ANIMDATA* anim, s16* w, s16* cx);
/* 3D minigame models with their own pad button pictures (m560 "button_A" ... "button_R", 64x64 RGB565): called for every HSF bitmap as it loads,
 * swaps the matching ones for the Vita glyph of the control that plays that GameCube role.  Other bitmaps are left alone. */
void mp5_prompts_patch_hsf_bitmap(HSFBITMAP* bmp);
/* The same for button letters painted into larger textures (m508 pipes / signs, m544 sign, m545 blocks, m561 pots): padworld.c.  mallocNo is
 * the model's, the new picture is freed with it. */
void mp5_prompts_patch_hsf_world(HSFBITMAP* bmp, u32 mallocNo);
/* m561's third pot: its button is the bean shape of the GameCube X button, narrow and tall, so the Vita symbol on it came out as a tall box.
 * Once per loaded HSF: the button's outline is made the circle of the other two pots' buttons.  MP5_PAD_WORLD=0: the original shape. */
void mp5_prompts_patch_hsf_shape(HSFDATA* hsf);
/* The sprites of the A and B discs on the floor of m514 and m580: Vita symbols for the active layout (MP5_PAD_WORLD=0: original). */
void mp5_prompts_patch_ab_discs(ANIMDATA* anim);
/* Minigame instruction screen (instDll): the speech bubble picture (INST_ANM_help / help_exit, 178x100) has the GameCube Z and Start buttons painted in.
 * Paints Vita pills (Select or Rear Touch for Z, Start) over them in the picture data. */
void mp5_prompts_patch_inst_help(ANIMDATA* anim);
/* The PRACTICE ... BACK banner of a practice game: the painted Z becomes the Vita button. */
void mp5_prompts_patch_practice(ANIMDATA* anim);
/* V2c (gcart.c): the GameCube console / controller / Memory Card 3D models.  _bitmap: per HSF bitmap as it loads (retexture, TARGET_PC);
 * _hsf: once per loaded HSF (hides model parts when MP5_ART_* = hide).  mp5_gcart_dolby_logo(): 1 = show the Dolby Pro Logic II boot logo. */
void mp5_gcart_patch_hsf_bitmap(HSFBITMAP* bmp);
void mp5_gcart_patch_hsf(HSFDATA* hsf);
int mp5_gcart_dolby_logo(void);
/* Options wheel: 1 around the creation of the Settings orb's model replaces its controller mesh by a generated gear (see gcart.c). */
void mp5_gcart_orb_gear(int on);
#ifdef __cplusplus
}
#endif
#endif

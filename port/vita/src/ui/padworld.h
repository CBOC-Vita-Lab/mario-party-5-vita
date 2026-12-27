/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GameCube button letters painted into minigame MODEL textures (m508 pipes and signs, m544 sign, m545 blocks, m561 pots).  The textures of the
 * player's own disc are decoded at load time, the letter is erased and the Vita symbol of the current control layout is drawn by code; no
 * picture data is stored here.  Pure C, no game headers, so it can be run on a host against the disc's textures. */
#ifndef MP5_PADWORLD_H
#define MP5_PADWORLD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float cx, cy, re; float sr; signed char role; } mp5_pw_spot;     /* letter centre, erase radius, symbol radius (texels), GCB_* */
typedef struct { const char* name; int w, h; int sign; int n; mp5_pw_spot s[6]; } mp5_pw_tex;   /* sign: coloured letter on a white card */

/* the table entry for a bitmap name and size, or NULL */
const mp5_pw_tex* mp5_padworld_find(const char* name, int w, int h);
/* bytes of the new picture: the whole mip chain, 16 bit, GameCube 4x4 tiles */
int mp5_padworld_size(int w, int h);
/* src: HSF bitmap data (hsf_fmt HSF_BMPFMT_*, big endian as in the file), pal: its big-endian palette or NULL.  vs[i]: the Vita source (VS_*)
 * to draw on spot i, 0 keeps the original letter.  out: mp5_padworld_size() bytes; work: w * h * 4 bytes.
 * Returns the new HSF format (4 = RGB565, 5 = RGB5A3), or -1 when the source format is not handled. */
int mp5_padworld_paint(const mp5_pw_tex* t, int hsf_fmt, int pix_size, const uint8_t* src, const uint8_t* pal, int pal_n, const int* vs,
                       uint8_t* out, uint8_t* work);


/* The A / B disc sprites of m514 / m580: a 64 x 384 RGB5A3 picture of six 64 x 64 cells (A, B, A, B, A, B; the discs sit 0, 2 and 4 texels
 * lower).  Repaints the letters in place with the symbols of vs_a / vs_b.  work: 64 * 384 * 4 bytes, out: 64 * 384 * 2 bytes.  0 = data changed. */
int mp5_padworld_discs(uint8_t* data, int vs_a, int vs_b, uint8_t* out, uint8_t* work);
#ifdef __cplusplus
}
#endif
#endif

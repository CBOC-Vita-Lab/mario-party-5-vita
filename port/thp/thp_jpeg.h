/* MP5 native port: GameCube THP video frame decoder (baseline JPEG, no byte stuffing).
 *
 * A THP video frame is a JFIF-like baseline Huffman JPEG (SOI, DQT, SOF0, DHT, SOS ... EOI) with two GameCube quirks:
 *  - the entropy-coded segment is NOT byte stuffed (a 0xFF byte is not followed by 0x00) and holds no markers
 *    (the frame ends with EOI then zero padding to a 32-byte multiple);
 *  - the decoder output is not RGB: it is three I8 GX textures (Y at full size, Cb and Cr at half size), laid out in the
 *    GX I8 tile order (8x4 texel tiles, 32 bytes each, tiles row-major), which the game's THPGXYuv2Rgb* code samples.
 * This file is the small software decoder; thp_port.c wraps it (and the Vita hardware path) as THPVideoDecode(). */
#ifndef PORT_THP_JPEG_H
#define PORT_THP_JPEG_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Parsed stream properties */
typedef struct thp_jpeg_info {
    int width, height;       /* luma size in pixels (multiples of 16 for 4:2:0) */
    int ncomp;               /* 1 or 3 */
    int hs, vs;              /* luma sampling factors (1 or 2) */
} thp_jpeg_info;

/* Software decode of one frame into GX I8 tiled planes. tileU/tileV may be NULL for grey (then 0x80 is not written).
 * Returns 0 on success, nonzero on a malformed/unsupported stream. Not re-entrant (one decoder state). */
int thp_jpeg_decode_i8(const uint8_t *data, size_t size, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *info);

/* 1 (default): the faster entropy decode and IDCT paths; 0 (MP5_THP_FASTDEC=0): the plain ones.  Same output bytes. */
extern int thp_jpeg_fast;

/* Parse headers only. */
int thp_jpeg_probe(const uint8_t *data, size_t size, thp_jpeg_info *info);

/* Copy a THP frame's JPEG into `out` as a standard JPEG (0xFF -> 0xFF 0x00 in the entropy data) so hardware decoders accept it.
 * `out` needs at least size + size/16 + 64 bytes margin in the worst case (size*2 is always enough). Returns the output size, 0 on error. */
size_t thp_jpeg_to_standard(const uint8_t *data, size_t size, uint8_t *out, size_t outcap);

/* Repack a linear w x h 8-bit plane (row stride `stride`) into GX I8 tiles (w multiple of 8, h multiple of 4). */
void thp_tile_i8(uint8_t *dst, const uint8_t *src, int stride, int w, int h);

#ifdef __cplusplus
}
#endif
#endif

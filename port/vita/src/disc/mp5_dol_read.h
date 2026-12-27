/* SPDX-License-Identifier: GPL-3.0-or-later */
/* sys/main.dol of a GameCube disc image: the DOL offset is the big-endian word at 0x420 of the disc header.  Shared by the console
 * (vita_disc_iso.c: iso_dol_read) and the host test (tests/nindata_img_test.c), so the test runs the arithmetic the console runs.
 * rd(out, n, disc_offset) reads the plain disc and returns < 0 on failure.  Returns 0 = ok, -1 = failed. */
#ifndef MP5_DOL_READ_H
#define MP5_DOL_READ_H
#include <stddef.h>
#include <stdint.h>
static inline int mp5_dol_read(int (*rd)(void*, size_t, uint64_t), unsigned off, void* dst, unsigned n)
{
    unsigned char h[4];
    uint32_t dol;
    if (rd(h, 4, 0x420) < 0) return -1;
    dol = (uint32_t) h[0] << 24 | (uint32_t) h[1] << 16 | (uint32_t) h[2] << 8 | h[3];
    return dol ? rd(dst, n, (uint64_t) dol + off) : -1;
}
#endif

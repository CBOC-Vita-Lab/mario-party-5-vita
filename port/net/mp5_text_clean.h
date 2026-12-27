/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Text that comes from another console or from the online service (player and room names, sentences, versions) ends in the game's own message window, where
 * bytes below 48 are control codes (31 inserts another message, 15 begins a choice, ...).  So every such text passes through here first: only printable
 * ASCII (0x20..0x7E) is kept, everything else is left out.  Used by the engine, the hub, the service client and the vendored signaling. */
#ifndef MP5_TEXT_CLEAN_H
#define MP5_TEXT_CLEAN_H

#include <stddef.h>

/* At most `len` bytes of src (it may lack an end mark) go into dst[cap]; the rest of dst is zero.  dst may be src.  Returns the length of the result. */
static inline size_t mp5_text_clean(char* dst, size_t cap, const void* src, size_t len)
{
    const unsigned char* s = (const unsigned char*) src;
    size_t i, n = 0;
    if (!dst || !cap) return 0;
    for (i = 0; s && i < len && s[i] && n + 1 < cap; i++)
        if (s[i] >= 0x20 && s[i] <= 0x7E) dst[n++] = (char) s[i];
    for (i = n; i < cap; i++) dst[i] = 0;
    return n;
}

/* the same for a string with an end mark */
static inline size_t mp5_text_clean_str(char* dst, size_t cap, const char* src) { return mp5_text_clean(dst, cap, src, src ? (size_t) -1 : 0); }

#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad_plan_core.h"
#include <string.h>

/* buttons that mean the same on port 0 and on a pad's own port: face, D-pad, Start, Select (shoulders differ between plugins) */
#define DETECT_MASK (0x00000001u | 0x00000008u | 0x000000F0u | 0x0000F000u)
#define PENDING_FRAMES 4          /* port 0 has this many frames to show the pad's press (the merge may lag a frame) */
#define SEPARATE_HITS 2           /* presses seen on the pad and never on port 0 before Auto calls it a separate player */

static struct {
    int pad;                      /* port being watched (the first paired one) */
    uint32_t prev;
    uint32_t pending;             /* bits pressed on the pad and not yet seen on port 0 */
    uint8_t age[32];
    int sep_hits;
    int latched;
} s;

void mp5_plan_reset(void) { memset(&s, 0, sizeof s); }

static void watch(const mp5_plan_in* in, int f)
{
    uint32_t pad = in->buttons[f] & DETECT_MASK, p0 = in->buttons[0] & DETECT_MASK;
    uint32_t edge = pad & ~s.prev, b;
    int i;
    if (s.pad != f) { memset(&s, 0, sizeof s); s.pad = f; }
    s.prev = pad;
    s.pending |= edge;
    for (i = 0; i < 32; i++) {
        b = 1u << i;
        if (!(s.pending & b)) continue;
        if (p0 & b) { s.pending &= ~b; s.age[i] = 0; }                       /* port 0 shows it: merged */
        else if (!(pad & b)) { s.pending &= ~b; s.age[i] = 0; }              /* released again before anything: no verdict */
        else if (++s.age[i] >= PENDING_FRAMES) { s.pending &= ~b; s.age[i] = 0; if (++s.sep_hits >= SEPARATE_HITS) s.latched = 1; }
    }
}

void mp5_plan_step(const mp5_plan_in* in, mp5_plan_out* out)
{
    int ch, port, first = -1, mirror = -1;
    for (ch = 0; ch < 4; ch++) out->src[ch] = -1;
    out->mirror = -1;
    out->separate_learned = 0;
    if (in->pstv) {
        for (ch = 0; ch < 4; ch++) out->src[ch] = in->paired[ch + 1] ? (int8_t) (ch + 1) : -1;
        mp5_plan_reset();
        return;
    }
    out->src[0] = 0;
    for (port = 1; port <= 4; port++) if (in->paired[port]) { first = port; break; }
    if (first < 0) { mp5_plan_reset(); return; }
    if (in->mode == MP5_PADS_MIRROR) mirror = first;
    else if (in->mode == MP5_PADS_AUTO) {
        watch(in, first);
        if (!s.latched) mirror = first;
        out->separate_learned = (uint8_t) s.latched;
    } else mp5_plan_reset();
    ch = 1;
    for (port = 1; port <= 4 && ch < 4; port++)
        if (in->paired[port] && port != mirror) out->src[ch++] = (int8_t) port;
    out->mirror = (int8_t) mirror;
}

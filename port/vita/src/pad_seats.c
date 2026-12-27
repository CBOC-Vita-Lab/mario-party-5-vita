/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pad_seats.h"

static int8_t s_dev[MP5_SEATS] = { 0, 1, 2, 3 };   /* seat -> device */
static unsigned s_owned = 0xFu;
static int s_session;
static uint32_t s_gen = 1;

void mp5_seats_reset(void)
{
    int i;
    for (i = 0; i < MP5_SEATS; i++) s_dev[i] = (int8_t) i;
    s_owned = 0xFu;
    s_session = 0;
    s_gen++;
}

int mp5_seats_begin_session(unsigned owned_seats, unsigned present_devs)
{
    int seat, dev = 0, bound = 0;
    if (owned_seats == 0u || (owned_seats & ~0xFu)) return -1;
    present_devs &= 0xFu;
    for (seat = 0; seat < MP5_SEATS; seat++) {
        s_dev[seat] = -1;
        if (!(owned_seats & (1u << seat))) continue;
        while (dev < MP5_DEVICES && !(present_devs & (1u << dev))) dev++;
        if (dev < MP5_DEVICES) { s_dev[seat] = (int8_t) dev++; bound++; }
    }
    s_owned = owned_seats;
    s_session = 1;
    s_gen++;
    return bound;
}

int mp5_seats_assign(int seat, int dev)
{
    int i;
    if (!s_session || seat < 0 || seat >= MP5_SEATS || !(s_owned & (1u << seat)) || dev < -1 || dev >= MP5_DEVICES) return 0;
    if (dev >= 0)
        for (i = 0; i < MP5_SEATS; i++)
            if (i != seat && s_dev[i] == dev) s_dev[i] = s_dev[seat];   /* swap (stays -1 when the seat had none) */
    s_dev[seat] = (int8_t) dev;
    s_gen++;
    return 1;
}

void mp5_seats_end_session(void) { mp5_seats_reset(); }
int mp5_seats_in_session(void) { return s_session; }
int mp5_seats_dev(int seat) { return (seat < 0 || seat >= MP5_SEATS || !(s_owned & (1u << seat))) ? -1 : s_dev[seat]; }

int mp5_seats_seat_of_dev(int dev)
{
    int i;
    if (dev < 0 || dev >= MP5_DEVICES) return -1;
    for (i = 0; i < MP5_SEATS; i++) if ((s_owned & (1u << i)) && s_dev[i] == dev) return i;
    return -1;
}

int mp5_seats_is_local(int seat) { return seat >= 0 && seat < MP5_SEATS && (s_owned & (1u << seat)) != 0u; }
unsigned mp5_seats_local_mask(void) { return s_owned; }
unsigned mp5_seats_count_local(void)
{
    unsigned n = 0, m = s_owned;
    while (m) { n += m & 1u; m >>= 1; }
    return n;
}
uint32_t mp5_seats_generation(void) { return s_gen; }

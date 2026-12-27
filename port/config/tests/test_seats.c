#include "pad_seats.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    int i;
    /* power-on / offline: identity, all four seats local, gaps stay gaps (device == seat) */
    for (i = 0; i < 4; i++) assert(mp5_seats_dev(i) == i && mp5_seats_seat_of_dev(i) == i && mp5_seats_is_local(i));
    assert(!mp5_seats_in_session() && mp5_seats_local_mask() == 0xF && mp5_seats_count_local() == 4);
    assert(mp5_seats_dev(-1) == -1 && mp5_seats_dev(4) == -1 && mp5_seats_seat_of_dev(4) == -1 && !mp5_seats_is_local(4));
    /* a console owning seats 1 and 3 with two pads (devices 0 and 1): pads fill the owned seats in order */
    { uint32_t g = mp5_seats_generation();
      assert(mp5_seats_begin_session(0xA, 0x3) == 2);
      assert(mp5_seats_generation() != g); }
    assert(mp5_seats_in_session() && mp5_seats_count_local() == 2 && mp5_seats_local_mask() == 0xA);
    assert(mp5_seats_dev(0) == -1 && mp5_seats_dev(1) == 0 && mp5_seats_dev(2) == -1 && mp5_seats_dev(3) == 1);
    assert(!mp5_seats_is_local(0) && mp5_seats_is_local(1) && !mp5_seats_is_local(2) && mp5_seats_is_local(3));
    assert(mp5_seats_seat_of_dev(0) == 1 && mp5_seats_seat_of_dev(1) == 3 && mp5_seats_seat_of_dev(2) == -1);
    /* rumble follows the seat: motor(seat 1) -> device 0, motor(seat 3) -> device 1, remote seats nowhere */
    /* lobby swap: seat 1 takes device 1, so seat 3 gets device 0 */
    assert(mp5_seats_assign(1, 1) && mp5_seats_dev(1) == 1 && mp5_seats_dev(3) == 0);
    assert(!mp5_seats_assign(0, 0));          /* remote seat */
    assert(!mp5_seats_assign(1, 4) && !mp5_seats_assign(1, -2));
    assert(mp5_seats_assign(3, -1) && mp5_seats_dev(3) == -1 && mp5_seats_is_local(3));   /* unbound but still owned */
    /* PS TV with pads on ports 1 and 3 only (devices 0 and 2), console owns seats 0 and 2: compacted, not positional */
    assert(mp5_seats_begin_session(0x5, 0x5) == 2 && mp5_seats_dev(0) == 0 && mp5_seats_dev(2) == 2);
    assert(mp5_seats_begin_session(0x6, 0x5) == 2 && mp5_seats_dev(1) == 0 && mp5_seats_dev(2) == 2);
    /* more seats than pads: the extras stay owned and unbound; more pads than seats: the extra pads are ignored */
    assert(mp5_seats_begin_session(0xF, 0x1) == 1 && mp5_seats_dev(0) == 0 && mp5_seats_dev(1) == -1 && mp5_seats_dev(3) == -1 && mp5_seats_count_local() == 4);
    assert(mp5_seats_begin_session(0x8, 0xF) == 1 && mp5_seats_dev(3) == 0 && mp5_seats_seat_of_dev(1) == -1);
    /* no pads at all: owned, unbound */
    assert(mp5_seats_begin_session(0x2, 0) == 0 && mp5_seats_is_local(1) && mp5_seats_dev(1) == -1);
    /* invalid masks leave the map alone */
    assert(mp5_seats_begin_session(0, 0xF) == -1 && mp5_seats_begin_session(0x10, 0xF) == -1 && mp5_seats_local_mask() == 0x2);
    /* assign refused offline */
    mp5_seats_end_session();
    assert(!mp5_seats_in_session() && !mp5_seats_assign(0, 1) && mp5_seats_local_mask() == 0xF);
    for (i = 0; i < 4; i++) assert(mp5_seats_dev(i) == i);
    mp5_seats_reset();
    puts("seats ok");
    return 0;
}

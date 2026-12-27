/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Seat map (M1-1, mp-design.md 5.3): which local device plays which game seat.  Hardware free: pad_map.c feeds it, the host test drives it.
 *
 * Words.  A DEVICE is a slot of the V2b pad planner (pad_plan_core.c): device 0 is the Vita itself (handheld) or the pad on sceCtrl port 1 (PS TV),
 * devices 1..3 are the next pads.  A SEAT is a GameCube channel 0..3 as the game sees it (player 1..4).
 *   Offline (default): identity.  Seat n = device n, exactly what pad_map.c did before the seat map existed (gaps stay gaps).
 *   In a network session: this console owns 1..4 seats (a bit mask from the lobby, e.g. seats 1 and 3).  The console's present devices fill its seats
 *     in order: the k-th owned seat gets the k-th present device.  The binding is fixed when the session begins, so a pad that drops out and comes
 *     back returns to the same seat, and the seats of the other consoles never move.  Seats the console does not own are REMOTE: nothing local
 *     reads them and their rumble is ignored (the net layer fills their pad data and a console never shakes for someone else's seat).
 * An owned seat without a device (pad unplugged, or more seats than pads) stays owned: pad_map reports "no pad" for it and the net layer sends a
 * neutral pad for that seat instead of treating it as a CPU. */
#ifndef MP5_PAD_SEATS_H
#define MP5_PAD_SEATS_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MP5_SEATS 4
#define MP5_DEVICES 4

void mp5_seats_reset(void);                                  /* offline identity (also the power-on state) */
/* Begin a session.  owned_seats: bit n = this console owns seat n (1..4 bits, bits above 3 are an error).  present_devs: bit d = device d has a pad now.
 * Returns the number of owned seats that got a device (0..4), or -1 for an invalid mask (map unchanged). */
int mp5_seats_begin_session(unsigned owned_seats, unsigned present_devs);
/* Lobby choice: seat plays device dev (dev -1 unbinds the seat).  Only an owned seat of a running session.  A device already bound to another owned seat
 * swaps places with it.  Returns 1 on success, 0 when refused (offline, remote seat, bad index). */
int mp5_seats_assign(int seat, int dev);
void mp5_seats_end_session(void);                            /* back to identity */

int mp5_seats_in_session(void);
int mp5_seats_dev(int seat);                                 /* device that plays the seat; -1 remote / unbound.  Offline: seat (identity) */
int mp5_seats_seat_of_dev(int dev);                          /* seat a device plays; -1 none.  Offline: dev */
int mp5_seats_is_local(int seat);                            /* 1: this console owns the seat (offline: all four) */
unsigned mp5_seats_local_mask(void);                         /* owned seats, bit n = seat n (offline 0xF) */
unsigned mp5_seats_count_local(void);
uint32_t mp5_seats_generation(void);                         /* changes whenever a binding changes: pad_map silences rumble that lost its seat */

#ifdef __cplusplus
}
#endif
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void mp5_vita_pad_init(void);
/* GameCube button bits + stick values of the Vita pad now; 0 when the controller could not be read */
int mp5_vita_pad_read_port(int port, uint16_t* buttons, int8_t* sx, int8_t* sy, int8_t* cx, int8_t* cy, uint8_t* tl, uint8_t* tr);
int mp5_vita_pad_read(uint16_t* buttons, int8_t* sx, int8_t* sy, int8_t* cx, int8_t* cy, uint8_t* tl, uint8_t* tr);
/* before sleep (power callback context: actuator calls only): every controller port's motors off.  The game itself never starts rumble on the Vita yet; this is
 * for the pads a later rumble feature drives (DS3 / DS4 on PS TV / paired) which would otherwise buzz through sleep. */
void mp5_vita_pad_power_suspend(void);
#ifdef __cplusplus
}
#endif

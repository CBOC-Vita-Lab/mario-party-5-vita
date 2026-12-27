/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Runtime rewrite of MP5's English message text for the Vita (V2b): no GameCube wording ("Memory Card", "Controller Socket", "Rumble Feature",
 * "Control Stick", "POWER Button").  Works on the game's own message bytes (letters and digits are ASCII, 16 = space, 10 = line break,
 * 130 = comma, 133 = full stop, 92 = apostrophe, 14/28/30/31 + one argument byte are codes).  Plain C. */
#ifndef MP5_MSGFIX_H
#define MP5_MSGFIX_H
#ifdef __cplusplus
extern "C" {
#endif

/* Returns a rewritten, zero-terminated copy (owned by the module, valid until mp5_msgfix_reset) or NULL when the message needs no change.
 * key identifies the message (its number) so a message is rewritten once. */
const unsigned char* mp5_msgfix(const unsigned char* msg, unsigned key);
void mp5_msgfix_reset(void);                       /* the message file was reloaded */
int mp5_msgfix_rule_count(void);
/* text -> game bytes (for the settings page): returns length, writes a terminating 0 */
int mp5_msg_encode(const char* ascii, unsigned char* out, int outmax);

#ifdef __cplusplus
}
#endif
#endif

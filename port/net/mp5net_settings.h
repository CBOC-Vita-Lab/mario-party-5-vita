/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Online Settings -> network layer (P12c / M1-4).  Reads the rows of port/config/mp5_settings.c (Connection, Input Delay, player name) and hands them to
 * the engine, the service client and the hub.  Plain C ABI; the call to mp5svc is compiled only with -DMP5_NETSET_SVC (the host test stubs it). */
#ifndef MP5NET_SETTINGS_H
#define MP5NET_SETTINGS_H
#ifdef __cplusplus
extern "C" {
#endif
/* Mp5netConfig.delay for a new session: 0 = Auto, else 2..6 frames. */
int mp5net_settings_delay(void);
/* 1 when Connection is Relay Only (the hub passes it as the relay-only flag of the service client and of the transport). */
int mp5net_settings_relay_only(void);
/* Name for this console in a lobby: the player name from Settings, else fallback (account name), else "Player".  Writes at most cap bytes. */
const char* mp5net_settings_name(char* buf, int cap, const char* fallback);
const char* mp5net_settings_shown_name(void);
/* Pushes Connection and Input Delay into the live engine / service client (call after Settings were saved, and when a session starts). */
void mp5net_settings_apply(void);
/* Online account (service): 1 when this console has one; delete starts the removal (0) or says there is none (-1);
 * account_busy: 1 while the last account operation runs, *err = the sentence when it failed ("" otherwise). */
int mp5net_settings_has_account(void);
int mp5net_settings_delete_account(void);
int mp5net_settings_account_busy(const char** err);
#ifdef __cplusplus
}
#endif
#endif

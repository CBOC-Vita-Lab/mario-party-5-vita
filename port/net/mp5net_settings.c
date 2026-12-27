/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mp5net_settings.h"
#include "mp5_settings.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#ifdef MP5_NETSET_SVC
void mp5svc_set_relay_only(int on);       /* mp5svc.h declares it with bool: same ABI */
void mp5svc_set_input_delay(int frames);
void mp5net_set_delay(int setting);
void mp5svc_rename(const char* name);
void mp5svc_delete_account(void);
bool mp5svc_busy(void);
void mp5svc_pump(void);
int mp5svc_op_failed(void);
const char* mp5svc_error(void);
const char* mp5svc_account_name(void);
#endif

int mp5net_settings_delay(void)
{
    return mp5s_input_delay_frames();
}

int mp5net_settings_relay_only(void)
{
    return mp5s_relay_only();
}

const char* mp5net_settings_name(char* buf, int cap, const char* fallback)
{
    const char* n = mp5s_player_name();
    if (cap <= 0) return "";
    if (!n || !*n) n = (fallback && *fallback) ? fallback : "Player";
    snprintf(buf, (size_t) cap, "%s", n);
    return buf;
}

/* What other players see: the name from Settings, else the account's own, else "Player". */
const char* mp5net_settings_shown_name(void)
{
    const char* n = mp5s_player_name();
#ifdef MP5_NETSET_SVC
    if (!n || !*n) n = mp5svc_account_name();
#endif
    return n && *n ? n : "Player";
}

/* Online account (the hub's Online Settings page): without the service client (host build, MP5_VITA_ONLINE off) there is never an account. */
int mp5net_settings_has_account(void)
{
#ifdef MP5_NETSET_SVC
    const char* n = mp5svc_account_name();
    return n && *n;
#else
    return 0;
#endif
}
int mp5net_settings_delete_account(void)
{
#ifdef MP5_NETSET_SVC
    if (!mp5net_settings_has_account()) return -1;
    mp5svc_delete_account();
    return 0;
#else
    return -1;
#endif
}
/* 0 = idle / done, 1 = still running; *err = sentence when the last operation failed ("" otherwise) */
int mp5net_settings_account_busy(const char** err)
{
#ifdef MP5_NETSET_SVC
    int busy;
    mp5svc_pump();                          /* Online Settings has no room and no Online page behind it: nobody else takes the service's answers in */
    busy = mp5svc_busy() ? 1 : 0;
    if (err) *err = !busy && mp5svc_op_failed() ? mp5svc_error() : "";
    return busy;
#else
    if (err) *err = "";
    return 0;
#endif
}

void mp5net_settings_apply(void)
{
#ifdef MP5_NETSET_SVC
    if (mp5net_settings_has_account() && mp5s_player_name()[0]) mp5svc_rename(mp5s_player_name());
    mp5svc_set_relay_only(mp5s_relay_only());
    mp5svc_set_input_delay(mp5s_input_delay_frames());
    mp5net_set_delay(mp5s_input_delay_frames());
#endif
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Settings > Game > Unlock Everything (include/game/gamework.h: GW_UNLOCKED, GW_SDPART_FLAG).
 * The game's reads of its unlock flags ask here first.  Nothing is ever written: GwCommon / GwSdCommon and the save file keep what the player really
 * earned.  Off in a network session: every console must see the same flags, and the session's own GwCommon already has everything unlocked
 * (port/net/mp5net_game.c, gw_apply_session). */
#include "port/test_env.h"
#include "../config/mp5_settings.h"

extern int host_card_session_active(void);   /* card_host.c: a network session is running */

int PortUnlockAll(void)
{
    return (mp5s_unlock_all() || MP5_TEST_ENV("MP5_TEST_UNLOCK_ALL") != 0)   /* test routes: as if the setting were On, without writing it */
        && !host_card_session_active();
}

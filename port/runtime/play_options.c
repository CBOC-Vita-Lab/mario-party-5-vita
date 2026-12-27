/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Settings > Game, as the game's code sees it: see port/include/port/play_options.h. */
#include "port/play_options.h"
#include "port/skip_draw.h"
#include "../config/mp5_settings.h"

#include <stdio.h>

extern int host_card_session_active(void);   /* card_host.c: a network session is running */

/* ---- Computer Turns ---- */
static int s_fast, s_extra;
static unsigned s_ticks, s_extras;   /* MP5_FAST_LOG=1 (tests) */

static int fast_wanted(void)
{
    static int force = -2;
    if (force == -2) force = PortCfgInt("MP5_FAST_TURNS", -1);
    return (force >= 0 ? force != 0 : mp5s_fast_turns()) && !host_card_session_active();
}

void PortFastTurnsStep(int computer_turn)
{
    s_fast = computer_turn && fast_wanted();
}

int PortFastTick(int late)
{
    static int log = -1;
    if (log < 0) log = PortCfgInt("MP5_FAST_LOG", 0) != 0;
    s_extra = s_fast && !s_extra && !late;
    if (s_fast) {
        ++s_ticks;
        s_extras += (unsigned) s_extra;
        if (log && s_ticks % 600u == 0u) fprintf(stderr, "[fast] computer turns: %u steps, %u of them without a wait\n", s_ticks, s_extras);
    }
    return s_extra;
}

int PortFastExtra(void) { return s_extra; }
int PortFastRunning(void) { return s_fast; }

/* ---- Screen Shake ---- */
float PortShake(void)
{
    return mp5s_screen_shake() || host_card_session_active() ? 1.0f : 0.0f;
}

/* ---- Party Setup ---- */
int PortPartyLast(PortPartySetup* out)
{
    int v[MP5S_PARTY_N], i;
    if (!mp5s_party_last_used() || host_card_session_active() || !mp5s_last_party(v)) return 0;
    out->type = v[0]; out->board = v[1]; out->turns = v[2]; out->pack = v[3]; out->bonus = v[4];
    for (i = 0; i < 4; i++) { out->chr[i] = v[5 + i]; out->dif[i] = v[9 + i]; out->handicap[i] = v[13 + i]; }
    return 1;
}

void PortPartyRemember(const PortPartySetup* in)
{
    int v[MP5S_PARTY_N], i;
    if (!mp5s_party_last_used() || host_card_session_active()) return;
    v[0] = in->type; v[1] = in->board; v[2] = in->turns; v[3] = in->pack; v[4] = in->bonus;
    for (i = 0; i < 4; i++) { v[5 + i] = in->chr[i]; v[9 + i] = in->dif[i]; v[13 + i] = in->handicap[i]; }
    if (mp5s_set_last_party(v)) (void) mp5s_save();
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Multiplayer lobby page (M2-2): the game-styled room screen for Same Wi-Fi, Nearby and (later) Online.  Built from the game's own window
 * system like port/vita/src/ui/settings_page.c and port/net/ui/hub_page.c.  Drives port/net/mp5net_hub.h.
 *
 * Shows the four seats (which console owns each, CPU fill), names, ping, Ready (guests), Start (host, when every guest is ready), Kick (host)
 * and Leave.  The room's link badge is in the title (Same Wi-Fi / Nearby / Online / Online - Relay).
 *
 * Ready, and the host's choice of mode, travel as application messages on the engine's reliable channel (mp5net_app_send, type MP5_LOBBY_MSG):
 * the engine has no Ready flag.  Every console repeats its own state about once a second, so a console that joins later learns it.
 *
 * Confirmation boxes (Kick, host Leave) take no input on the frame they open (Melee audit rule B1): they read the pad only from the next frame,
 * so the press that opened the box cannot also answer it.  There is no further delay. */
#ifndef MP5_LOBBY_PAGE_H
#define MP5_LOBBY_PAGE_H

#include <stdint.h>
#include "../mp5net_hub.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MP5_LOBBY_MODE_PARTY 0       /* Party Mode */
#define MP5_LOBBY_MODE_MINIGAME 1    /* Minigame Mode */
#define MP5_LOBBY_MSG 0x20           /* application message type: payload { version 1, console slot, ready, mode } */

typedef enum Mp5LobbyEnd {
    MP5_LOBBY_LEFT = 0,    /* this console left (Leave) or closed the room */
    MP5_LOBBY_START = 1,   /* the hub is READY: call mp5hub_begin() at the start of the target overlay (result->mode says which) */
    MP5_LOBBY_ENDED = 2    /* the room ended by itself (the host left, refused, link lost): result->why is the sentence, already shown */
} Mp5LobbyEnd;

typedef struct Mp5LobbyOpts {
    /* Host pressed Start: build the rule block (the host's party options + packed GwCommon) and call mp5hub_start().  0 = started.  NULL: the
     * page calls mp5hub_start(0, 0, NULL, NULL, 0) (random seed, host clock, default rules).  mode = MP5_LOBBY_MODE_*. */
    int (*start)(int mode, void* ud);
    void* ud;
    int mode_fixed;        /* 1: the player already chose Party Mode / Mini-Game Mode on the mode select: the lobby shows `mode` and the host cannot change it */
    int mode;              /* MP5_LOBBY_MODE_* (used when mode_fixed) */
    int online;            /* 1: the title says Online (and Relay when a console's path is a relay); 0: the title follows mp5hub_link() */
    const char* room_code; /* online: the code that lets others in, shown in the title (NULL or "": none) */
} Mp5LobbyOpts;

typedef struct Mp5LobbyResult {
    int mode;              /* MP5_LOBBY_MODE_*: the host's choice (valid for START) */
    char why[128];         /* plain sentence for ENDED / a failed start ("" otherwise) */
} Mp5LobbyResult;

/* Runs the lobby until the player leaves, the room ends or the hub is READY.  The hub must be in HOSTING or IN_ROOM (or JOINING: the page
 * waits for the welcome).  Calls mp5hub_poll() once per frame itself.  Call from a Hudson process (it sleeps with HuPrcVSleep). */
Mp5LobbyEnd mp5_lobby_run(const Mp5LobbyOpts* opts, Mp5LobbyResult* result);

/* ---- model (no game code; unit-tested on the host) --------------------------------------------------------------------------- */
typedef struct Mp5LobbyRow {
    int seat;              /* 0..3 (shown as 1..4) */
    int human;             /* 0 = computer player */
    int console;           /* index into the players array (human only) */
    int second;            /* 1 when this is the console's 2nd, 3rd... seat */
    int is_host, is_local, ready, connected, rtt_ms;
    char name[MP5NET_NAME_MAX];
} Mp5LobbyRow;

/* Seats are given out in console order (join order, console 0 = host), each console takes nseats in a row; the rest are computers.
 * ready[] is indexed by console slot (Mp5HubPlayer.slot).  Returns the number of human seats; always fills rows[0..3]. */
int mp5_lobby_rows(const Mp5HubPlayer* p, int np, const uint8_t ready[4], Mp5LobbyRow rows[4]);
/* Host: can Start be pressed?  0 = no, with *why (static text) = the plain reason; 1 = yes.  Needs 2+ consoles, every guest connected and ready. */
int mp5_lobby_can_start(const Mp5HubPlayer* p, int np, const uint8_t ready[4], const char** why);
/* message codec: 0 ok, <0 not a lobby message */
int mp5_lobby_msg_build(uint8_t out[4], int slot, int ready, int mode);
int mp5_lobby_msg_parse(const uint8_t* d, int len, int* slot, int* ready, int* mode);
/* shortens a name to what fits the name column: at most 10 characters, "..." appended when cut (out >= 16 bytes) */
void mp5_lobby_short_name(const char* name, char* out, int cap);

#ifdef __cplusplus
}
#endif
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Online pages (M3-4): everything behind the "Online" row of the Multiplayer hub, game-styled like hub_page.c / lobby_page.c (same window, font, colours,
 * Vita glyphs, sounds).  Pages: first-use privacy + account (name, proof of work), Quick Join (offers to create a room when none is open), the public rooms
 * list, create a room, join by code, friends (list, add by code, accept / decline, remove, join a friend's room), invites (a toast, accept / decline), a direct
 * call by connect code, problem reports, and the error screens (no network, service down, room full / closed ...: each has a way back, none shows developer
 * text).  Then it hands over to the lobby page (lobby_page.c, online title) and to the ticket -> VLink path of the hub (mp5net_hub.cpp, MP5HUB_LINK_ONLINE),
 * and launches the party like Same Wi-Fi does.  Service client: port/net/mp5svc.h.  Design: port/reports/mp-design.md section 5.2 / 6, report mp_online.md.
 *
 * Compiled with MP5HUB_ONLINE (the host build option MP5_HOST_ONLINE, the Vita build MP5_VITA_ONLINE) the pages are live; without it mp5_online_page_run()
 * shows one plain "not available in this build" screen with a way back.  The pure model (name / code checks, error classification) has no game code and is
 * unit-tested on the host (MP5_ONLINE_NO_UI, tests/online_unit.c). */
#ifndef MP5_ONLINE_PAGE_H
#define MP5_ONLINE_PAGE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Runs the Online pages inside the hub's window and returns when the player leaves them.  win = the hub's window (HUWIN_NONE: the page opens its own,
 * same place and size).  cfg_fn / cfg_ud = the engine identity provider of the hub (mp5_hub_set_config_provider's; may be NULL = dev identity).
 * Returns 1 when a party was launched (the hub page must close at once), else 0.  Call from a Hudson process (it sleeps with HuPrcVSleep). */
int mp5_online_page_run(int win, int (*cfg_fn)(void* cfg, void* ud), void* cfg_ud);

/* The mode the player chose on the mode select before choosing Online: 0 Party Mode, 1 Mini-Game Mode (-1 = not chosen: the host picks in the lobby).  Call before
 * mp5_online_page_run(); it sets the mode of Quick Join, of the public list and of new rooms, and fixes the lobby's mode row. */
void mp5_online_page_set_kind(int kind);

/* Test hook: the name of the screen that is showing (stable strings: "main", "rooms", "lobby" ...) and for how many frames it has been up. */
const char* mp5_online_page_screen(int* age_frames);

/* ---- model (no game code) ------------------------------------------------------------------------------------------------------ */
typedef enum Mp5OnlineErrKind {
    MP5_OERR_GENERIC = 0,
    MP5_OERR_NO_NETWORK,   /* the console cannot reach the service */
    MP5_OERR_SERVER,       /* the service answered with a fault, is busy or in maintenance */
    MP5_OERR_FULL,         /* the room is full */
    MP5_OERR_CLOSED,       /* no such room / closed / already started */
    MP5_OERR_VERSION,      /* a different version of the game, or the game must be updated */
    MP5_OERR_NAME          /* the name was refused or is taken */
} Mp5OnlineErrKind;

/* Sorts an error sentence of the service client (or the hub) into a kind. */
int mp5_online_err_kind(const char* sentence);
/* Screen title for a kind ("No Connection", "Service Unavailable", "Room Full", "Room Closed", ...). */
const char* mp5_online_err_title(int kind);
/* The sentence to show: the client's sentence when it is plain, else a generic one (no codes, no numbers in brackets).  Writes at most cap bytes. */
void mp5_online_err_text(int kind, const char* sentence, char* out, int cap);
/* One more plain line that says what the player can do ("Check that your Vita is connected to Wi-Fi ..."); "" for none. */
const char* mp5_online_err_help(int kind);
/* A room code typed by the player: upper-cases, drops spaces and dashes, checks length 6 and the server's alphabet.  1 = valid (out = code), 0 = not a room code. */
int mp5_online_norm_room_code(const char* in, char out[8]);
/* A connect code "NAME#123" typed by the player: trims, upper-cases the name part, needs '#' and digits.  1 = plausible (out = code), 0 = not. */
int mp5_online_norm_connect_code(const char* in, char* out, int cap);
/* A player name: 2..10 characters, printable ASCII letters, digits, space and - _ .  1 = fine. (The service's name filter is applied by mp5svc.) */
int mp5_online_name_ok(const char* name);
/* Presence text of a friend: 0 offline, 1 online, 2 in a room, 3 in a party. */
const char* mp5_online_presence_text(int presence);

#ifdef __cplusplus
}
#endif
#endif

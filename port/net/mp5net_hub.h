/* mp5net hub: brings a LAN link up (plain UDP, Same Wi-Fi over VLink, Nearby ad hoc over VLink) and runs the lobby on it: beacon browse, host,
 * join (by list entry or by IP), sealed rooms (passcode), the join check, the host's rule block, and the hand-over of a formed room to
 * mp5net_core's START. Forked from Melee HD's hdnet_hub.cpp (LAN part only; the online/service part is task M3-x).
 *
 * Everything is polled from the game thread (mp5hub_poll, once per frame); nothing here blocks except mp5hub_begin (the engine's bounded
 * begin barrier). The pages (lobby_page.c, hub page) read the state through the queries below and call the actions.
 *
 * ONLINE (task M3-5, design 5.1 / 5.2; compiled with -DMP5HUB_ONLINE, which needs MP5HUB_VLINK and mp5svc): the "ticket" is the service room the
 * mp5svc account is in (mp5svc_room_create / _join / _quick / _call). mp5hub_open(link ONLINE) attaches the vendored online transport to THAT
 * room (STUN, hole punching, TURN relay when a pair needs it, relay-only when the account says so), then runs the same lobby on top:
 *   Flow (host):  room created -> open(ONLINE) -> LINKING -> HOSTING (members arrive over their paths) -> start(rules) -> READY -> begin -> RUNNING
 *   Flow (guest): room joined  -> open(ONLINE) -> LINKING (waiting for the path to the host) -> JOINING -> IN_ROOM -> READY -> begin -> RUNNING
 * The room's host (service) is the engine's host. From open() on the TRANSPORT polls the room (mp5svc stops its own lobby polls: the lobby page reads
 * mp5hub_players() / mp5hub_online_info(), not mp5svc_room()). At begin every console tells the service `started`, the host calls `playing`; when the
 * engine agrees a drop the acting host tells the service (`lost`, the next player becomes the room's host); the acting host calls
 * mp5hub_online_end() when the party is over; mp5hub_close() leaves the service room. Call mp5hub_poll() every frame, also while RUNNING (it pumps
 * mp5svc and the transport's room polls).
 *
 * Flow (host):  open -> BROWSE -> host(passcode?) -> HOSTING (beacons, players join) -> start(rules) -> READY -> begin -> RUNNING
 * Flow (guest): open -> BROWSE -> join_entry(i, passcode?) / join_ip -> JOINING -> IN_ROOM (lobby) -> host starts -> READY -> begin -> RUNNING
 * A refused join (version / build / disc / full / wrong passcode) goes back to BROWSE with mp5hub_why() = one plain sentence.
 * After a finished party mp5hub_return_to_lobby() re-forms the same room (same slots) for another round. */
#ifndef MP5NET_HUB_H
#define MP5NET_HUB_H

#include "mp5net.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum Mp5HubLink {
    MP5HUB_LINK_UDP = 0,   /* plain UDP: host builds, tests, a Vita on a router by IP (no VLink radio) */
    MP5HUB_LINK_WIFI = 1,  /* Same Wi-Fi: VLink over the Wi-Fi UDP backend (numbers equal HdnetLinkMode) */
    MP5HUB_LINK_ADHOC = 2, /* Nearby: VLink over the Vita's ad hoc radio (not on a PS TV) */
    MP5HUB_LINK_ONLINE = 3 /* Online: the service room of the mp5svc account, over the internet (needs a build with MP5HUB_ONLINE: else open() returns -3) */
} Mp5HubLink;

typedef enum Mp5HubPhase {
    MP5HUB_IDLE = 0,
    MP5HUB_LINKING = 1,   /* the radio / Wi-Fi link is coming up; ONLINE: attaching to the room, waiting for the path to the host (mp5hub_online_info() has the detail) */
    MP5HUB_BROWSE = 2,    /* link up, listening for beacons; host() / join_*() allowed */
    MP5HUB_HOSTING = 3,   /* this console's lobby is open */
    MP5HUB_JOINING = 4,   /* join sent, waiting for the host's welcome */
    MP5HUB_IN_ROOM = 5,   /* joined a lobby, waiting for the host to start */
    MP5HUB_READY = 6,     /* START (and the verified rule block) is here: call mp5hub_begin() at the agreed logical point */
    MP5HUB_RUNNING = 7,   /* lockstep running */
    MP5HUB_FAILED = 8,    /* mp5hub_why() says why; mp5hub_close() (or open again) to leave */
    MP5HUB_CLOSING = 9,   /* ad hoc radio teardown still running: keep calling mp5hub_poll() */
    MP5HUB_ENDED = 10     /* the session is over (finished, left, dropped, desync): mp5hub_why() has the sentence ("" after a clean finish); return_to_lobby() or close() */
} Mp5HubPhase;

typedef struct Mp5HubConfig {
    Mp5netConfig net;    /* fingerprint, version, disc_id, port (0 = MP5NET_PORT), name, local_seats, delay, drop_ms, no_auth. transport and max_consoles are set by the hub (always 4) */
    int link;            /* Mp5HubLink */
} Mp5HubConfig;

/* The host's rule block (everything is unlocked online, so the block carries the host's PARTY OPTIONS only).
 * Wire form (little endian, 16 bytes + the optional packed GwCommon):
 *   "M5RB" | version 1 | flags (bit0 unlock_all, always 1 online) | mg_inst | mg_com | mg_pack | mess_speed | save_mode | reserved[3] | gw_len u16 | gw[gw_len]
 * mp5hub_start() builds it; every console's hub verifies it before READY (a block that does not parse, or that does not carry unlock_all, ends
 * the session with MP5NET_END_BLOCK and a plain sentence). */
#define MP5HUB_GW_MAX (MP5NET_BLOCK_MAX - 16)
typedef struct Mp5HubRules {
    uint8_t unlock_all;   /* forced to 1 by the hub online / LAN (every board, minigame and character is available) */
    uint8_t mg_inst;      /* GwCommon.partyMgInstF  */
    uint8_t mg_com;       /* GwCommon.partyMgComF   */
    uint8_t mg_pack;      /* GwCommon.partyMgPack   */
    uint8_t mess_speed;   /* GwCommon.partyMessSpeed */
    uint8_t save_mode;    /* GwCommon.partySaveMode  */
} Mp5HubRules;

/* ---- lifecycle ---------------------------------------------------------------------------------------------------------- */
/* Starts the link (UDP: immediately BROWSE; VLink: LINKING first). 0 ok, <0 error (-3 = link mode not supported in this build; the reason is in mp5hub_why()). */
int mp5hub_open(const Mp5HubConfig* cfg, const Mp5netCallbacks* cb);
void mp5hub_poll(void);                /* once per frame; also pumps the radio while CLOSING */
void mp5hub_close(void);               /* leaves any room and closes the link (the ad hoc radio teardown may continue: see CLOSING) */
Mp5HubPhase mp5hub_phase(void);
const char* mp5hub_why(void);          /* one plain sentence when FAILED, or why the last join / room ended ("" otherwise) */
int mp5hub_link(void);
bool mp5hub_closing(void);             /* true while the ad hoc teardown runs */
int mp5hub_keep_awake(void);           /* 1 while a room or session should inhibit Vita auto-suspend */

/* ---- Nearby (ad hoc) extras (Melee audit B13) --------------------------------------------------------------------------------- */
/* Label for the link badge / menu row, a one-sentence beta note for the Nearby page ("not tested between two consoles"), and the hint: "" normally;
 * on a Nearby link, after 30 s with no room in the list (BROWSE) or nobody joined (HOSTING), and in FAILED (radio cancelled / refused / timed out),
 * one plain sentence that says what to check. The way out is always the Back button = mp5hub_close() (or mp5hub_leave_room() inside a room): it works in
 * every phase including LINKING (the NetCheck dialog) and the radio's teardown (CLOSING keeps being polled). Test hooks: env MP5HUB_HINT_MS,
 * MP5HUB_LINK_TIMEOUT_MS (default 30000 / 75000). */
const char* mp5hub_nearby_label(void);   /* "Nearby (beta)" */
const char* mp5hub_nearby_note(void);
const char* mp5hub_nearby_hint(void);

/* ---- browse / host / join ------------------------------------------------------------------------------------------------- */
typedef struct Mp5HubEntry {
    char name[MP5NET_NAME_MAX];
    char ip[24];                       /* dotted address of the host */
    int consoles, max_consoles, seats_used, in_session;
} Mp5HubEntry;
int mp5hub_list(Mp5HubEntry* out, int max);                         /* hosts heard in the last 4 s (BROWSE only), newest first */
/* six random characters for a new room's passcode, "" when the console has no randomness.  Somebody who sits between two consoles on the same network can try codes
 * at home against what he recorded (hdnet_auth.cpp): a code people think up falls in seconds, this one takes months. */
void mp5hub_suggest_passcode(char out[8]);
int mp5hub_host(const char* passcode);                              /* open this console's lobby; passcode NULL/"" = open room, else sealed (<= 15 chars). 0 ok */
int mp5hub_join_entry(int index, const char* passcode);             /* index of mp5hub_list(); passcode of a sealed room (else NULL) */
int mp5hub_join_ip(const char* text, const char* passcode);         /* "192.168.1.42" or "192.168.1.42:24505" */
int mp5hub_kick(int slot);                                          /* host, lobby: removes a console; it cannot come back until the room closes (online the service is told too) */
int mp5hub_leave_room(void);                                        /* Leave in the lobby: back to BROWSE (host: the room closes, guests are told) */
bool mp5hub_sealed(void);                                           /* this room has a passcode */
const char* mp5hub_passcode(void);                                  /* the passcode of the room this console hosts ("" = open) */
bool mp5hub_join_may_need_passcode(void);                           /* the last join got no answer: the room may be sealed (ask for the code and try again) */
const char* mp5hub_local_ip(void);                                  /* dotted address while the Same Wi-Fi / UDP link is up, else "" */

/* Lobby players (HOSTING / IN_ROOM / READY / RUNNING): console order = join order, index 0 is the host */
typedef struct Mp5HubPlayer {
    char name[MP5NET_NAME_MAX];
    int slot, nseats, is_host, is_local, rtt_ms, connected;
} Mp5HubPlayer;
int mp5hub_players(Mp5HubPlayer* out, int max);

/* ---- start / begin / end ---------------------------------------------------------------------------------------------------- */
/* host only, >= 2 consoles. seed 0 = random; epoch 0 = the host's wall clock (unix seconds). rules NULL = defaults. gw/gw_len = the packed GwCommon
 * (<= MP5HUB_GW_MAX bytes) or NULL. The hub forces rules->unlock_all = 1. 0 ok, <0 error (-2: fewer than 2 consoles; online: -6 while a member of
 * the room has no working path yet or has not joined the lobby: try again, mp5hub_why() says "Still connecting to the other players."). */
int mp5hub_start(uint32_t seed, uint64_t epoch, const Mp5HubRules* rules, const void* gw, int gw_len);
const Mp5HubRules* mp5hub_rules(void);                              /* the verified rule block (valid from READY) or NULL */
const uint8_t* mp5hub_gw(int* len);                                 /* the packed GwCommon inside it, NULL when none */
int mp5hub_begin(void);                                             /* READY -> RUNNING at the agreed logical point (mp5net_begin). 0 ok, <0 FAILED */
/* After the party is over (mp5net_finish() done, or the session ended): re-forms the same lobby, same slots, for another round (design 3.1 last
 * step). Host: opens a new lobby; guests: re-join the host with their old slot. Non-blocking: phase goes HOSTING / JOINING / IN_ROOM again. */
int mp5hub_return_to_lobby(void);

/* ---- online (MP5HUB_LINK_ONLINE) ------------------------------------------------------------------------------------------------ */
/* What the lobby page shows while the paths form (all from the transport, nothing blocks). stage: 0 not online, 1 asking the service, 2 finding paths
 * (STUN / punching), 3 setting up the relay, 4 every member of the room is linked, 5 failed (text has the sentence). path_kind: 0 unknown / not yet,
 * 1 same network, 2 internet direct, 3 relay. */
typedef struct Mp5HubOnlineMember {
    int present, connected, path_kind, in_lobby, is_host, is_you, rtt_ms;
    char name[MP5NET_NAME_MAX];
} Mp5HubOnlineMember;
typedef struct Mp5HubOnlineInfo {
    int stage, nmembers, nconnected, relay_state /* 0 unused 1 setting up 2 allocated 3 failed */, using_relay, worst_path, my_slot, host_slot;
    char room[8];
    char text[200];
    Mp5HubOnlineMember m[4];   /* indexed by the service's slot */
} Mp5HubOnlineInfo;
int mp5hub_online_info(Mp5HubOnlineInfo* out);   /* 0 ok, <0 not an online session */
bool mp5hub_online_all_linked(void);             /* every member of the room has a working path (mp5hub_start refuses before: -6, "Still connecting to the other players.") */
/* The acting host reports the end of the party to the service (statistics only; the room closes). result "ok" | "desync" | "lost"; mode MP5SVC_MODE_*;
 * digest_hex 8..64 hex. Call it BEFORE mp5hub_close() and let mp5svc_end_state() reach 2 (or -1). 0 started, <0 not possible (not online / not acting host). */
int mp5hub_online_end(int turns, int board, int mode, int frames, const char* digest_hex, const char* result);
/* Worst path to the other consoles (0 unknown, 1 LAN, 2 internet direct, 3 relay) for the problem report; 0 when not online. */
int mp5hub_path_kind(void);

/* ---- pure helpers (used by the tests too) ---------------------------------------------------------------------------------------- */
int mp5hub_rules_build(const Mp5HubRules* r, const void* gw, int gw_len, uint8_t* out, int cap); /* bytes written, <0 error */
int mp5hub_rules_parse(const uint8_t* blk, int len, Mp5HubRules* r, const uint8_t** gw, int* gw_len);  /* 0 ok, <0 bad block */
bool mp5hub_parse_ipv4(const char* text, uint16_t default_port, uint32_t* ip, uint16_t* port);

#ifdef __cplusplus
}
#endif

#endif

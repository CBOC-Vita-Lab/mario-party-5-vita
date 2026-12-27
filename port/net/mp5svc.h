/* mp5svc: the Mario Party 5 online service client (task M3-3; design mp-design.md 5.2 and section 9).
 *
 * Adapted from Melee HD's hdsvc.cpp / hdsvc.h (Melee HD platforms/vita-hd/net, licence and authorship as in port/net/vendor/PROVENANCE.txt): the same HTTPS stack
 * (vendored np_http: np_https + mbedtls on the Vita, a plain HTTP client for the host harness and the tests), the same account file, proof-of-work sign-up,
 * request pacing and error sentences, but a plain C interface of its own (no Melee screens' oc_* contract) and NONE of ranked play, sets, boards, solo, spectators,
 * regions-as-matchmaking or the leaderboard. Service: https://mp5.psvita.dev (profile "party" of mp5-online, mp5-online PROTOCOL.md section 0).
 *
 * What it does: accounts (register with proof of work, rename, relay-only, delete), the public room list, create / join by code / Quick Join / direct call by
 * connect code, the lobby view of the room the account is in (held polls, paced by the server), friends (list, recent, add / accept / decline / remove / block,
 * invites with a toast), problem reports, and the three party calls: playing (host: the party runs, members stop polling), lost (a console lost its peers, or the
 * acting host reports the agreed drops: the next player hosts), end (the acting host: statistics, the room closes).
 *
 * Threading: nothing here blocks. Every request runs on the HTTP client's own worker; mp5svc_pump(), called once per frame on the game thread (or from the
 * hub's poll), moves finished answers into the cached views. All strings are plain ASCII/UTF-8, copied, fixed size. The ticket / endpoint / punch / started
 * calls of the link bring-up are NOT here: the vendored VLink online transport makes them (mp5svc_prepare_transport() hands it the account).
 * Operations (create, join, leave, friends changes, rename ...) run one at a time in order; mp5svc_op() says LOADING / READY / ERROR for the last one started
 * and mp5svc_error() is the sentence for the player. Port code is C++ (np_http is); the interface is extern "C". */
#ifndef MP5SVC_H
#define MP5SVC_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { MP5SVC_IDLE = 0, MP5SVC_LOADING, MP5SVC_READY, MP5SVC_ERROR } Mp5SvcState;
typedef enum { MP5SVC_MODE_PARTY = 0, MP5SVC_MODE_MINIGAME = 1 } Mp5SvcMode;
typedef enum { MP5SVC_VIS_CODE = 0, MP5SVC_VIS_FRIENDS = 1, MP5SVC_VIS_PUBLIC = 2 } Mp5SvcVisibility;
typedef enum { MP5SVC_OFFLINE = 0, MP5SVC_ONLINE, MP5SVC_IN_ROOM, MP5SVC_IN_PARTY } Mp5SvcPresence;

#define MP5SVC_MAX_MEMBERS 4
#define MP5SVC_MAX_ROOMS 12
#define MP5SVC_MAX_FRIENDS 32
#define MP5SVC_MAX_REQUESTS 8
#define MP5SVC_MAX_INVITES 4
#define MP5SVC_MAX_RECENT 10

/* ---- setup ------------------------------------------------------------------------------------------------------------------------- */
/* base_url NULL = the build's default (https://mp5.psvita.dev; env MP5SVC_URL overrides it for the harness; http:// is refused on the Vita); app_version "1.2.3"
 * (X-Msc-App); build_hex 8-64 hex (X-Msc-Build: build + rule-block format; rooms only take equal ones); data_dir where online.dat lives ("ux0:data/mp5/online",
 * default; env MP5_ONLINE_DIR on the host). Any may be NULL. Reloads the account for the new address. */
void mp5svc_configure(const char* base_url, const char* app_version, const char* build_hex, const char* data_dir);
void mp5svc_set_build(const char* build_hex);
const char* mp5svc_build_hex(void);
uint32_t mp5svc_build_fingerprint(void); /* FNV-1a of the hex text (what the engine's join check compares) */
void mp5svc_pump(void);                  /* once per frame */
void mp5svc_shutdown(void);              /* cancels everything, saves the account file */
bool mp5svc_update_required(void);       /* latched on HTTP 426: show mp5svc_error() */
bool mp5svc_keep_awake_active(void);     /* lock-free: inside a room or a party */

/* ---- status (title screen of the hub; at most every 60 s, only while the hub is open) ------------------------------------------------------ */
typedef struct Mp5SvcStatus {
    Mp5SvcState state;
    bool online;       /* the service answered and is not in maintenance */
    bool maintenance;
    char message[96];  /* maintenance text */
    int rooms_public, rooms_open;
    bool kill_register, kill_rooms, kill_quick, kill_friends, kill_turn, kill_report;
} Mp5SvcStatus;
void mp5svc_status_request(void);
const Mp5SvcStatus* mp5svc_status(void);

/* ---- account ------------------------------------------------------------------------------------------------------------------------ */
typedef struct Mp5SvcAccount {
    bool registered;
    char name[16];
    char code[20]; /* connect code "FALCO#482" */
    int region;    /* informational (bit: 1 JP 2 NA 4 EU 8 KR 16 OCE 32 SA); the party profile does not match on it */
    bool relay_only;
    int input_delay; /* 0 = Auto, else frames (kept in the account file for the hub's settings page) */
} Mp5SvcAccount;
const Mp5SvcAccount* mp5svc_account(void);
void mp5svc_register(const char* name);   /* challenge, proof of work in slices, register; result through mp5svc_op() */
void mp5svc_rename(const char* name);
void mp5svc_set_relay_only(bool on);
void mp5svc_set_input_delay(int frames);
void mp5svc_delete_account(void);
int mp5svc_name_filtered(const char* utf8); /* 0 fine, 1 refused */
Mp5SvcState mp5svc_op(void);                 /* the last operation started */
const char* mp5svc_error(void);              /* a sentence for the player */
bool mp5svc_busy(void);                      /* an operation is queued or running */

/* ---- rooms -------------------------------------------------------------------------------------------------------------------------- */
typedef struct Mp5SvcRoomCreate {
    char name[28];     /* "" = the server names it */
    int visibility;    /* Mp5SvcVisibility */
    int mode;          /* Mp5SvcMode */
    int max_players;   /* 2..4 (4 when out of range) */
    char ruleset[36];  /* token [a-z0-9][a-z0-9_.-]{0,31}: the fingerprint of the host's rule block; "" = "party" */
} Mp5SvcRoomCreate;

typedef struct Mp5SvcMember {
    int slot;
    char name[16];
    char code[20];
    bool host, you;
    int link;          /* 0 ok, 1 quiet, 2 lost (the server's view of silence; during a party nobody polls) */
} Mp5SvcMember;

typedef struct Mp5SvcRoomView {
    Mp5SvcState state; /* READY while the account is in a room */
    char code[8];
    char name[28];
    int mode, visibility, max_players;
    char ruleset[36];
    char room_state[10]; /* "open", "ready", "started" */
    bool you_host;
    int my_slot, host_slot, host_epoch;
    int member_count;
    Mp5SvcMember members[MP5SVC_MAX_MEMBERS];
    bool p2p;          /* no pair is steered to the relay */
    unsigned version;
} Mp5SvcRoomView;

typedef struct Mp5SvcRoomRow {
    char code[8];
    char name[28];
    char host[16], host_code[20];
    int mode, players, max_players;
    char room_state[10];
    char ruleset[36];
    bool joinable, compatible, full;
    int ping_ms; /* -1 unknown */
} Mp5SvcRoomRow;
typedef struct Mp5SvcRooms {
    Mp5SvcState state;
    int count, total;
    Mp5SvcRoomRow rows[MP5SVC_MAX_ROOMS];
} Mp5SvcRooms;

void mp5svc_rooms_request(int mode /* -1 = any */, bool open_only);   /* the public list (GET /v1/rooms/public) */
const Mp5SvcRooms* mp5svc_rooms(void);
void mp5svc_room_create(const Mp5SvcRoomCreate* c);
void mp5svc_room_join(const char* code);          /* by code, "ABC234" */
void mp5svc_room_quick(int mode /* -1 = any */);  /* Quick Join; "There is no open room right now. Create one!" when none (error code no_room: mp5svc_error_is_no_room()) */
bool mp5svc_error_is_no_room(void);
bool mp5svc_call(const char* connect_code);       /* direct call by connect code: answered like join (mp5svc_op(), then mp5svc_room()); false without an account */
void mp5svc_hangup(void);                         /* == mp5svc_room_leave() */
void mp5svc_room_leave(void);
void mp5svc_room_kick(int slot);                  /* host, lobby only */
const Mp5SvcRoomView* mp5svc_room(void);          /* the lobby view; kept fresh by held polls until mp5svc_set_match_active(true) */
bool mp5svc_notice_take(char* out, int out_size); /* "The host left the room." ... once each */
const char* mp5svc_room_code(void);               /* "" none */
const char* mp5svc_match_id(void);                /* the match record id once every console called started ("" until then) */
const char* mp5svc_room_ruleset(void);
int mp5svc_room_player_count(void);

/* ---- friends ------------------------------------------------------------------------------------------------------------------------ */
typedef struct Mp5SvcFriend { char name[16], code[20], status[44], room[8]; int presence; /* Mp5SvcPresence */ } Mp5SvcFriend;
typedef struct Mp5SvcInvite { char from_name[16], from_code[20], room[8]; int age_sec; bool call; } Mp5SvcInvite;
typedef struct Mp5SvcFriends {
    Mp5SvcState state;
    int count, request_count, invite_count, recent_count, blocked_count;
    Mp5SvcFriend friends[MP5SVC_MAX_FRIENDS];
    Mp5SvcFriend requests[MP5SVC_MAX_REQUESTS];
    Mp5SvcInvite invites[MP5SVC_MAX_INVITES];
    Mp5SvcFriend recent[MP5SVC_MAX_RECENT];
} Mp5SvcFriends;
void mp5svc_friends_request(void);        /* refresh now (and recent players) */
void mp5svc_friends_watch(bool on);       /* poll every ~45 s while the friends / hub page is open (invite toasts); off otherwise: costs requests */
const Mp5SvcFriends* mp5svc_friends(void);
void mp5svc_friend_add(const char* code);
void mp5svc_friend_accept(const char* code);
void mp5svc_friend_decline(const char* code);
void mp5svc_friend_remove(const char* code);
void mp5svc_friend_block(const char* code);
void mp5svc_friend_invite(const char* code); /* into the room the account is in */
void mp5svc_friend_set_status(const char* text);
bool mp5svc_toast_take(char* out, int out_size, char* room_out /* >= 8 bytes, may be NULL */); /* "NAME invited you to a room" / "NAME is calling you" */

/* ---- the party calls (the netplay layer; every one retries by itself, the answer is read through the state getters) ----------------------------- */
/* After the VLink online transport called started and the links are up, the host says the party runs; members make no further calls. 0 none, 1 sending, 2 done, -1 failed. */
void mp5svc_set_match_active(bool on);    /* the lobby stops polling; the room is only peeked at when a call needs the match id */
bool mp5svc_match_active(void);
bool mp5svc_playing(int lease_sec /* 0 = server default (7200); 60..14400 */);
int mp5svc_playing_state(void);
/* Lost: slots_mask 0 = this console lost every peer (it is removed from the room); else bit n = player slot n agreed dropped (acting host, or the next player in line
 * when the host itself dropped): the room's host becomes the lowest remaining slot (mp5svc_room()->host_slot / host_epoch are updated from the answer). One call per event.
 * mp5svc_lost_state(): 0 none, 1 sending, 2 done (mp5svc_lost_removed() = removed slot mask of the last answer), -1 failed. */
bool mp5svc_lost(unsigned slots_mask);
int mp5svc_lost_state(void);
unsigned mp5svc_lost_removed(void);
/* End (acting host only): statistics, no verification. result "ok" | "desync" | "lost", mode MP5SVC_MODE_*, digest 8-64 hex (final state digest). Needs the match id
 * (peeks the room first when it is not known yet). 0 none, 1 sending, 2 sent (the room is closed on the server), -1 failed. */
bool mp5svc_end(int turns, int board, int mode, int frames, const char* digest_hex, const char* result);
int mp5svc_end_state(void);
/* A problem report (POST /v1/report): note <= 400 chars, log <= 24000 (the service scrubs addresses again), events <= 16000 (desync: build, frame, last 64 digests,
 * delay history, path kind), conn = a one-line connection summary <= 1200. 0 started, <0 not possible (no account, one running). */
int mp5svc_report_problem(const char* note, const char* log, const char* events, const char* conn);
int mp5svc_report_state(void);            /* 0 none, 1 sending, 2 sent, -1 failed */
const char* mp5svc_report_error(void);

/* ---- for the transport -------------------------------------------------------------------------------------------------------------------- */
/* Hands the account (base URL, token, app version, build) to the vendored net stack (NpNetConfigureService); false without an account. */
bool mp5svc_prepare_transport(void);
int mp5svc_op_failed(void);                       /* 1: the last operation ended in an error (mp5svc_error() says why) */
const char* mp5svc_account_name(void);
void mp5svc_account_options(int* relay_only, int* input_delay);

#ifdef __cplusplus
}
#endif
#endif

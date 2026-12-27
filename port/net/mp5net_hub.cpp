/* mp5net hub (LAN part), see mp5net_hub.h. Forked from Melee HD's hdnet_hub.cpp (platforms/vita-hd/net, same author): the link bring-up phases
 * (NpLanRadioPoll for Same Wi-Fi / Nearby, direct IP, ad hoc teardown), the browse / host / join phases and the Vita-power helpers are Melee's;
 * the ranked / service / online-ticket part, the hdnet_rules block, the pc_lan_* API and the match report are not carried over (online is M3);
 * new here: plain UDP link, sealed rooms, the party-option rule block, return to the same lobby after a party, console list for the lobby page.
 * Online part (M3-5, behind MP5HUB_ONLINE): the attach / paths / lobby handshake of Melee's hdnet_hub.cpp (poll_online, hdnet_ticket_open, read_room) on top of mp5svc
 * instead of hdsvc: the ticket is the room the mp5svc account is in, rooms are 2-4 consoles with a dynamic lobby, the service calls of a party (started, playing,
 * lost, end) are made here.
 * Melee HD: (c) its authors, see port/net/vendor/PROVENANCE.txt and the licence headers of the vendored files. */
#include "mp5net_hub.h"
#include "mp5_text_clean.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef MP5HUB_VLINK
#include "hdnet_hub.h"
#include "vlink/np_glue.h"
#include "vlink/vlink.h"
extern "C" {
__attribute__((weak)) int mp5_vita_is_pstv(void);           /* provided by the Vita build (M2-5): true on a PS TV (no ad hoc radio) */
__attribute__((weak)) bool np_vita_radio_closing(void);     /* vlink_vita_radio.cpp */
__attribute__((weak)) void NpLanWifiSetDirectPeer(uint32_t ip, uint16_t port); /* vlink_vita.cpp (Vita only) */
}
#endif

#ifdef MP5HUB_ONLINE
#ifndef MP5HUB_VLINK
#error "MP5HUB_ONLINE needs MP5HUB_VLINK (the online transport is a VLink backend)"
#endif
#include "mp5svc.h"
#include "vlink/online/np_online.h"
#include "vlink/online/np_online_api.h"
#endif

#if defined(__vita__)
#include <psp2/net/netctl.h>
#include <psp2/sysmodule.h>
#elif !defined(_WIN32)
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace NpNet { bool SystemRandom(void*, void* out, size_t n); }
extern "C" uint64_t hdnet_now_us(void);

namespace {

const uint64_t kJoinTimeoutUs = 12000000ull;        /* no welcome from the host */
const uint64_t kLinkTimeoutUs = 75000000ull;        /* the radio / Wi-Fi did not come up */
const uint64_t kNearbyHintUs = 30000000ull;         /* Nearby: nobody seen for this long -> mp5hub_nearby_hint() (Melee audit B13) */
const uint64_t kRejoinWindowUs = 20000000ull;       /* after a party: the host may still be re-opening the lobby */
const uint64_t kCloseTimeoutUs = 10000000ull;       /* ad hoc teardown safety */

struct Hub {
    Mp5HubPhase ph = MP5HUB_IDLE;
    Mp5HubConfig cfg;
    char name[MP5NET_NAME_MAX] = "Player";
    Mp5netCallbacks cb;
    bool cb_set = false;
    char why[160] = {};
    char passcode[16] = {};         /* the room's passcode (host: chosen; guest: typed) */
    bool joined_with_code = false;
    bool may_need_code = false;
    bool sealed = false;
    bool net_up = false;
    uint64_t t0 = 0;
    /* what return_to_lobby needs */
    bool was_host = false;
    HdnetAddr host_addr = {0, 0};
    int my_slot = -1;
    uint64_t rejoin_until = 0;
    /* the rule block */
    bool rules_ok = false;
    Mp5HubRules rules;
    uint8_t gw[MP5HUB_GW_MAX];
    int gw_len = 0;
    bool direct_pending = false;
    uint32_t direct_ip = 0;
    uint16_t direct_port = 0;
    bool reopen = false;
    uint64_t alone_since = 0;       /* Nearby: when this console began to be alone (no room listed / nobody joined); 0 = not alone */
    Mp5netCallbacks wrap = {};   /* online: the hub's own event hook, forwards to cb */
} H;

#ifdef MP5HUB_ONLINE
struct Online {
    bool active = false;            /* an online session (attach .. close) exists */
    bool attached = false;
    char room[8] = {};
    uint64_t t0 = 0;                /* the attach began (overall limit of LINKING / JOINING loops) */
    int relinks = 0;
    bool started_sent = false, playing_sent = false, ended_sent = false;
    unsigned dropped_mask = 0;      /* service slots of consoles the engine agreed to drop (cumulative) */
    unsigned reported_mask = 0;     /* of those, the ones this console already told the service about */
    uint64_t last_relink = 0;
    char text[120] = {};
} O;
#endif

uint64_t now() { return hdnet_now_us(); }

/* test hooks: MP5HUB_LINK_TIMEOUT_MS / MP5HUB_HINT_MS shorten the radio time-out and the Nearby hint delay (never set on a Vita) */
uint64_t env_us(const char* key, uint64_t dflt) {
    const char* v = getenv(key);
    if (!v || !*v) return dflt;
    char* end = nullptr;
    unsigned long long ms = strtoull(v, &end, 10);
    return end && !*end && ms > 0 ? (uint64_t)ms * 1000ull : dflt;
}
uint64_t link_timeout_us() { return env_us("MP5HUB_LINK_TIMEOUT_MS", kLinkTimeoutUs); }
uint64_t nearby_hint_us() { return env_us("MP5HUB_HINT_MS", kNearbyHintUs); }

void set_why(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void set_why(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(H.why, sizeof H.why, fmt, ap);
    va_end(ap);
}

void fail(const char* msg) {
    set_why("%s", msg);
    mp5net_log("mp5hub: failed: %s", H.why);
    H.ph = MP5HUB_FAILED;
}

#ifdef MP5HUB_VLINK
bool is_pstv() { return mp5_vita_is_pstv != nullptr && mp5_vita_is_pstv(); }
#endif

void resolve_name() {
    const char* cand = H.cfg.net.name;
#ifdef MP5HUB_ONLINE
    if ((!cand || !cand[0]) && H.cfg.link == MP5HUB_LINK_ONLINE) cand = mp5svc_account_name();
#endif
#ifdef MP5HUB_VLINK
    if (!cand || !cand[0]) cand = NpLanPlayerName();
#endif
    if (!cand || !cand[0]) {
#if defined(__vita__)
        cand = "Vita";
#else
        cand = "Player";
#endif
    }
    if (!mp5_text_clean_str(H.name, sizeof H.name, cand)) mp5_text_clean_str(H.name, sizeof H.name, "Player");
}

void set_code(const char* c) {
    snprintf(H.passcode, sizeof H.passcode, "%s", c ? c : "");
    mp5net_set_passcode(H.passcode);
}

void clear_code() { set_code(""); H.sealed = false; H.joined_with_code = false; }

void ip_text(uint32_t ip, char* out, size_t cap) { snprintf(out, cap, "%u.%u.%u.%u", ip >> 24, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255); }

/* ---- the rule block ------------------------------------------------------------------------------------------------------------ */
void put16(uint8_t* p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }

/* the engine is down or the link is lost */
bool link_lost() {
#ifdef MP5HUB_VLINK
    if (H.cfg.link != MP5HUB_LINK_UDP) return VLink::Default().IsLost();
#endif
    return false;
}

const char* lost_text() { return H.cfg.link == MP5HUB_LINK_ADHOC ? "Nearby connection lost." : "Wi-Fi connection lost."; }

void listen_again() { mp5net_lan_listen(1); }

/* back to BROWSE after a failed / left / closed room; the transport stays up */
void to_browse(const char* why_or_null) {
    if (mp5net_state() != MP5NET_IDLE) mp5net_reset();
    clear_code();
#ifdef MP5HUB_VLINK
    if (NpLanWifiSetDirectPeer) NpLanWifiSetDirectPeer(0, 0);
#endif
    H.rules_ok = false;
    H.gw_len = 0;
    H.rejoin_until = 0;
    H.was_host = false;
    H.alone_since = 0;
    if (why_or_null) set_why("%s", why_or_null); else H.why[0] = 0;
    listen_again();
    H.ph = MP5HUB_BROWSE;
}

#ifdef MP5HUB_ONLINE
void online_event(int ev, int arg, void* ud);
void online_stall(int ms, void* ud);
#endif

int net_open() {
    Mp5netConfig c = H.cfg.net;
    c.name = H.name;
    c.max_consoles = MP5NET_MAX_CONSOLES;
#ifdef MP5HUB_VLINK
    c.transport = H.cfg.link == MP5HUB_LINK_UDP ? HDNET_TX_UDP : HDNET_TX_VLINK;
#else
    c.transport = HDNET_TX_UDP;
#endif
    const Mp5netCallbacks* cbp = H.cb_set ? &H.cb : NULL;
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE) {
        int relay = 0, delay = 0;
        mp5svc_account_options(&relay, &delay);
        if (!c.delay) c.delay = delay;
        if (!c.fingerprint) c.fingerprint = mp5svc_build_fingerprint();
        H.wrap.on_event = online_event;   /* the hub reacts to drops (service `lost`), then passes every event on */
        H.wrap.on_stall = online_stall;
        H.wrap.ud = NULL;
        cbp = &H.wrap;
    }
#endif
    if (mp5net_init(&c, cbp) != 0) return -1;
    H.net_up = true;
    return 0;
}

/* READY reached (host: after start; guest: START + the block verified by the engine): the block must also make sense to the game */
void enter_ready() {
    int len = 0;
    const uint8_t* b = mp5net_block(&len);
    const uint8_t* gw = NULL;
    int gl = 0;
    Mp5HubRules r;
    if (!b || mp5hub_rules_parse(b, len, &r, &gw, &gl) != 0 || !r.unlock_all) {
        mp5net_log("mp5hub: the host's rule block is not usable (len %d)", len);
        mp5net_leave();
        H.rules_ok = false;
        fail("The host's party settings could not be read. Both consoles need the same version of the port.");
        return;
    }
    H.rules = r;
    H.gw_len = gl;
    if (gl > 0) memcpy(H.gw, gw, (size_t)gl);
    H.rules_ok = true;
    H.my_slot = mp5net_my_slot();
    H.ph = MP5HUB_READY;
    mp5net_log("mp5hub: START: unlock_all %d, mg pack %d, gw %d bytes, I am console %d", r.unlock_all, r.mg_pack, gl, H.my_slot);
}

void begin_join(const HdnetAddr& a, int want_slot) {
    H.why[0] = 0;
    H.may_need_code = false;
    if (mp5net_state() != MP5NET_IDLE) mp5net_reset();
    mp5net_lan_listen(0);
    H.host_addr = a;
    H.was_host = false;
    if (mp5net_join_slot(&a, want_slot) != 0) { set_why("Could not start the connection."); listen_again(); H.ph = MP5HUB_BROWSE; return; }
    H.ph = MP5HUB_JOINING;
    H.t0 = now();
}

void on_ended_in_lobby(bool joining) {
    const char* et = mp5net_end_text();
    int reason = mp5net_end_reason();
    char text[160];
    snprintf(text, sizeof text, "%s", et && et[0] ? et : (joining ? "Could not join the room." : "The host closed the room."));
    if (joining && reason == MP5NET_END_TIMEOUT && !H.rejoin_until) {
        /* the engine's own join timeout: nobody answered (a wrong or missing passcode looks exactly like this: the datagrams cannot be read) */
        H.may_need_code = true;
        snprintf(text, sizeof text, H.passcode[0] ? "The host did not answer, or the passcode is wrong." :
                 "The host did not answer. Check that you are on the same Wi-Fi, or that this room needs a passcode.");
        to_browse(text);
        H.may_need_code = true;
        return;
    }
    /* after a party the host may not have re-opened the lobby yet: "full" / no answer inside the window means try again */
    if (joining && H.rejoin_until && now() < H.rejoin_until && (reason == MP5NET_END_FULL || reason == MP5NET_END_TIMEOUT || reason == MP5NET_END_HOSTLEFT)) {
        HdnetAddr a = H.host_addr;
        int slot = H.my_slot;
        uint64_t until = H.rejoin_until;
        mp5net_reset();
        if (mp5net_join_slot(&a, slot) == 0) { H.ph = MP5HUB_JOINING; H.t0 = now(); H.rejoin_until = until; return; }
    }
    to_browse(text);
}

#ifdef MP5HUB_ONLINE
void poll_online();
#endif

/* Nearby only (Melee audit B13): how long this console has seen nobody. Alone = browsing with no room listed, or hosting with nobody joined. */
void track_alone(uint64_t t) {
    if (H.cfg.link != MP5HUB_LINK_ADHOC) { H.alone_since = 0; return; }
    bool alone = false;
    if (H.ph == MP5HUB_BROWSE) { Mp5netLanEntry e[2]; alone = mp5net_lan_list(e, 2) == 0; }
    else if (H.ph == MP5HUB_HOSTING) alone = mp5net_console_count() < 2;
    if (!alone) H.alone_since = 0;
    else if (!H.alone_since) H.alone_since = t;
}

void poll_lan() {
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE) { poll_online(); return; }
#endif
    uint64_t t = now();
    track_alone(t);
    switch (H.ph) {
#ifdef MP5HUB_VLINK
    case MP5HUB_LINKING: {
        NpNetFrame();
        int rc = NpLanRadioPoll(1);
        if (rc < 0) { const char* w = ""; NpLanRadioFailKind(&w); fail(w && w[0] ? w : "The local link could not be opened."); return; }
        if (rc != 2) { if (t - H.t0 > link_timeout_us()) { mp5net_log("mp5hub: the radio did not come up in %llu s", (unsigned long long)((t - H.t0) / 1000000ull)); NpLanRadioStop(); fail("The local link did not come up."); } return; }
        resolve_name();
        if (net_open() != 0) { fail("The network link could not be opened."); return; }
        listen_again();
        H.ph = MP5HUB_BROWSE;
        if (H.direct_pending) {
            H.direct_pending = false;
            HdnetAddr a = { H.direct_ip, H.direct_port };
            if (NpLanWifiSetDirectPeer) NpLanWifiSetDirectPeer(H.direct_ip, H.direct_port);
            begin_join(a, -1);
        }
        break;
    }
#endif
    case MP5HUB_BROWSE:
        mp5net_poll();
        if (link_lost()) { mp5net_shutdown(); H.net_up = false; fail(lost_text()); }
        break;
    case MP5HUB_HOSTING:
        mp5net_poll();
        if (link_lost()) { mp5net_shutdown(); H.net_up = false; fail(lost_text()); return; }
        if (mp5net_state() == MP5NET_READY) enter_ready();
        else if (mp5net_state() == MP5NET_ENDED) { const char* et = mp5net_end_text(); to_browse(et && et[0] ? et : "The room closed."); }
        break;
    case MP5HUB_JOINING:
        mp5net_poll();
        if (link_lost()) { mp5net_shutdown(); H.net_up = false; fail(lost_text()); return; }
        if (mp5net_state() == MP5NET_READY) { enter_ready(); }
        else if (mp5net_state() == MP5NET_LOBBY) { H.why[0] = 0; H.rejoin_until = 0; H.my_slot = mp5net_my_slot(); H.ph = MP5HUB_IN_ROOM; }
        else if (mp5net_state() == MP5NET_ENDED) on_ended_in_lobby(true);
        else if (t - H.t0 > kJoinTimeoutUs) {
            if (H.rejoin_until && t < H.rejoin_until) { on_ended_in_lobby(true); return; }
            bool coded = H.passcode[0] != 0;
            H.may_need_code = true;
            char msg[160];
            snprintf(msg, sizeof msg, coded ? "The host did not answer, or the passcode is wrong." :
                     "The host did not answer. Check that you are on the same Wi-Fi, or that this room needs a passcode.");
            to_browse(msg);
            H.may_need_code = true;
        }
        break;
    case MP5HUB_IN_ROOM:
        mp5net_poll();
        if (link_lost()) { mp5net_shutdown(); H.net_up = false; fail(lost_text()); return; }
        if (mp5net_state() == MP5NET_READY) enter_ready();
        else if (mp5net_state() == MP5NET_ENDED) on_ended_in_lobby(false);
        else if (mp5net_state() == MP5NET_HOSTING) { H.was_host = true; H.my_slot = mp5net_my_slot(); H.ph = MP5HUB_HOSTING; }   /* M5-1: the host left the lobby and this console hosts it now */
        break;
    case MP5HUB_READY:
        mp5net_poll();
        if (mp5net_state() == MP5NET_ENDED) {
            const char* et = mp5net_end_text();
            set_why("%s", et && et[0] ? et : "The party ended before it began.");
            H.ph = MP5HUB_ENDED;
        }
        break;
    default: break;
    }
}


#ifdef MP5HUB_ONLINE
/* ---- online (M3-5) -------------------------------------------------------------------------------------------------------------- */
const uint64_t kOnlineServiceUs = 30000000ull;   /* no room view from the service */
const uint64_t kOnlineOverallUs = 120000000ull;  /* attach + joining the host's lobby, retries included */
const uint64_t kOnlineJoinTryUs = 20000000ull;   /* one join try before the room's host is looked up again */

bool online_slot_info(int s, unsigned* vip, int* con) {
    unsigned v = 0;
    int c = 0;
    if (!NpNetSlotInfo(s, &v, NULL, 0, &c)) return false;
    if (vip) *vip = v;
    if (con) *con = c;
    return true;
}

/* the service slot (room slot 0..3) of an engine console, -1 unknown. Both sides use the member's virtual address (the room's, same on every console) */
int online_srv_of_console(int c) {
    if (c < 0) return -1;
    if (c == mp5net_my_slot()) return NpNetMySlot();
    Mp5netConsoleInfo ci;
    if (!mp5net_console_info(c, &ci)) return -1;
    for (int s = 0; s < 4; s++) {
        unsigned vip = 0;
        if (online_slot_info(s, &vip, NULL) && vip == ci.addr.ip) return s;
    }
    return -1;
}

bool online_all_linked() {
    int me = NpNetMySlot(), n = 0;
    if (me < 0) return false;
    for (int s = 0; s < 4; s++) {
        int con = 0;
        if (!online_slot_info(s, NULL, &con)) continue;
        n++;
        if (s != me && !con) return false;
    }
    return n >= 1;
}

int online_member_count() {
    int n = 0;
    for (int s = 0; s < 4; s++) if (online_slot_info(s, NULL, NULL)) n++;
    return n;
}

const char* online_transport_error() {
    const char* e = NpNetError();
    if (e && e[0]) return e;
    const char* r = NpNetRelayText();
    if (r && r[0]) return r;
    return "The online connection failed.";
}

/* the engine's events: an agreed drop is remembered (service slots) and told to the service by the acting host (online_pump) */
void online_event(int ev, int arg, void*) {
    if (ev == MP5NET_EV_PEER_DROPPED) {
        int s = online_srv_of_console(arg);
        if (s >= 0) O.dropped_mask |= 1u << s;
        mp5net_log("mp5hub: console %d dropped (service slot %d)", arg, s);
    }
    if (H.cb_set && H.cb.on_event) H.cb.on_event(ev, arg, H.cb.ud);
}
void online_stall(int ms, void*) {
    if (H.cb_set && H.cb.on_stall) H.cb.on_stall(ms, H.cb.ud);
}

/* once per hub poll: the service client, and the `lost` call of the acting host for drops the engine agreed (one call per agreement) */
void online_pump() {
    mp5svc_pump();
    unsigned todo = O.dropped_mask & ~O.reported_mask;
    if (todo && mp5svc_room_code()[0] && mp5net_is_acting_host() && !O.ended_sent) {
        if (mp5svc_lost(todo)) {
            O.reported_mask |= todo;
            mp5net_log("mp5hub: telling the service about the dropped slots (mask %x)", todo);
        }
    }
}

void online_service_stop() {
    if (!O.active) return;
    if (NpNetActive()) NpNetLeave();   /* keepRoom: the transport does not leave the service's room */
    if (mp5svc_end_state() != 1 && mp5svc_room_code()[0]) mp5svc_room_leave();   /* a pending `end` clears the room itself */
    mp5svc_set_match_active(false);
    O.active = false;
    O.attached = false;
}

void online_relink(const char* why) {
    if (why) set_why("%s", why);
    mp5net_reset();
    H.rules_ok = false;
    H.gw_len = 0;
    ++O.relinks;
    H.ph = MP5HUB_LINKING;
    H.t0 = now();
}

void online_ended_in_lobby(bool joining) {
    int reason = mp5net_end_reason();
    const char* et = mp5net_end_text();
    if (reason == MP5NET_END_TIMEOUT || reason == MP5NET_END_HOSTLEFT) {
        /* the host did not answer or left: the room's host is looked up again (host migration in the service's lobby) */
        online_relink(reason == MP5NET_END_HOSTLEFT ? "The host left the room." : NULL);
        return;
    }
    fail(et && et[0] ? et : (joining ? "Could not join the room." : "The room closed."));
}

bool online_transport_failed() {
    if (NpNetPhase() == NpNet::OnlineNet::FAILED) { fail(online_transport_error()); return true; }
    return false;
}

/* a lobby whose last link went away (the only guest left, or the host of a two-console lobby): the transport says LOST and its own rebuild would end in FAILED
 * ("could not be restored") because nobody is there to connect to. The hub attaches again instead (new paths for whoever is in the room now, same service room;
 * the engine is closed and opened again). At most once every 3 s. */
bool online_lobby_lost() {
    if (NpNetPhase() != NpNet::OnlineNet::LOST) return false;
    uint64_t t = now();
    if (O.last_relink && t - O.last_relink < 3000000ull) return true;
    O.last_relink = t;
    mp5net_log("mp5hub: online: the last link of the lobby ended: attaching to the room again");
    if (H.net_up) { mp5net_shutdown(); H.net_up = false; }
    if (NpNetActive()) NpNetLeave();
    if (!NpNetAttach(O.room, 0, H.name)) { fail("The online room could not be opened."); return true; }
    ++O.relinks;
    O.t0 = t;
    H.rules_ok = false;
    H.gw_len = 0;
    H.was_host = false;
    H.t0 = t;
    H.ph = MP5HUB_LINKING;
    return true;
}

void poll_online() {
    uint64_t t = now();
    switch (H.ph) {
    case MP5HUB_LINKING: {
        int rc = NpLanRadioPoll(0);
        int ph = NpNetPhase();
        if (rc < 0 || ph == NpNet::OnlineNet::FAILED || ph == NpNet::OnlineNet::RELAY_NEEDED) { fail(online_transport_error()); return; }
        if (NpNetMySlot() < 0) { if (t - H.t0 > kOnlineServiceUs) fail("The online service did not answer."); return; }
        if (t - O.t0 > kOnlineOverallUs) { fail("Could not reach the other players. Try 'Relay only' in the online settings."); return; }
        int me = NpNetMySlot(), hs = NpNetHostSlot();
        if (hs < 0) return;
        if (!H.net_up) {
            resolve_name();
            if (net_open() != 0) { fail("The network link could not be opened."); return; }
        }
        H.my_slot = 0;
        if (hs == me) {
            if (mp5net_state() != MP5NET_IDLE) mp5net_reset();
            set_code("");
            H.sealed = false;
            if (mp5net_host() != 0) { fail("Could not open the room."); return; }
            H.was_host = true;
            H.why[0] = 0;
            H.ph = MP5HUB_HOSTING;
            H.t0 = t;
            mp5net_log("mp5hub: online: hosting room %s as service slot %d", O.room, me);
            return;
        }
        unsigned vip = 0;
        int con = 0;
        if (!online_slot_info(hs, &vip, &con) || !con) return;   /* the path to the host is not up yet */
        HdnetAddr a = { vip, H.cfg.net.port ? H.cfg.net.port : (uint16_t)MP5NET_PORT };
        if (mp5net_state() != MP5NET_IDLE) mp5net_reset();
        H.host_addr = a;
        H.was_host = false;
        /* the engine slot of a guest is its SERVICE slot (>= 1: the room's host is the lowest slot and takes engine slot 0), so the order of the consoles is the
         * order of the room's slots: the engine's acting host (lowest surviving console) is always the member the service accepts for `lost` (the host, or the next in line) */
        if (mp5net_join_slot(&a, me >= 1 && me < MP5NET_MAX_CONSOLES ? me : -1) != 0) { fail("Could not start the connection."); return; }
        H.ph = MP5HUB_JOINING;
        H.t0 = t;
        mp5net_log("mp5hub: online: joining the host (service slot %d) as engine slot %d", hs, me);
        break;
    }
    case MP5HUB_HOSTING:
        mp5net_poll();
        if (online_transport_failed()) return;
        if (online_lobby_lost()) return;
        if (mp5net_state() == MP5NET_READY) enter_ready();
        else if (mp5net_state() == MP5NET_ENDED) { const char* et = mp5net_end_text(); fail(et && et[0] ? et : "The room closed."); }
        break;
    case MP5HUB_JOINING:
        mp5net_poll();
        if (online_transport_failed()) return;
        if (online_lobby_lost()) return;
        if (mp5net_state() == MP5NET_READY) enter_ready();
        else if (mp5net_state() == MP5NET_LOBBY) { H.why[0] = 0; H.my_slot = mp5net_my_slot(); H.ph = MP5HUB_IN_ROOM; }
        else if (mp5net_state() == MP5NET_ENDED) online_ended_in_lobby(true);
        else if (t - H.t0 > kOnlineJoinTryUs) online_relink(NULL);
        break;
    case MP5HUB_IN_ROOM:
        mp5net_poll();
        if (online_transport_failed()) return;
        if (online_lobby_lost()) return;
        if (mp5net_state() == MP5NET_READY) enter_ready();
        else if (mp5net_state() == MP5NET_ENDED) online_ended_in_lobby(false);
        else if (mp5net_state() == MP5NET_HOSTING) { H.was_host = true; H.my_slot = mp5net_my_slot(); H.ph = MP5HUB_HOSTING; }   /* the host left the lobby and this console hosts it now: it can start the party */
        break;
    case MP5HUB_READY:
        mp5net_poll();
        if (mp5net_state() == MP5NET_ENDED) {
            const char* et = mp5net_end_text();
            set_why("%s", et && et[0] ? et : "The party ended before it began.");
            H.ph = MP5HUB_ENDED;
        }
        break;
    default: break;
    }
}

/* begin succeeded on this console: the room's `started` (every console), then `playing` (the host: the party runs, nobody polls any more) */
void online_began() {
    if (O.started_sent) return;
    O.started_sent = true;
    if (NpNet::OnlineNet* n = NpNetController())
        if (NpNet::Signal* sg = n->GetSignal()) sg->Started();
    if (NpNetHostSlot() == NpNetMySlot() && !O.playing_sent) { O.playing_sent = true; mp5svc_playing(0); }
}

int online_open() {
    const char* room = mp5svc_room_code();
    if (!room || !room[0]) { fail("You are not in a room."); return -4; }
    if (!mp5svc_prepare_transport()) { fail("Register an online name first."); return -4; }
    int relay = 0, delay = 0;
    mp5svc_account_options(&relay, &delay);
    NpNetSetRelayOnly(relay);
    NpNetSetAutoStarted(0);   /* the room stays open for joins until the party begins (online_began tells the service `started`) */
    if (NpNetActive()) NpNetLeave();
    resolve_name();
    mp5svc_set_match_active(true);   /* from here on the transport polls the room; the service client keeps quiet */
    O = Online();
    O.active = true;
    O.t0 = now();
    snprintf(O.room, sizeof O.room, "%s", room);
    if (!NpNetAttach(room, 0, H.name)) { mp5svc_set_match_active(false); O.active = false; fail("The online room could not be opened."); return -3; }
    O.attached = true;
    H.was_host = false;
    H.t0 = now();
    H.ph = MP5HUB_LINKING;
    mp5net_log("mp5hub: online: attached to room %s (%s)", room, relay ? "relay only" : "auto");
    return 0;
}
#endif

} // namespace

#ifdef MP5HUB_VLINK
/* what the vendored VLink transport / glue ask the hub for (hdnet_tx_vlink.cpp, np_glue.cpp) */
extern "C" int hdnet_hub_mode(void) { return H.cfg.link == MP5HUB_LINK_ONLINE ? HDNET_LINK_ONLINE : H.cfg.link == MP5HUB_LINK_ADHOC ? HDNET_LINK_ADHOC : HDNET_LINK_WIFI; }
extern "C" int NpMenuLinkMode(void) { return H.cfg.link == MP5HUB_LINK_ONLINE ? kNpMenuOnline : H.cfg.link == MP5HUB_LINK_ADHOC ? kNpMenuNearby : kNpMenuWifi; }
#endif

extern "C" {

int mp5hub_rules_build(const Mp5HubRules* r, const void* gw, int gw_len, uint8_t* out, int cap) {
    if (!out || gw_len < 0 || gw_len > MP5HUB_GW_MAX || (gw_len && !gw) || cap < 16 + gw_len) return -1;
    Mp5HubRules d;
    memset(&d, 0, sizeof d);
    if (r) d = *r;
    out[0] = 'M'; out[1] = '5'; out[2] = 'R'; out[3] = 'B';
    out[4] = 1;
    out[5] = 1; /* unlock_all: always on in a networked session */
    out[6] = d.mg_inst; out[7] = d.mg_com; out[8] = d.mg_pack; out[9] = d.mess_speed; out[10] = d.save_mode;
    out[11] = out[12] = out[13] = 0;
    put16(out + 14, (unsigned)gw_len);
    if (gw_len) memcpy(out + 16, gw, (size_t)gw_len);
    return 16 + gw_len;
}

int mp5hub_rules_parse(const uint8_t* b, int len, Mp5HubRules* r, const uint8_t** gw, int* gw_len) {
    if (!b || len < 16) return -1;
    if (b[0] != 'M' || b[1] != '5' || b[2] != 'R' || b[3] != 'B' || b[4] != 1) return -2;
    int gl = b[14] | (b[15] << 8);
    if (gl > MP5HUB_GW_MAX || 16 + gl != len) return -3;
    if (r) {
        r->unlock_all = b[5] & 1;
        r->mg_inst = b[6]; r->mg_com = b[7]; r->mg_pack = b[8]; r->mess_speed = b[9]; r->save_mode = b[10];
    }
    if (gw) *gw = gl ? b + 16 : NULL;
    if (gw_len) *gw_len = gl;
    return 0;
}

bool mp5hub_parse_ipv4(const char* text, uint16_t default_port, uint32_t* out_ip, uint16_t* out_port) {
    if (!text) return false;
    while (*text == ' ' || *text == '\t' || *text == '\r' || *text == '\n') ++text;
    if (!text[0]) return false;
    char buf[64];
    snprintf(buf, sizeof buf, "%s", text);
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == ' ' || buf[len - 1] == '\t' || buf[len - 1] == '\r' || buf[len - 1] == '\n')) buf[--len] = 0;
    if (len == 0) return false;
    uint16_t port = default_port ? default_port : (uint16_t)MP5NET_PORT;
    char* colon = strrchr(buf, ':');
    if (colon) {
        *colon = 0;
        char* end = NULL;
        long p = strtol(colon + 1, &end, 10);
        if (!end || *end != 0 || p < 1 || p > 65535) return false;
        port = (uint16_t)p;
    }
    unsigned a = 0, b = 0, c = 0, d = 0;
    char extra = 0;
    if (sscanf(buf, "%u.%u.%u.%u%c", &a, &b, &c, &d, &extra) != 4) return false;
    if (a > 255 || b > 255 || c > 255 || d > 255) return false;
    uint32_t ip = (a << 24) | (b << 16) | (c << 8) | d;
    if (ip == 0 || ip == 0xFFFFFFFFu) return false;
    if (out_ip) *out_ip = ip;
    if (out_port) *out_port = port;
    return true;
}

int mp5hub_open(const Mp5HubConfig* cfg, const Mp5netCallbacks* cb) {
    if (!cfg) return -1;
    if (H.ph != MP5HUB_IDLE && H.ph != MP5HUB_FAILED && H.ph != MP5HUB_ENDED && H.ph != MP5HUB_BROWSE) {
        if (H.ph == MP5HUB_CLOSING) {
            H.cfg = *cfg;
            if (cb) { H.cb = *cb; H.cb_set = true; } else { memset(&H.cb, 0, sizeof H.cb); H.cb_set = false; }
            H.reopen = true;
            return 0;
        }
        mp5hub_close();
    }
    if (H.net_up) { mp5net_shutdown(); H.net_up = false; }
    H.cfg = *cfg;
    if (cb) { H.cb = *cb; H.cb_set = true; } else { memset(&H.cb, 0, sizeof H.cb); H.cb_set = false; }
    H.why[0] = 0;
    clear_code();
    H.rules_ok = false;
    H.gw_len = 0;
    H.rejoin_until = 0;
    H.direct_pending = false;
    H.may_need_code = false;
    H.alone_since = 0;
    resolve_name();
    H.t0 = now();
    if (cfg->link == MP5HUB_LINK_ONLINE) {
#ifdef MP5HUB_ONLINE
        return online_open();
#else
        fail("This build has no online play.");
        return -3;
#endif
    }
    if (cfg->link == MP5HUB_LINK_UDP) {
        if (net_open() != 0) { fail("The network link could not be opened."); return -1; }
        listen_again();
        H.ph = MP5HUB_BROWSE;
        return 0;
    }
#ifdef MP5HUB_VLINK
    if (cfg->link == MP5HUB_LINK_ADHOC && is_pstv()) { fail("PS TV has no ad hoc Wi-Fi. Use Same Wi-Fi or Online."); return -1; }
    if (cfg->link != MP5HUB_LINK_WIFI && cfg->link != MP5HUB_LINK_ADHOC) { fail("This connection is not available."); return -3; }
    H.ph = MP5HUB_LINKING;
    return 0;
#else
    fail("This build has no Wi-Fi link (plain UDP only).");
    return -3;
#endif
}

void mp5hub_poll(void) {
#ifdef MP5HUB_ONLINE
    if (O.active) online_pump();   /* every phase, also ENDED / FAILED: the service calls (lost, end, playing) still have to finish */
#endif
    switch (H.ph) {
    case MP5HUB_IDLE: case MP5HUB_FAILED: case MP5HUB_ENDED: return;
    case MP5HUB_CLOSING:
#ifdef MP5HUB_VLINK
    {
        NpNetFrame();
        const bool still = np_vita_radio_closing != nullptr && np_vita_radio_closing();
        if (!still || now() - H.t0 > kCloseTimeoutUs) {
            if (still) mp5net_log("mp5hub: ad hoc teardown safety timeout reached");
            H.ph = MP5HUB_IDLE;
            if (H.reopen) { H.reopen = false; mp5hub_open(&H.cfg, H.cb_set ? &H.cb : NULL); }
        }
    }
#else
        H.ph = MP5HUB_IDLE;
#endif
        return;
    case MP5HUB_RUNNING:
        if (mp5net_state() == MP5NET_ENDED) {
            int why = mp5net_end_reason();
            const char* et = mp5net_end_text();
            set_why("%s", why == MP5NET_END_FINISHED || why == MP5NET_END_CANCELLED ? "" : (et ? et : ""));
            H.ph = MP5HUB_ENDED;
        }
        return;
    default: break;
    }
    poll_lan();
}

void mp5hub_close(void) {
    H.reopen = false;
    if (H.net_up) { mp5net_shutdown(); H.net_up = false; }
    clear_code();   /* after the shutdown: another code ends every session, and the goodbye to the others would not get out */
#ifdef MP5HUB_ONLINE
    if (O.active) online_service_stop();
#endif
    H.rules_ok = false;
    H.gw_len = 0;
    H.why[0] = 0;
    H.direct_pending = false;
    H.rejoin_until = 0;
#ifdef MP5HUB_VLINK
    if (H.cfg.link != MP5HUB_LINK_UDP) {
        if (NpLanWifiSetDirectPeer) NpLanWifiSetDirectPeer(0, 0);
        VLink::Default().Stop();
        if (H.ph != MP5HUB_IDLE) NpLanRadioStop();
        if (np_vita_radio_closing != nullptr && np_vita_radio_closing()) {
            if (H.ph != MP5HUB_CLOSING) { H.ph = MP5HUB_CLOSING; H.t0 = now(); mp5net_log("mp5hub: pumping ad hoc radio teardown (CLOSING)"); }
            return;
        }
    }
#endif
    H.ph = MP5HUB_IDLE;
}

/* ---- Nearby: label, beta note, hint (Melee audit B13) ------------------------------------------------------------------------ */
const char* mp5hub_nearby_label(void) { return "Nearby (beta)"; }
const char* mp5hub_nearby_note(void) {
    return "Nearby is a beta. It has not been tested between two consoles yet, so it may not work. Same Wi-Fi is the safe choice.";
}
const char* mp5hub_nearby_hint(void) {
    if (H.cfg.link != MP5HUB_LINK_ADHOC) return "";
    if (H.ph == MP5HUB_FAILED)
        return "Nearby needs two Vitas close together, both set to Nearby. Press Back and try again, or use Same Wi-Fi.";
    if ((H.ph == MP5HUB_BROWSE || H.ph == MP5HUB_HOSTING) && H.alone_since && now() - H.alone_since >= nearby_hint_us())
        return H.ph == MP5HUB_HOSTING
            ? "Nobody has joined yet. The other Vita must choose Nearby, then Join, and sit close by. Press Back to leave."
            : "No room found yet. One Vita must choose Host, the other Join, both on Nearby and close together. Press Back to leave.";
    return "";
}

Mp5HubPhase mp5hub_phase(void) { return H.ph; }
const char* mp5hub_why(void) { return H.why; }
int mp5hub_link(void) { return H.cfg.link; }
bool mp5hub_closing(void) { return H.ph == MP5HUB_CLOSING; }
int mp5hub_keep_awake(void) {
#ifdef MP5HUB_ONLINE
    if (mp5svc_keep_awake_active()) return 1;
#endif
    return H.ph != MP5HUB_IDLE && H.ph != MP5HUB_FAILED && H.ph != MP5HUB_CLOSING && H.ph != MP5HUB_ENDED;
}
bool mp5hub_sealed(void) { return H.sealed; }
const char* mp5hub_passcode(void) { return H.was_host || H.ph == MP5HUB_HOSTING ? H.passcode : ""; }
bool mp5hub_join_may_need_passcode(void) { return H.may_need_code; }

int mp5hub_list(Mp5HubEntry* out, int max) {
    if (H.ph != MP5HUB_BROWSE || !out || max <= 0) return 0;
    Mp5netLanEntry e[8];
    int n = mp5net_lan_list(e, 8);
    if (n > max) n = max;
    for (int i = 0; i < n; i++) {
        memset(&out[i], 0, sizeof out[i]);
        snprintf(out[i].name, sizeof out[i].name, "%.15s", e[i].name);
        ip_text(e[i].addr.ip, out[i].ip, sizeof out[i].ip);
        out[i].consoles = e[i].consoles;
        out[i].max_consoles = e[i].max_consoles;
        out[i].seats_used = e[i].seats_used;
        out[i].in_session = e[i].in_session;
    }
    return n;
}

void mp5hub_suggest_passcode(char out[8]) {
    static const char set[33] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"; /* no I, O, 0, 1 */
    uint8_t r[6];
    out[0] = 0;
    if (!NpNet::SystemRandom(0, r, sizeof r)) return;
    for (int i = 0; i < 6; i++) out[i] = set[r[i] & 31];
    out[6] = 0;
}

int mp5hub_host(const char* passcode) {
    if (H.ph != MP5HUB_BROWSE) return -1;
    H.why[0] = 0;
    if (mp5net_state() != MP5NET_IDLE) mp5net_reset();
    bool sealed = passcode && passcode[0];
    set_code(sealed ? passcode : "");
    H.sealed = sealed;
    if (mp5net_host() != 0) { clear_code(); set_why("Could not open the room."); return -1; }
    mp5net_lan_listen(0);
    H.was_host = true;
    H.my_slot = 0;
    H.ph = MP5HUB_HOSTING;
    H.t0 = now();
    mp5net_log("mp5hub: hosting '%s'%s", H.name, sealed ? " (sealed)" : "");
    return 0;
}

int mp5hub_join_entry(int index, const char* passcode) {
    if (H.ph != MP5HUB_BROWSE || index < 0) return -1;
    Mp5netLanEntry e[8];
    int n = mp5net_lan_list(e, 8);
    if (index >= n) return -1;
    bool coded = passcode && passcode[0];
    set_code(coded ? passcode : "");
    H.sealed = coded;
    H.joined_with_code = coded;
    mp5net_log("mp5hub: joining room %d of the list", index + 1);
    begin_join(e[index].addr, -1);
    return 0;
}

int mp5hub_join_ip(const char* text, const char* passcode) {
    uint32_t ip = 0;
    uint16_t port = 0;
    if (!mp5hub_parse_ipv4(text, 0, &ip, &port)) { set_why("That is not a valid IP address (for example 192.168.1.42)."); return -1; }
    if (H.cfg.link == MP5HUB_LINK_ADHOC) { set_why("Joining by IP address needs Same Wi-Fi."); return -1; }
    if (H.ph != MP5HUB_BROWSE && H.ph != MP5HUB_LINKING) return -1;
    {
        char me[24];
        snprintf(me, sizeof me, "%s", mp5hub_local_ip());
        char want[24];
        ip_text(ip, want, sizeof want);
        if (me[0] && !strcmp(me, want)) { set_why("That is this console's own IP address."); return -1; }
    }
    bool coded = passcode && passcode[0];
    set_code(coded ? passcode : "");
    H.sealed = coded;
    H.joined_with_code = coded;
    if (H.ph == MP5HUB_LINKING) { H.direct_pending = true; H.direct_ip = ip; H.direct_port = port; return 0; }
    HdnetAddr a = { ip, port };
#ifdef MP5HUB_VLINK
    if (H.cfg.link == MP5HUB_LINK_WIFI && NpLanWifiSetDirectPeer) NpLanWifiSetDirectPeer(ip, port);
#endif
    begin_join(a, -1);
    return 0;
}

int mp5hub_leave_room(void) {
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE && O.active) {
        /* online: Leave means leaving the service's room as well (a room has no "browse" to go back to): the link closes, phase IDLE */
        if (H.ph == MP5HUB_LINKING || H.ph == MP5HUB_HOSTING || H.ph == MP5HUB_JOINING || H.ph == MP5HUB_IN_ROOM || H.ph == MP5HUB_READY) {
            if (mp5net_state() != MP5NET_IDLE && mp5net_state() != MP5NET_ENDED) mp5net_leave();
            mp5hub_close();
        }
        return 0;
    }
#endif
    if (H.ph != MP5HUB_HOSTING && H.ph != MP5HUB_JOINING && H.ph != MP5HUB_IN_ROOM) return 0;
    if (mp5net_state() != MP5NET_IDLE && mp5net_state() != MP5NET_ENDED) mp5net_leave();
    to_browse(NULL);
    return 0;
}

int mp5hub_kick(int slot) {
    if (H.ph != MP5HUB_HOSTING || slot < 1 || slot >= MP5NET_MAX_CONSOLES) return -1;
    Mp5netConsoleInfo ci;
    if (!mp5net_console_info(slot, &ci) || !ci.present) return -1;
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE && O.active) {
        const int srv = online_srv_of_console(slot);   /* (asked before the engine forgets the address) */
        if (srv >= 0) mp5svc_room_kick(srv);
        else mp5net_log("mp5hub: console %d is no member the service knows", slot);
    }
#endif
    mp5net_kick(slot);
    return 0;
}

const char* mp5hub_local_ip(void) {
    static char buf[24];
    buf[0] = 0;
#ifdef MP5HUB_VLINK
    if (H.cfg.link == MP5HUB_LINK_WIFI && VLink::Default().IsUp()) {
        uint32_t ip = VLink::Default().LocalVip();
        if (ip != 0 && ip != VLink::kBroadcastVip) ip_text(ip, buf, sizeof buf);
        return buf;
    }
    if (H.cfg.link != MP5HUB_LINK_UDP) return buf;
#endif
#if defined(__vita__)
    if (sceSysmoduleIsLoaded(SCE_SYSMODULE_NET) == SCE_SYSMODULE_LOADED) {
        SceNetCtlInfo info;
        memset(&info, 0, sizeof info);
        if (sceNetCtlInetGetInfo(SCE_NETCTL_INFO_GET_IP_ADDRESS, &info) >= 0) {
            info.ip_address[sizeof(info.ip_address) - 1] = 0;
            snprintf(buf, sizeof buf, "%s", info.ip_address);
        }
    }
#elif !defined(_WIN32)
    /* the address a packet to the outside would leave from (a UDP "connect" sends nothing) */
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd >= 0) {
        sockaddr_in a;
        memset(&a, 0, sizeof a);
        a.sin_family = AF_INET;
        a.sin_port = htons(9);
        a.sin_addr.s_addr = htonl(0xC0A80001u);
        if (connect(fd, (sockaddr*)&a, sizeof a) == 0) {
            sockaddr_in me;
            socklen_t l = sizeof me;
            if (getsockname(fd, (sockaddr*)&me, &l) == 0) ip_text(ntohl(me.sin_addr.s_addr), buf, sizeof buf);
        }
        close(fd);
    }
#endif
    return buf;
}

int mp5hub_players(Mp5HubPlayer* out, int max) {
    if (!out || max <= 0) return 0;
    if (H.ph != MP5HUB_HOSTING && H.ph != MP5HUB_IN_ROOM && H.ph != MP5HUB_READY && H.ph != MP5HUB_RUNNING && H.ph != MP5HUB_JOINING) return 0;
    int n = 0, me = mp5net_my_slot();
    for (int s = 0; s < MP5NET_MAX_CONSOLES && n < max; s++) {
        Mp5netConsoleInfo ci;
        if (!mp5net_console_info(s, &ci) || !ci.present) continue;
        memset(&out[n], 0, sizeof out[n]);
        snprintf(out[n].name, sizeof out[n].name, "%s", ci.name[0] ? ci.name : (s == me ? H.name : "Player"));
        out[n].slot = s;
        out[n].nseats = ci.nseats;
        out[n].is_host = s == mp5net_acting_host();
        out[n].is_local = s == me;
        out[n].rtt_ms = s == me ? -1 : ci.rtt_ms;
        out[n].connected = ci.connected && !ci.dropped;
        n++;
    }
    return n;
}

int mp5hub_start(uint32_t seed, uint64_t epoch, const Mp5HubRules* rules, const void* gw, int gw_len) {
    if (H.ph != MP5HUB_HOSTING) return -1;
    if (mp5net_console_count() < 2) return -2;
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE && (!online_all_linked() || mp5net_console_count() < online_member_count())) {
        set_why("Still connecting to the other players.");
        return -6;   /* every member of the room needs a path (and a place in the lobby) before START: the begin barrier would stall otherwise */
    }
#endif
    uint8_t blk[MP5NET_BLOCK_MAX];
    Mp5HubRules r;
    memset(&r, 0, sizeof r);
    if (rules) r = *rules;
    r.unlock_all = 1;
    int bl = mp5hub_rules_build(&r, gw, gw_len, blk, sizeof blk);
    if (bl < 0) { set_why("The party settings are too large."); return -3; }
    if (!seed) {
        uint8_t b[4] = {};
        NpNet::SystemRandom(0, b, 4);
        seed = (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
        if (!seed) seed = 1;
    }
    if (!epoch) epoch = (uint64_t)time(NULL);
    int rc = mp5net_host_start(seed, epoch, blk, bl);
    if (rc != 0) { set_why("The party could not be started."); return rc < 0 ? rc : -4; }
    enter_ready();
    return H.ph == MP5HUB_READY ? 0 : -5;
}

const Mp5HubRules* mp5hub_rules(void) { return H.rules_ok ? &H.rules : NULL; }
const uint8_t* mp5hub_gw(int* len) {
    if (len) *len = H.rules_ok ? H.gw_len : 0;
    return H.rules_ok && H.gw_len > 0 ? H.gw : NULL;
}

int mp5hub_begin(void) {
    if (H.ph != MP5HUB_READY) return -1;
    if (mp5net_begin() != 0) {
        const char* et = mp5net_end_text();
        set_why("%s", et && et[0] ? et : "The party could not start.");
        H.ph = MP5HUB_ENDED;
        return -2;
    }
    H.ph = MP5HUB_RUNNING;
#ifdef MP5HUB_ONLINE
    if (H.cfg.link == MP5HUB_LINK_ONLINE && O.active) online_began();
#endif
    return 0;
}

int mp5hub_return_to_lobby(void) {
#ifdef MP5HUB_ONLINE
    /* an online party closes its room at the end (`end`): another party needs a new room (create / join, then open again) */
    if (H.cfg.link == MP5HUB_LINK_ONLINE) { set_why("The room closed when the party ended. Make or join a new room."); return -3; }
#endif
    if (H.ph != MP5HUB_ENDED && H.ph != MP5HUB_READY && H.ph != MP5HUB_RUNNING) return -1;
    if (!H.net_up) return -2;
    int why = mp5net_end_reason();
    if (mp5net_state() != MP5NET_ENDED && mp5net_state() != MP5NET_IDLE) mp5net_leave();
    /* only a room that ended well comes back: a desync / drop / incompatible end is final */
    if (mp5net_state() == MP5NET_ENDED && why != MP5NET_END_FINISHED && why != MP5NET_END_CANCELLED && why != MP5NET_END_NONE) {
        if (why == MP5NET_END_LEFT || why == MP5NET_END_HOSTLEFT) { /* the others are gone: the lobby is empty, it is allowed */ }
        else return -3;
    }
    bool was_host = H.was_host || H.my_slot == 0;
    int slot = H.my_slot;
    HdnetAddr ha = H.host_addr;
    char code[16];
    snprintf(code, sizeof code, "%s", H.passcode);
    H.rules_ok = false;
    H.gw_len = 0;
    H.why[0] = 0;
    mp5net_reset();
    set_code(code);
    H.sealed = code[0] != 0;
    if (was_host) {
        if (mp5net_host() != 0) { fail("Could not open the room again."); return -4; }
        H.was_host = true;
        H.my_slot = 0;
        H.ph = MP5HUB_HOSTING;
        H.t0 = now();
        return 0;
    }
    if (slot < 1) slot = -1;
    H.rejoin_until = now() + kRejoinWindowUs;
    mp5net_lan_listen(0);
    if (mp5net_join_slot(&ha, slot) != 0) { fail("Could not reach the room again."); return -5; }
    H.was_host = false;
    H.ph = MP5HUB_JOINING;
    H.t0 = now();
    return 0;
}

int mp5hub_online_info(Mp5HubOnlineInfo* o) {
    if (!o) return -1;
    memset(o, 0, sizeof *o);
#ifdef MP5HUB_ONLINE
    if (H.cfg.link != MP5HUB_LINK_ONLINE || !O.active) return -1;
    NpNet::OnlineInfo in;
    NpNetGetInfo(&in);
    snprintf(o->room, sizeof o->room, "%s", O.room);
    o->my_slot = NpNetMySlot();
    o->host_slot = NpNetHostSlot();
    o->relay_state = in.relayState;
    o->using_relay = NpNetUsingRelay();
    /* which service slots have joined the engine's lobby */
    bool in_lobby[4] = {};
    for (int c = 0; c < MP5NET_MAX_CONSOLES; c++) { int s = online_srv_of_console(c); Mp5netConsoleInfo ci; if (s >= 0 && mp5net_console_info(c, &ci)) in_lobby[s] = true; }
    int worst = 0;
    for (int s = 0; s < 4; s++) {
        unsigned vip = 0;
        int con = 0;
        char nm[MP5NET_NAME_MAX];
        nm[0] = 0;
        if (!NpNetSlotInfo(s, &vip, nm, sizeof nm, &con)) continue;
        Mp5HubOnlineMember& m = o->m[s];
        m.present = 1;
        m.connected = con;
        m.is_you = s == o->my_slot;
        m.is_host = s == o->host_slot;
        m.in_lobby = in_lobby[s];
        m.rtt_ms = m.is_you ? -1 : in.peers[s].rttMs;
        snprintf(m.name, sizeof m.name, "%s", nm);
        if (!m.is_you && con && in.peers[s].state == NpNet::Peer::CONNECTED) {
            m.path_kind = in.peers[s].pathKind == NpNet::CAND_RELAY ? 3 : in.peers[s].pathKind == NpNet::CAND_LOCAL ? 1 : 2;
            if (m.path_kind > worst) worst = m.path_kind;
        }
        o->nmembers++;
        if (con && !m.is_you) o->nconnected++;
    }
    o->worst_path = worst;
    const char* txt = "";
    if (H.ph == MP5HUB_FAILED || in.phase == NpNet::OnlineNet::FAILED) { o->stage = 5; txt = H.why[0] ? H.why : in.error; }
    else if (o->my_slot < 0) { o->stage = 1; txt = "Connecting to the online service..."; }
    else if (in.relayState == 1) { o->stage = 3; txt = in.relayText[0] ? in.relayText : "Setting up the relay..."; }
    else if (online_all_linked() && o->nmembers > 1) { o->stage = 4; txt = in.warning; }
    else { o->stage = 2; txt = o->nmembers > 1 ? "Connecting to the other players..." : "Waiting for other players..."; if (in.warning[0]) txt = in.warning; }
    snprintf(o->text, sizeof o->text, "%s", txt ? txt : "");
    return 0;
#else
    return -1;
#endif
}

bool mp5hub_online_all_linked(void) {
#ifdef MP5HUB_ONLINE
    return H.cfg.link == MP5HUB_LINK_ONLINE && O.active && online_all_linked();
#else
    return false;
#endif
}

int mp5hub_online_end(int turns, int board, int mode, int frames, const char* digest_hex, const char* result) {
#ifdef MP5HUB_ONLINE
    if (H.cfg.link != MP5HUB_LINK_ONLINE || !O.active) return -1;
    if (!mp5net_is_acting_host()) return -2;
    if (!mp5svc_end(turns, board, mode, frames, digest_hex, result)) return -3;
    O.ended_sent = true;
    return 0;
#else
    (void)turns; (void)board; (void)mode; (void)frames; (void)digest_hex; (void)result;
    return -1;
#endif
}

int mp5hub_path_kind(void) {
#ifdef MP5HUB_ONLINE
    Mp5HubOnlineInfo i;
    return mp5hub_online_info(&i) == 0 ? i.worst_path : 0;
#else
    return 0;
#endif
}

} // extern "C"

/* mp5net engine: deterministic input lockstep of up to four consoles / four pad channels (seats) over an unreliable datagram transport.
 * Forked from Melee HD's hdnet_core.cpp (platforms/vita-hd/net, same authors); the lockstep core, link statistics, adaptive delay, time sync and
 * reliable channel are as in Melee. Changed for Mario Party 5 (design port/reports/mp-design.md sections 1, 3.3, 4, 5.1):
 *
 *   Seats      A console owns 1..4 seats. Its input packets carry the pads of all its seats (8 bytes each). Seats are numbered in console-slot order
 *              at START (the host is console 0 = channel 0, which drives the game's menus). An empty seat is a CPU for the whole session.
 *   Block      START carries seed, epoch and a SESSION BLOCK (the host's packed GwCommon + rules) in R_BLOCK chunks, verified with SHA-256.
 *   Drop       A console silent for drop_ms (or that said Leave) becomes a CPU on ONE frame agreed by all survivors:
 *                1. the initiator (lowest surviving console that is not itself a target) sends R_DROP_QUERY{targets};
 *                2. every survivor FREEZES the targets (ignores their inputs from then on) and answers R_DROP_HAVE{newest contiguous frame it holds};
 *                3. F = the maximum (no console can have simulated past its own have, so nobody has passed F); R_DROP{targets, F} goes to everybody;
 *                4. survivors that lack frames up to F ask for them (P_FWDREQ) and any survivor that has them forwards them (P_FWD);
 *                5. from F+1 the target's seats read as CPU (tick output state TAKEOVER on F+1, CPU after).
 *              A survivor that does not answer the query is added to the targets and the query restarts. A dropped console that is still alive is
 *              told with P_DROPPED and ends with END_DROPPED.
 *   Host       Nothing but the drop initiative depends on the host (full mesh, everybody simulates): when console 0 drops, the next console is
 *              the acting host (mp5net_acting_host) and the session goes on.
 *   Removed    Spectators, chat, the scene hand-off marks (a session begins and ends at agreed overlay boundaries: mp5net_begin / mp5net_finish).
 *
 * Model: every console samples its pads each tick and writes them into slot (frame + delay) of its input ring; the ring is streamed to every other
 * console (full mesh) with redundancy until acknowledged. Tick f runs when the slots of frame f of ALL live consoles are present: a missing remote
 * input makes the tick WAIT (bounded, with the stall callback so the UI can keep presenting), never run ahead. Same binary + same inputs + same
 * seed -> same result. Every packet carries the newest (frame, digest) the sender computed; a mismatch ends the session. */
#include "mp5net.h"
#include "hdnet_tx.h"
#include "../include/port/test_env.h"
#include "mp5_text_clean.h"

#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace NpNet { bool SystemRandom(void*, void* out, size_t n); }

extern "C" void pc_log_line(const char* fmt, ...) __attribute__((weak));
extern "C" void hdnet_set_passcode(const char* code); /* hdnet_auth.cpp (vendored) */

extern "C" void mp5net_log(const char* fmt, ...) {
    char line[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    if (pc_log_line) pc_log_line("%s", line);
    else fprintf(stderr, "%s\n", line);
}

namespace {

/* ---- SHA-256 (public domain style, small) -------------------------------------------------------------------------------- */
struct Sha256 {
    uint32_t h[8];
    uint64_t len;
    uint8_t buf[64];
    int n;
    static uint32_t ror(uint32_t x, int r) { return (x >> r) | (x << (32 - r)); }
    void init() {
        static const uint32_t iv[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        memcpy(h, iv, sizeof h);
        len = 0;
        n = 0;
    }
    void block(const uint8_t* p) {
        static const uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be,
            0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa,
            0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85,
            0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
            0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f,
            0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | p[i * 4 + 3];
        for (int i = 16; i < 64; i++) {
            uint32_t s0 = ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; i++) {
            uint32_t S1 = ror(e, 6) ^ ror(e, 11) ^ ror(e, 25), ch = (e & f) ^ (~e & g), t1 = hh + S1 + ch + k[i] + w[i];
            uint32_t S0 = ror(a, 2) ^ ror(a, 13) ^ ror(a, 22), mj = (a & b) ^ (a & c) ^ (b & c), t2 = S0 + mj;
            hh = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }
    void update(const void* data, size_t l) {
        const uint8_t* p = (const uint8_t*)data;
        len += l;
        while (l) {
            size_t t = 64 - (size_t)n;
            if (t > l) t = l;
            memcpy(buf + n, p, t);
            n += (int)t; p += t; l -= t;
            if (n == 64) { block(buf); n = 0; }
        }
    }
    void final(uint8_t out[32]) {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80;
        update(&pad, 1);
        pad = 0;
        while (n != 56) update(&pad, 1);
        uint8_t lb[8];
        for (int i = 0; i < 8; i++) lb[i] = (uint8_t)(bits >> (56 - 8 * i));
        update(lb, 8);
        for (int i = 0; i < 8; i++) { out[i * 4] = (uint8_t)(h[i] >> 24); out[i * 4 + 1] = (uint8_t)(h[i] >> 16); out[i * 4 + 2] = (uint8_t)(h[i] >> 8); out[i * 4 + 3] = (uint8_t)h[i]; }
    }
};

struct Peer;
void reset_peer(Peer* p);
void lobby_host_lost(int gone, int reason);
void lost_before_begin(int slot);
void resend_start_to_lobby_peers();
void send_start_all();
double fabs_d(double v) { return v < 0 ? -v : v; }

enum { RING = 1024, MAXP = MP5NET_MAX_CONSOLES, SEATS = MP5NET_MAX_SEATS };
enum { CKN = 64, LEADN = 48, HDR = 28, MAXPKT = 1400, WINDOW = 64, PADSZ = 8 };
enum PktType : uint8_t { P_INPUT = 1, P_REL = 2, P_FWD = 3, P_FWDREQ = 4, P_JOIN = 5, P_PING = 6, P_BEACON = 7, P_REJECT = 8, P_DROPPED = 9,
                         P_REJOINREQ = 10, P_REJOINACK = 11 /* M5-4 rejoin */ };
enum RelType : uint8_t { R_ACK = 0, R_WELCOME = 1, R_ROSTER = 2, R_START = 3, R_BEGIN = 4, R_BYE = 5, R_BLOCK = 6, R_KICK = 8,
                         R_DROP_QUERY = 9, R_DROP_HAVE = 10, R_DROP = 11,
                         R_RS_REQ = 12, R_RS_READY = 13, R_RS_BLOB = 14, R_RS_END = 15, R_RS_ACK = 7, /* turn-boundary resync (M5-2) */ R_APP = 0x10,
                         R_RJ_ADD = 0xF0, R_RJ_CANCEL = 0xF1 /* M5-4 rejoin: engine-internal, above the application range */ };
enum { RELQ = 32, RELMAX = 200, BLOCKCHUNK = 188 };
enum RejectSub : uint8_t { SUB_PROTO = 0, SUB_BUILD = 1, SUB_DISC = 2 };
const double kFrameMs = 1000.0 / 60.0;
const uint32_t kBeaconMagic = 0x0035504Du; /* "MP5\0" little endian */

struct RelMsg {
    uint16_t seq;
    uint8_t type, len;
    uint8_t data[RELMAX];
    uint64_t sent_at;
    int sends;
};

struct Peer {
    bool present = false, gone = false, reconnecting = false, joined = false;
    bool leaving = false;   /* said Leave: the drop is started at once */
    bool finished = false;  /* clean end (mp5net_finish) */
    bool frozen = false;    /* its inputs are no longer accepted: a drop is being agreed */
    bool dropped = false;   /* agreed drop */
    int32_t drop_frame = -1;
    int begin_round = -1;
    int nseats = 1;
    int first_seat = -1;
    char name[MP5NET_NAME_MAX] = {};
    HdnetAddr addr = {0, 0};
    bool has_id = false;    /* keyed transport: the key this console was met with (host: at its JOIN; guests: from the host's roster) */
    uint8_t id[HdTx::HD_ID_LEN] = {};
    uint64_t told_at = 0;   /* it told this console "you were dropped" (0 = no) */
    int told_away = 0;      /* ... and how sure it is that it was not the one who was away (Engine::away) */
    /* inbound input stream of this console */
    int32_t have = -1;      /* newest contiguous frame stored */
    int32_t acked = -1;     /* newest frame of MY stream this peer acknowledged */
    Mp5Pad ring[RING][SEATS];
    /* link */
    uint64_t last_rx = 0, last_tx = 0, last_ping = 0, join_sent = 0, last_dropnote = 0, last_fwdreq = 0, last_fwd = 0;
    uint32_t last_rx_ts = 0;
    uint64_t last_rx_ts_at = 0;
    uint16_t pseq_tx = 0;
    int32_t pseq_rx = -1;
    uint32_t pk_total = 0, pk_lost = 0;
    int loss_permille = 0;
    double rtt = -1, jit = 0;
    double rtt_lo = -1;           /* the quickest trip of late: what the way itself takes, without waiting */
    bool echo_sent = true;        /* last_rx_ts was reported back already */
    /* reliable channel */
    RelMsg q[RELQ];
    int qn = 0;
    uint16_t tx_seq = 1, rx_expect = 1;
    bool ack_dirty = false;
    /* digests of the peer's reports */
    uint32_t ck[CKN];
    int32_t ckf[CKN];
    /* time sync */
    double lead[LEADN];
    int lead_n = 0, lead_i = 0;
    int32_t tx_hi = -1;
    int32_t rframe = -1;    /* the newest frame number the peer said it is simulating (resync ghost feed) */
    /* rejoin (M5-4), survivor side: this dropped console asked to come back and takes part in the next boundary */
    bool rejoin = false;
    uint32_t rj_nonce = 0;  /* its request id (a new one resets the reliable channel to it) */
    bool rj_ann = false;    /* the acting host announced it (R_RJ_ADD) */
    uint64_t rj_ack_at = 0;
};

struct Query {
    bool active = false;
    uint8_t mask = 0;
    uint32_t nonce = 0;
    uint64_t started = 0;
    bool replied[MAXP] = {};
    int32_t have[MAXP][MAXP];   /* [responder][target] */
};

/* a drop query of another console that is not answered yet, or answered (then its R_DROP is accepted) */
struct Asked { bool active = false, answered = false; int slot = -1; uint8_t mask = 0; uint32_t nonce = 0; };

uint32_t rd32(const uint8_t* p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
uint16_t rd16(const uint8_t* p) { return (uint16_t)(p[0] | p[1] << 8); }
void wr32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
void wr16(uint8_t* p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }

void pad_put(uint8_t* p, const Mp5Pad& d) {
    wr16(p, d.button);
    p[2] = (uint8_t)d.sx; p[3] = (uint8_t)d.sy; p[4] = (uint8_t)d.cx; p[5] = (uint8_t)d.cy;
    p[6] = d.lt; p[7] = d.rt;
}
void pad_get(const uint8_t* p, Mp5Pad* d) {
    d->button = rd16(p);
    d->sx = (int8_t)p[2]; d->sy = (int8_t)p[3]; d->cx = (int8_t)p[4]; d->cy = (int8_t)p[5];
    d->lt = p[6]; d->rt = p[7];
}

bool seq_after(uint16_t a, uint16_t b) { return (int16_t)(a - b) > 0; }

/* turn-boundary resync (M5-2): on a digest mismatch the party is NOT ended; every console reloads the board from the acting host's board data at the next turn boundary */
enum { RS_BLOB_MAX = 4096 };
struct Resync {
    bool enabled = false;      /* the game asked for resync instead of ending on a desync */
    bool pending = false;      /* a mismatch was seen here or announced by a peer; not healed yet */
    bool mute = false;         /* digest comparison is off until the heal (every frame would mismatch) */
    bool waiting = false;      /* inside mp5net_resync_boundary (stall banner wording) */
    bool announced = false;
    uint8_t epoch = 0;         /* in every packet header (byte 13): inputs of an older epoch are ignored */
    int count = 0, fails = 0;
    bool ready[MAXP] = {}, ack[MAXP] = {};
    uint8_t blob[RS_BLOB_MAX];
    int blob_len = 0, blob_got = 0;
    uint8_t sha[32];
    uint32_t seed = 0;
    bool have_end = false, blob_ok = false;
    bool rj_pending = false;   /* a rejoin is waiting for the boundary (pending is set for it too, without muting the digests) */
    uint8_t end_drop = 0, end_rj = 0, end_epoch = 0; /* from R_RS_END: consoles dropped / rejoining, the new epoch */
    uint8_t skip = 0, last_skip = 0;                 /* consoles that gave up their own turn to be here (they were behind after a mismatch): their board data is not one of a turn's end */
    uint64_t ready_at = 0;                           /* when the first console said that it waits at the boundary */
};

/* rejoin, rejoiner side */
struct Rejoin {
    uint32_t nonce = 0;
    uint64_t t0 = 0, last_req = 0, last_any = 0;
    bool acked = false;
    int host = -1;           /* who accepted */
    uint8_t dropmask = 0;
    uint8_t last_mask = 0;   /* who rejoined at the last commit (all consoles) */
};

struct Engine {
    bool up = false;
    Resync rs;
    Rejoin rj;
    Mp5netConfig cfg;
    Mp5netCallbacks cb;
    char my_name[MP5NET_NAME_MAX];
    HdTx* tx = NULL;
    uint16_t port = 0;
    Mp5netState state = MP5NET_IDLE;
    int end_reason = 0;
    uint32_t session = 0;
    uint32_t seed = 0;
    uint64_t epoch = 0;
    uint8_t round = 0;
    bool host = false;          /* lobby authority (created the room, or took over when the host dropped before the party began); in lockstep the acting host is computed */
    uint64_t start_resend_until = 0, start_resend_at = 0; /* a host that took over after START re-sends it for a while to guests that missed it */
    int hslot = 0;              /* console slot of the lobby host (0 until a host change) */
    int me = -1;
    int nconsoles = 0;
    int max_consoles = 2;
    int my_seats = 1;
    int drop_ms = 20000;
    Peer pl[MAXP];
    int seat_console[SEATS];
    int acting_prev = -1;
    int32_t frame = -1;
    int32_t written = -1;
    int delay = 3, delay_want = 3;
    int32_t delay_stable = 0;
    uint64_t begin_us = 0;
    uint32_t my_ck[CKN];
    int32_t my_ckf[CKN];
    int32_t last_ck_frame = -1;
    uint32_t last_ck = 0;
    int desync_frame = -1;
    Mp5netStats st;
    uint64_t last_stall_end = 0, stall_cb_at = 0;
    int stalled_ms_cur = 0;
    bool in_stall_cb = false;
    /* session block */
    uint8_t block[MP5NET_BLOCK_MAX];
    int block_len = 0, block_got = 0;
    uint8_t block_sha[32];
    bool block_ok = false;
    /* app messages */
    struct App { uint8_t type; uint8_t len; uint8_t from; uint8_t data[RELMAX]; }; /* from = console slot of the peer the packet came from (never from the payload) */
    App app[16];
    int app_n = 0;
    /* lan */
    bool lan_on = false;
    struct Lan { bool used; Mp5netLanEntry e; uint64_t at; };
    Lan lan[8];
    uint64_t last_beacon = 0;
    /* join */
    HdnetAddr host_addr = {0, 0};
    uint64_t join_started = 0;
    int want_slot = -1;
    char end_text[240];
    uint8_t buf[2048];
    int32_t delay_hist[8]; int delay_hist_n = 0;
    Query q;
    Asked asked[MAXP];   /* one per console that asks */
    /* Who was away?  0: this console heard somebody all the time, its network was fine.  1: it heard NOBODY for a while, so it may be the one.  2: it stood still
     * itself (no engine call for a while), so it certainly was.  Until it has been together with everybody again. */
    enum { AWAY_NO = 0, AWAY_MAYBE = 1, AWAY_YES = 2 };
    int away = 0; uint32_t away_drops = 0; uint64_t away_at = 0, last_service = 0;
    uint64_t refused_at = 0;    /* rejoiner: when the first console said the party is over (0 = none did) */
    uint64_t last_stranger_log = 0;
    uint32_t query_nonce = 0;
    int32_t drop_log[MAXP];     /* frames of agreed drops, for the report */
    /* host: who was removed from this room; refused until the room closes (reset_session) */
    struct Kicked { bool used; bool has_id; uint8_t id[HdTx::HD_ID_LEN]; HdnetAddr addr; };
    Kicked kicked[16];
    int kicked_n = 0;
#ifdef MP5NET_TESTHOOKS
    int deaf_slot = -1; int32_t deaf_from = 0; /* test only: MP5NET_TEST_DEAF="slot:frame" ignores that console's direct inputs from that frame on */
#endif
};

Engine E;

uint64_t now_us() { return hdnet_now_us(); }
bool is_console(int slot) { return slot >= 0 && slot < MAXP; }
bool lockstep_on() { return E.state == MP5NET_RUNNING || E.state == MP5NET_RECONNECTING; }

void event(int ev, int arg) { if (E.cb.on_event) E.cb.on_event(ev, arg, E.cb.ud); }
void set_state(Mp5netState s) {
    if (E.state == s) return;
    E.state = s;
    event(MP5NET_EV_STATE, (int)s);
}

void send_bye_burst(uint8_t reason);
bool alive(int i);

/* The last console that is still in a running party (the others went silent and were dropped).  It keeps the party open: whoever comes back joins again at the
 * next turn boundary.  Its own game must not end because of the network any more. */
bool alone() {
    if (!lockstep_on() || E.me < 0) return false;
    for (int i = 0; i < MAXP; i++) if (i != E.me && alive(i)) return false;
    return true;
}

void set_end_text(int r) {
    const char* t = "";
    switch (r) {
    case MP5NET_END_LEFT: t = "The other players left the game."; break;
    case MP5NET_END_TIMEOUT: t = "The connection to the other players was lost."; break;
    case MP5NET_END_DESYNC: t = "The game went out of sync, so the party was ended."; break;
    case MP5NET_END_INCOMPATIBLE: return; /* set by the caller (names both versions) */
    case MP5NET_END_BLOCK: t = "The party settings from the host did not arrive intact."; break;
    case MP5NET_END_FULL: t = "That room is full."; break;
    case MP5NET_END_CANCELLED: t = "You left the game."; break;
    case MP5NET_END_DROPPED: t = "Connection lost."; break;
    case MP5NET_END_FINISHED: t = "The party is over."; break;
    case MP5NET_END_HOSTLEFT: t = "The host left the room."; break;
    case MP5NET_END_KICKED: t = "The host removed you from the room."; break;
    case MP5NET_END_SLEEP: t = "The console went to sleep, so the game was ended. Start or join a new room to play again."; break;
    case MP5NET_END_REJOIN_REFUSED: t = "The party has already ended, so you can't rejoin it."; break;
    default: break;
    }
    snprintf(E.end_text, sizeof E.end_text, "%s", t);
}

void end_session(int reason, bool notify_peers = false) {
    if (E.state == MP5NET_ENDED) return;
    if (notify_peers) send_bye_burst((uint8_t)reason);
    E.end_reason = reason;
    set_end_text(reason);
    mp5net_log("mp5net: session ended (%d) %s", reason, E.end_text);
    set_state(MP5NET_ENDED);
}

/* ---- packet building ---------------------------------------------------------------------------------------------------- */
int put_hdr(uint8_t* b, uint8_t type, Peer* to) {
    b[0] = 'M'; b[1] = 'H'; b[2] = MP5NET_PROTO; b[3] = type;
    wr32(b + 4, E.session);
    wr32(b + 8, E.cfg.fingerprint);
    b[12] = (uint8_t)(E.me < 0 ? 0xFF : E.me);
    b[13] = E.rs.epoch;
    /* (a console that was dropped starts with new numbers when it asks to come back: until its request is here, the old ones confirm nothing) */
    wr16(b + 14, to && !(to->dropped && !to->rj_nonce && E.state != MP5NET_REJOINING) ? (uint16_t)(to->rx_expect - 1) : 0);
    wr16(b + 16, to ? to->pseq_tx++ : 0);
    uint64_t now = now_us();
    wr32(b + 18, (uint32_t)now);
    wr32(b + 22, to ? to->last_rx_ts : 0);
    uint32_t hold = 0;
    if (to && to->last_rx_ts_at) hold = (uint32_t)((now - to->last_rx_ts_at) / 100);
    if (to) to->echo_sent = true;
    wr16(b + 26, hold > 0xFFFF ? 0xFFFF : (uint16_t)hold);
    return HDR;
}

void tx_to(Peer* p, const uint8_t* b, int n) {
    if (!E.tx || !p) return;
    E.tx->send(p->addr, b, (size_t)n);
    p->last_tx = now_us();
    E.st.bytes_tx += (uint64_t)n;
    p->ack_dirty = false;
}

void send_simple(Peer* p, PktType t, const uint8_t* body = NULL, int blen = 0) {
    uint8_t b[HDR + 64];
    int n = put_hdr(b, t, p);
    if (blen > 0 && blen <= 64) { memcpy(b + n, body, (size_t)blen); n += blen; }
    tx_to(p, b, n);
}

/* ---- reliable channel --------------------------------------------------------------------------------------------------- */
bool rel_send(Peer* p, uint8_t type, const void* data, int len) {
    if (!p || !p->present || len < 0 || len > RELMAX || p->qn >= RELQ) return false;
    RelMsg& m = p->q[p->qn++];
    m.seq = p->tx_seq++;
    m.type = type;
    m.len = (uint8_t)len;
    if (len) memcpy(m.data, data, (size_t)len);
    m.sent_at = 0;
    m.sends = 0;
    return true;
}

void rel_flush(Peer* p, uint64_t now) {
    double rto = p->rtt > 0 ? p->rtt * 1.6 + 20 : 120;
    if (rto < 60) rto = 60;
    if (rto > 600) rto = 600;
    int sent = 0;
    for (int i = 0; i < p->qn && sent < 4; i++) {
        RelMsg& m = p->q[i];
        if (m.sends == 0 || now - m.sent_at > (uint64_t)(rto * 1000)) {
            uint8_t b[HDR + 4 + RELMAX];
            int n = put_hdr(b, P_REL, p);
            wr16(b + n, m.seq); b[n + 2] = m.type; b[n + 3] = m.len;
            memcpy(b + n + 4, m.data, m.len);
            tx_to(p, b, n + 4 + m.len);
            m.sent_at = now;
            m.sends++;
            sent++;
        }
    }
}

void rel_acked(Peer* p, uint16_t ack) {
    int w = 0;
    for (int i = 0; i < p->qn; i++)
        if (seq_after(p->q[i].seq, ack)) p->q[w++] = p->q[i];
    p->qn = w;
}

/* to every present console but this one that is not dropped/finished/in `skip` */
void rel_all(uint8_t type, const void* data, int len, uint8_t skip = 0) {
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        if (i == E.me || !p.present || (p.dropped && !p.rejoin) || p.finished || (skip >> i & 1)) continue;
        rel_send(&p, type, data, len);
    }
}

void send_bye_burst(uint8_t reason) {
    if (!E.up || !E.tx || E.state == MP5NET_IDLE || E.state == MP5NET_ENDED || E.state == MP5NET_JOINING || E.state == MP5NET_REJOINING) return;
    uint8_t b[1] = {reason};
    rel_all(R_BYE, b, 1);
    for (int r = 0; r < 3; r++) {
        uint64_t now = now_us();
        for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && !E.pl[i].dropped) {
            if (E.pl[i].qn > 0) E.pl[i].q[E.pl[i].qn - 1].sent_at = 0;
            rel_flush(&E.pl[i], now);
        }
        E.tx->service();
        if (r < 2) hdnet_sleep_us(2000);
    }
}

/* ---- roster / seats --------------------------------------------------------------------------------------------------- */
enum { IDL = HdTx::HD_ID_LEN, ROSTER_ONE = 1 + MP5NET_NAME_MAX + 4 + 2 + 1 + IDL, ROSTER_LEN = 1 + MAXP * ROSTER_ONE }; /* the last IDL bytes: the console's id, zero = none */
static_assert(4 + 1 + 8 + (int)ROSTER_LEN + 2 + 32 <= (int)RELMAX, "START fits one reliable message");
bool id_none(const uint8_t* id) { for (int i = 0; i < IDL; i++) if (id[i]) return false; return true; }
bool keyed() { return E.tx && E.tx->keyed(); }

int roster_put(uint8_t* o) {
    int n = 0;
    o[n++] = (uint8_t)E.nconsoles;
    for (int i = 0; i < MAXP; i++) {
        o[n++] = E.pl[i].present ? 1 : 0;
        memcpy(o + n, E.pl[i].name, MP5NET_NAME_MAX); n += MP5NET_NAME_MAX;
        wr32(o + n, E.pl[i].addr.ip); n += 4;
        wr16(o + n, E.pl[i].addr.port); n += 2;
        o[n++] = (uint8_t)E.pl[i].nseats;
        memset(o + n, 0, IDL);
        if (i == E.me) { if (keyed()) E.tx->own_id(o + n); }
        else if (E.pl[i].present && E.pl[i].has_id) memcpy(o + n, E.pl[i].id, IDL);
        n += IDL;
    }
    return n;
}

void compute_seats() {
    int s = 0;
    for (int k = 0; k < SEATS; k++) E.seat_console[k] = -1;
    for (int i = 0; i < MAXP; i++) {
        E.pl[i].first_seat = -1;
        if (!E.pl[i].present) continue;
        E.pl[i].first_seat = s;
        for (int k = 0; k < E.pl[i].nseats && s < SEATS; k++) E.seat_console[s++] = i;
    }
}

/* false: a roster no host can have (more seats than the game has); nothing of it is taken */
bool roster_get(const uint8_t* o, int len) {
    if (len < ROSTER_LEN) return true;
    int n = 1;
    int seats = 0;
    for (int i = 0; i < MAXP; i++) {
        const uint8_t* e = o + 1 + i * ROSTER_ONE;
        const int ns = e[1 + MP5NET_NAME_MAX + 4 + 2];
        if (e[0]) seats += ns < 1 || ns > SEATS ? 1 : ns;
    }
    if (seats > SEATS) { mp5net_log("mp5net: a roster with %d seats is refused", seats); return false; }
    for (int i = 0; i < MAXP; i++) {
        bool pr = o[n++] != 0;
        char name[MP5NET_NAME_MAX];
        mp5_text_clean(name, sizeof name, o + n, MP5NET_NAME_MAX); n += MP5NET_NAME_MAX;
        uint32_t ip = rd32(o + n); n += 4;
        uint16_t port = rd16(o + n); n += 2;
        int ns = o[n++];
        if (ns < 1 || ns > SEATS) ns = 1;
        const uint8_t* id = o + n; n += IDL;
        Peer& p = E.pl[i];
        if (i == E.me) { p.present = pr; continue; }
        if (!pr) { p.present = false; p.has_id = false; continue; }
        if (!p.present) {
            if (i != 0) { const HdnetAddr keep = p.addr; reset_peer(&p); p.addr = keep; } /* somebody else (or the same player again) in this place: the reliable channel starts at 1 on both sides */
            p.present = true;
            p.last_rx = now_us();
            if (i != 0) { p.addr.ip = ip; p.addr.port = port; } /* the host's own address is the one we reached */
            p.have = -1; p.acked = -1;
            if (i != 0) { p.has_id = !id_none(id); memcpy(p.id, id, IDL); } /* (the same for its key: whoever sits at that address has to prove it) */
            event(MP5NET_EV_PEER_JOINED, i);
        }
        p.nseats = ns;
        memcpy(p.name, name, MP5NET_NAME_MAX);
        if (i != 0 && p.addr.ip == 0) { p.addr.ip = ip; p.addr.port = port; }
    }
    int count = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) count++;
    E.nconsoles = count;
    return true;
}

void broadcast_roster() {
    uint8_t o[RELMAX];
    int n = roster_put(o);
    for (int i = 1; i < MAXP; i++)
        if (E.pl[i].present) rel_send(&E.pl[i], R_ROSTER, o, n);
}

int seats_used() {
    int n = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) n += E.pl[i].nseats;
    return n;
}

void stream_reset() {
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        p.have = -1; p.acked = -1; p.gone = false; p.leaving = false; p.finished = false; p.frozen = false; p.dropped = false; p.drop_frame = -1; p.told_at = 0;
        p.lead_n = p.lead_i = 0; p.tx_hi = -1;
        for (int k = 0; k < CKN; k++) p.ckf[k] = -1;
        E.drop_log[i] = -1;
    }
    for (int k = 0; k < CKN; k++) E.my_ckf[k] = -1;
    E.frame = -1; E.written = -1;
    E.last_ck_frame = -1;
    E.desync_frame = -1;
    E.q = Query();
    for (Asked& a : E.asked) a = Asked();
    E.away = 0; E.last_service = 0;
    E.acting_prev = -1;
}

/* ---- delay ---------------------------------------------------------------------------------------------------------------- */
double worst_rtt() {
    double w = -1;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && !E.pl[i].dropped && E.pl[i].rtt > w) w = E.pl[i].rtt;
    return w;
}
double worst_jit() {
    double w = 0;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && !E.pl[i].dropped && E.pl[i].jit > w) w = E.pl[i].jit;
    return w;
}
/* how long an input can be under way: half the quickest trip, and all the waiting on top (it may all be on our way there) */
double worst_way() {
    double w = 0;
    for (int i = 0; i < MAXP; i++) {
        const Peer* p = &E.pl[i];
        if (i == E.me || !p->present || p->dropped || p->rtt < 0) continue;
        double lo = p->rtt_lo >= 0 && p->rtt_lo < p->rtt ? p->rtt_lo : p->rtt;
        double wait = p->rtt - lo, v = lo / 2.0 + (wait > 2.0 * p->jit ? wait : 2.0 * p->jit);
        if (v > w) w = v;
    }
    return w;
}
int worst_loss() {
    int w = 0;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && E.pl[i].loss_permille > w) w = E.pl[i].loss_permille;
    return w;
}

int auto_delay() {
    double rtt = worst_rtt();
    if (rtt < 0) return 3;
    double need = worst_way() + 4.0 + (worst_loss() > 30 ? 8.0 : 0.0);
    int d = (int)(need / kFrameMs + 0.999);
    if (d < 2) d = 2; /* floor 2 on Same Wi-Fi / Nearby (design section 7) */
    if (d > 12) d = 12;
    return d;
}

int setting_to_delay(int s) { return s <= 0 ? 0 : (s > 16 ? 16 : s); }

/* ---- stats / quality ------------------------------------------------------------------------------------------------------ */
double lead_avg(Peer* p) {
    if (p->lead_n < 8) return 0;
    double a[LEADN];
    int n = p->lead_n;
    for (int i = 0; i < n; i++) a[i] = p->lead[i];
    for (int i = 1; i < n; i++) { double v = a[i]; int j = i - 1; while (j >= 0 && a[j] > v) { a[j + 1] = a[j]; j--; } a[j + 1] = v; }
    int lo = n / 3, hi = n - n / 3;
    double s = 0;
    for (int i = lo; i < hi; i++) s += a[i];
    return s / (hi - lo);
}

double lead_max() {
    double m = -99;
    bool any = false;
    for (int i = 0; i < MAXP; i++) {
        if (i == E.me || !E.pl[i].present || E.pl[i].dropped) continue;
        double v = lead_avg(&E.pl[i]);
        if (!any || v > m) m = v;
        any = true;
    }
    return any ? m : 0;
}

/* ---- acting host / eligibility -------------------------------------------------------------------------------------------- */
bool alive(int i) { return E.pl[i].present && !E.pl[i].dropped && !E.pl[i].finished; }

int acting_host() {
    for (int i = 0; i < MAXP; i++)
        if (!(i == E.me && E.state == MP5NET_REJOINING) && E.pl[i].present && !E.pl[i].dropped && !E.pl[i].leaving && !E.pl[i].gone) return i;
    return -1;
}

/* whose board data a boundary exchange takes: the acting host's, unless it (and maybe the next) gave up its turn to come */
int rs_source() {
    for (int i = 0; i < MAXP; i++)
        if (!(i == E.me && E.state == MP5NET_REJOINING) && E.pl[i].present && !E.pl[i].dropped && !E.pl[i].leaving && !E.pl[i].gone && !(E.rs.skip >> i & 1)) return i;
    return -1;
}

/* is `s` allowed to run a drop agreement for `mask`? (nobody lower is alive and outside the mask) */
bool valid_initiator(int s, uint8_t mask) {
    if (s < 0 || s >= MAXP || (mask >> s & 1)) return false;
    for (int j = 0; j < s; j++)
        if (alive(j) && !(mask >> j & 1)) return false;
    return true;
}

void note_acting_host() {
    int a = acting_host();
    if (a != E.acting_prev) {
        int old = E.acting_prev;
        E.acting_prev = a;
        if (old >= 0 && a >= 0) {
            mp5net_log("mp5net: acting host is now console %d", a);
            event(MP5NET_EV_HOST_CHANGED, a);
        }
    }
}

/* ---- inbound ------------------------------------------------------------------------------------------------------------- */
Peer* peer_by_addr(const HdnetAddr& a) {
    for (int i = 0; i < MAXP; i++)
        if (E.pl[i].present && i != E.me && E.pl[i].addr.ip == a.ip && E.pl[i].addr.port == a.port) return &E.pl[i];
    return NULL;
}

void note_link(Peer* p, const uint8_t* b, uint64_t now) {
    p->last_rx = now;
    uint32_t ts = rd32(b + 18);
    /* Wi-Fi hands packets over in bunches (power saving: about ten a second).  The newest of a bunch was always quick; the one that waited longest
     * is what the input delay has to cover, so that one is reported back. */
    if (p->echo_sent || !p->last_rx_ts_at || (int32_t)(((uint32_t)now - ts) - ((uint32_t)p->last_rx_ts_at - p->last_rx_ts)) >= 0) {
        p->last_rx_ts = ts;
        p->last_rx_ts_at = now;
        p->echo_sent = false;
    }
    uint32_t echo = rd32(b + 22);
    uint16_t hold = rd16(b + 26);
    if (echo) {
        uint32_t el = (uint32_t)now - echo;
        double rtt = (double)el / 1000.0 - (double)hold / 10.0;
        if (rtt >= 0 && rtt < 5000) {
            if (p->rtt_lo < 0 || rtt < p->rtt_lo) p->rtt_lo = rtt;
            else p->rtt_lo += (rtt - p->rtt_lo) * 0.001;
            if (p->rtt < 0) { p->rtt = rtt; p->jit = 0; }
            else {
                double d = rtt - p->rtt;
                p->jit += (fabs_d(d) - p->jit) * 0.125;
                p->rtt += d * 0.125;
            }
        }
    }
    uint16_t ps = rd16(b + 16);
    if (p->pseq_rx >= 0) {
        int16_t gap = (int16_t)(ps - (uint16_t)p->pseq_rx);
        if (gap > 1) p->pk_lost += (uint32_t)(gap - 1);
        if (gap > 0) { p->pk_total += (uint32_t)gap; p->pseq_rx = ps; }
    } else {
        p->pseq_rx = ps;
        p->pk_total = 1;
    }
    if (p->pk_total >= 240) {
        p->loss_permille = (int)(p->pk_lost * 1000 / p->pk_total);
        p->pk_total = p->pk_lost = 0;
    }
}

void do_desync(int32_t f) {
    if (E.desync_frame >= 0) return;
    E.desync_frame = f;
    E.st.desyncs++;
    mp5net_log("mp5net: DESYNC at frame %d", f);
    event(MP5NET_EV_DESYNC, f);
    if (E.rs.enabled && lockstep_on()) {   /* heal at the next turn boundary instead of ending the party */
        E.rs.pending = true; E.rs.mute = true;
        if (!E.rs.announced) { E.rs.announced = true; rel_all(R_RS_REQ, NULL, 0); }
        mp5net_log("mp5net: out of sync at frame %d: will reload from the acting host at the next turn boundary", f);
        return;
    }
    end_session(MP5NET_END_DESYNC, true);
}

void ck_compare(Peer* p, int32_t f, uint32_t ck) {
    int idx = f & (CKN - 1);
    p->ckf[idx] = f; p->ck[idx] = ck;
    if (E.rs.mute) return;
    if (E.my_ckf[idx] == f && E.my_ck[idx] != ck && lockstep_on()) {
        mp5net_log("mp5net: digest mismatch at frame %d (local %08x remote %08x)", f, E.my_ck[idx], ck);
        do_desync(f);
    }
}

/* store `count` frames of console p starting at `first`, pads packed nseats per frame; returns frames taken */
int store_frames(Peer* p, int32_t first, int count, const uint8_t* pads, int32_t upto) {
    int taken = 0;
    for (int i = 0; i < count; i++) {
        int64_t f = (int64_t)first + i;
        if (f <= p->have) continue;
        if (f != (int64_t)p->have + 1) break;
        if (upto >= 0 && f > upto) break;
        if (E.frame >= 0 && f > (int64_t)E.frame + RING - 16) break;
        if (E.frame < 0 && f > RING - 16) break;
        for (int s = 0; s < p->nseats; s++) pad_get(pads + (i * p->nseats + s) * PADSZ, &p->ring[f & (RING - 1)][s]);
        p->have = (int32_t)f;
        taken++;
    }
    return taken;
}

void on_input(Peer* p, int slot, const uint8_t* b, int n, uint64_t now) {
    const uint8_t* q = b + HDR;
    int left = n - HDR;
    if (left < 4 + 4 + 1 + 1 + 4 + 4 + 4) return;
    int32_t rframe = (int32_t)rd32(q); q += 4;
    int32_t first = (int32_t)rd32(q); q += 4;
    int count = *q++;
    int ns = *q++;
    left -= 10;
    if (ns != p->nseats || left < count * ns * PADSZ + 12) return;
    const uint8_t* pads = q;
    q += count * ns * PADSZ;
    int32_t ack = (int32_t)rd32(q); q += 4;
    int32_t ckf = (int32_t)rd32(q); q += 4;
    uint32_t ck = rd32(q);
    int32_t upto = -1;
#ifdef MP5NET_TESTHOOKS
    if (slot == E.deaf_slot) upto = E.deaf_from - 1;
#endif
    store_frames(p, first, count, pads, upto);
    {   /* it is added to later, so no further than a console can be.  (From the peer's last one on: while this console waits at a turn boundary the peer goes on
         * for as long as its turn lasts.) */
        const int32_t from = E.rs.waiting && p->rframe > E.frame ? p->rframe : E.frame < 0 ? 0 : E.frame, top = from < 1 << 30 ? from + RING : 1 << 30;
        if (rframe > top) rframe = top;
    }
    if (rframe > p->rframe) p->rframe = rframe;
    if (ack > p->acked && ack <= E.written) p->acked = ack; /* M5-3: a peer can only acknowledge frames of mine that exist (INT_MAX made send_inputs_to overflow) */
    if (ckf >= 0) ck_compare(p, ckf, ck);
    if (E.frame >= 0 && p->rtt >= 0) {
        double lead = ((double)E.frame - (double)rframe) - ((p->rtt_lo >= 0 && p->rtt_lo < p->rtt ? p->rtt_lo : p->rtt) / 2.0) / kFrameMs; /* M5-3: in double (int E.frame - INT_MIN overflowed) */
        p->lead[p->lead_i] = lead;
        p->lead_i = (p->lead_i + 1) % LEADN;
        if (p->lead_n < LEADN) p->lead_n++;
    }
    (void)slot; (void)now;
}

/* P_FWD: [target u8][first i32][count u8][pads of target's seats...] frames of console `target` forwarded by a survivor */
void on_fwd(const uint8_t* b, int n) {
    const uint8_t* q = b + HDR;
    int left = n - HDR;
    if (left < 6) return;
    int x = q[0];
    int32_t first = (int32_t)rd32(q + 1);
    int count = q[5];
    q += 6; left -= 6;
    if (!is_console(x) || x == E.me || !E.pl[x].present || !E.pl[x].dropped) return; /* only for an agreed drop (F known) */
    Peer& t = E.pl[x];
    if (left < count * t.nseats * PADSZ) return;
    int taken = store_frames(&t, first, count, q, t.drop_frame);
    if (taken > 0) mp5net_log("mp5net: %d forwarded frame(s) of console %d stored (now have %d of %d)", taken, x, t.have, t.drop_frame);
}

/* P_FWDREQ: [target u8][from i32]: somebody lacks frames `from..` of console `target`; send what we hold */
void on_fwdreq(Peer* from_peer, const uint8_t* b, int n) {
    if (n < HDR + 5) return;
    int x = b[HDR];
    int32_t from = (int32_t)rd32(b + HDR + 1);
    if (!is_console(x) || !E.pl[x].present || x == E.me) return;
    Peer& t = E.pl[x];
    if (from < 0 || t.have < from) return;
    uint64_t now = now_us();
    if (now - from_peer->last_fwd < 15000) return;
    from_peer->last_fwd = now;
    int per = (MAXPKT - HDR - 6) / (t.nseats * PADSZ);
    if (per > 60) per = 60;
    int count = t.have - from + 1;
    if (count > per) count = per;
    if (from < t.have - (RING - 32)) return;
    uint8_t out[MAXPKT];
    int k = put_hdr(out, P_FWD, from_peer);
    out[k++] = (uint8_t)x;
    wr32(out + k, (uint32_t)from); k += 4;
    out[k++] = (uint8_t)count;
    for (int i = 0; i < count; i++)
        for (int s = 0; s < t.nseats; s++) { pad_put(out + k, t.ring[(from + i) & (RING - 1)][s]); k += PADSZ; }
    tx_to(from_peer, out, k);
}

void send_reject(const HdnetAddr& to, uint8_t why, uint8_t sub) {
    uint8_t b[HDR + 2 + MP5NET_VERSION_MAX + 8];
    int n = put_hdr(b, P_REJECT, NULL);
    b[n++] = why;
    b[n++] = sub;
    memset(b + n, 0, MP5NET_VERSION_MAX);
    snprintf((char*)b + n, MP5NET_VERSION_MAX, "%s", E.cfg.version);
    n += MP5NET_VERSION_MAX;
    wr32(b + n, E.cfg.fingerprint); n += 4;
    wr32(b + n, E.cfg.disc_id); n += 4;
    if (E.tx) E.tx->send(to, b, (size_t)n);
}

/* a console that was removed from this room: by its key, or by its address (a console that opened its link again has a new key but the same address; in an
 * internet room the address is the member's own) */
bool was_kicked(const HdnetAddr& from, const uint8_t* id) {
    for (const Engine::Kicked& k : E.kicked) {
        if (!k.used) continue;
        if (keyed() && k.has_id && !memcmp(k.id, id, IDL)) return true;
        if (k.addr.ip == from.ip && k.addr.port == from.port) return true;
    }
    return false;
}

void on_join(const HdnetAddr& from, const uint8_t* b, int n, uint64_t now) {
    enum { JOIN_BODY = 1 + 1 + MP5NET_NAME_MAX + MP5NET_VERSION_MAX + 4 };
    if (!E.host || n < HDR + JOIN_BODY) return;
    int pref = (b[HDR] >> 4) - 1;
    int ns = b[HDR + 1];
    char name[MP5NET_NAME_MAX];
    mp5_text_clean(name, sizeof name, b + HDR + 2, MP5NET_NAME_MAX);
    uint32_t disc = rd32(b + HDR + 2 + MP5NET_NAME_MAX + MP5NET_VERSION_MAX);
    if (b[2] != MP5NET_PROTO) { send_reject(from, MP5NET_END_INCOMPATIBLE, SUB_PROTO); return; }
    if (rd32(b + 8) != E.cfg.fingerprint) { send_reject(from, MP5NET_END_INCOMPATIBLE, SUB_BUILD); return; }
    if (E.cfg.disc_id && disc && disc != E.cfg.disc_id) { send_reject(from, MP5NET_END_INCOMPATIBLE, SUB_DISC); return; }
    uint8_t id[IDL] = {};
    if (keyed() && !E.tx->peer_id(from, id)) return;
    Peer* have = peer_by_addr(from);
    if (keyed()) {
        for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && E.pl[i].has_id && !memcmp(E.pl[i].id, id, IDL)) { have = &E.pl[i]; have->addr = from; }
        if (have && memcmp(have->id, id, IDL) != 0) { /* another console at a guest's address (it was started again): the old one is gone */
            if (E.state != MP5NET_HOSTING) return;
            have->present = false; have->has_id = false; E.nconsoles--;
            event(MP5NET_EV_PEER_LEFT, (int)(have - E.pl));
            broadcast_roster();
            have = NULL;
        }
    }
    if (was_kicked(from, id)) { send_reject(from, MP5NET_END_KICKED, 0); return; }
    if (have) { rel_flush(have, now); return; } /* a repeated JOIN */
    if (E.state != MP5NET_HOSTING || E.hslot != 0) { send_reject(from, MP5NET_END_FULL, 0); return; } /* (a host that took over a lobby accepts no new joiners: they reach slot 0 only) */
    if (ns < 1 || ns > SEATS || seats_used() + ns > SEATS) { send_reject(from, MP5NET_END_FULL, 0); return; }
    Peer* p = NULL;
    int slot = -1;
    if (pref >= 1 && pref < E.max_consoles && !E.pl[pref].present) { p = &E.pl[pref]; slot = pref; }
    else for (int i = 1; i < E.max_consoles; i++) if (!E.pl[i].present) { p = &E.pl[i]; slot = i; break; }
    if (!p) { send_reject(from, MP5NET_END_FULL, 0); return; }
    reset_peer(p);
    p->present = true; p->joined = true;
    p->addr = from;
    p->has_id = keyed(); memcpy(p->id, id, IDL);
    p->nseats = ns;
    memcpy(p->name, name, MP5NET_NAME_MAX);
    p->last_rx = now;
    E.nconsoles++;
    mp5net_log("mp5net: a console joined as console %d (%d seat%s)", slot, ns, ns == 1 ? "" : "s");
    uint8_t w[4 + MP5NET_NAME_MAX + 1];
    w[0] = (uint8_t)slot; w[1] = (uint8_t)E.max_consoles; w[2] = (uint8_t)ns;
    w[3] = (uint8_t)E.pl[E.me].nseats;
    memcpy(w + 4, E.my_name, MP5NET_NAME_MAX);
    rel_send(p, R_WELCOME, w, 4 + MP5NET_NAME_MAX);
    event(MP5NET_EV_PEER_JOINED, slot);
    broadcast_roster();
}

void on_start_msg(const uint8_t* d, int len) {
    /* [seed4][round1][epoch8][roster][blen2][sha32] */
    int need = 4 + 1 + 8 + ROSTER_LEN + 2 + 32;
    if (len < need) return;
    E.seed = rd32(d);
    E.round = d[4];
    E.epoch = (uint64_t)rd32(d + 5) | (uint64_t)rd32(d + 9) << 32;
    if (!roster_get(d + 13, ROSTER_LEN)) { end_session(MP5NET_END_BLOCK, true); return; }
    int bl = rd16(d + 13 + ROSTER_LEN);
    memcpy(E.block_sha, d + 13 + ROSTER_LEN + 2, 32);
    stream_reset();
    compute_seats();
    E.block_len = bl > MP5NET_BLOCK_MAX ? -1 : bl;
    E.block_got = 0;
    E.block_ok = false;
    mp5net_log("mp5net: START seed %08x consoles %d block %d bytes", E.seed, E.nconsoles, bl);
    if (E.block_len < 0) { end_session(MP5NET_END_BLOCK, true); return; }
    if (E.block_len == 0) { E.block_ok = true; set_state(MP5NET_READY); event(MP5NET_EV_START, 0); }
}

void on_block_msg(const uint8_t* d, int len) {
    if (len < 3 || E.block_len <= 0 || E.block_ok) return;
    int off = rd16(d);
    int l = len - 2;
    if (off != E.block_got || off + l > E.block_len) { end_session(MP5NET_END_BLOCK, true); return; }
    memcpy(E.block + off, d + 2, (size_t)l);
    E.block_got += l;
    if (E.block_got == E.block_len) {
        Sha256 s; uint8_t h[32];
        s.init(); s.update(E.block, (size_t)E.block_len); s.final(h);
        if (memcmp(h, E.block_sha, 32) != 0) { mp5net_log("mp5net: session block SHA-256 mismatch"); end_session(MP5NET_END_BLOCK, true); return; }
        E.block_ok = true;
        set_state(MP5NET_READY);
        event(MP5NET_EV_START, 0);
    }
}

/* ---- drop agreement --------------------------------------------------------------------------------------------------------- */
void asked_service(uint64_t now);
void apply_drop(uint8_t mask, const int32_t F[MAXP]) {
    if (mask >> E.me & 1) { end_session(MP5NET_END_DROPPED, false); return; }
    for (int x = 0; x < MAXP; x++) {
        if (!(mask >> x & 1) || !E.pl[x].present) continue;
        Peer& p = E.pl[x];
        if (p.dropped) {
            if (p.drop_frame != F[x]) mp5net_log("mp5net: DROP CONFLICT console %d: %d vs %d", x, p.drop_frame, F[x]);
            continue;
        }
        p.dropped = true; p.frozen = true; p.drop_frame = F[x]; p.reconnecting = false;
        E.drop_log[x] = F[x];
        E.st.drops++;
        if ((int64_t)E.frame > (int64_t)F[x] + 1) { mp5net_log("mp5net: DROP of console %d at %d arrived after frame %d: out of sync", x, F[x], E.frame); do_desync(E.frame); }
        mp5net_log("mp5net: console %d dropped at frame %d; its seats become CPUs on frame %d", x, F[x], F[x] + 1);
        event(MP5NET_EV_PEER_DROPPED, x);
    }
    E.q = Query();
    if (E.state == MP5NET_RECONNECTING) {
        bool still = false;
        for (int i = 0; i < MAXP; i++) if (E.pl[i].reconnecting) still = true;
        if (!still) set_state(MP5NET_RUNNING);
    }
    note_acting_host();
    int others = 0;
    bool silent = false;   /* one that did not say goodbye may come back */
    for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present) { if (!E.pl[i].dropped) others++; else if (!E.pl[i].gone && !E.pl[i].finished) silent = true; }
    if (others == 0) {
        if (!silent || !E.rs.enabled) end_session(MP5NET_END_LEFT, false);
        else mp5net_log("mp5net: nobody else is left; the party stays open in case somebody comes back");
    }
}

void send_dropped_note(Peer* p, uint8_t mask) {
    uint8_t b[HDR + 2];
    int n = put_hdr(b, P_DROPPED, p);
    b[n++] = mask;
    b[n++] = (uint8_t)(E.away ? E.away : alone() ? (int)Engine::AWAY_MAYBE : 0);
    tx_to(p, b, n);
}

uint8_t dropped_now() {
    uint8_t m = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present && E.pl[i].dropped) m |= (uint8_t)(1u << i);
    return m;
}

void freeze_mask(uint8_t mask) {
    for (int x = 0; x < MAXP; x++) if ((mask >> x & 1) && E.pl[x].present) E.pl[x].frozen = true;
}

void query_send() {
    uint8_t m[5];
    m[0] = E.q.mask;
    wr32(m + 1, E.q.nonce);
    rel_all(R_DROP_QUERY, m, 5, E.q.mask);
}

void query_start(uint8_t mask, uint64_t now) {
    E.q.active = true;
    E.q.mask = mask;
    E.q.nonce = ++E.query_nonce ^ (uint32_t)E.session;
    E.q.started = now;
    for (int i = 0; i < MAXP; i++) E.q.replied[i] = false;
    freeze_mask(mask);
    mp5net_log("mp5net: starting drop agreement for mask %x", mask);
    query_send();
}

void query_decide() {
    uint8_t mask = E.q.mask;
    int32_t F[MAXP];
    for (int x = 0; x < MAXP; x++) {
        F[x] = -1;
        if (!(mask >> x & 1)) continue;
        int32_t m = E.pl[x].have;
        for (int r = 0; r < MAXP; r++) if (E.q.replied[r] && E.q.have[r][x] > m) m = E.q.have[r][x];
        F[x] = m;
    }
    uint8_t body[1 + 4 * MAXP];
    int n = 0;
    body[n++] = mask;
    for (int x = 0; x < MAXP; x++) if (mask >> x & 1) { wr32(body + n, (uint32_t)F[x]); n += 4; }
    rel_all(R_DROP, body, n, mask);
    for (int x = 0; x < MAXP; x++) {
        Peer& p = E.pl[x];
        if ((mask >> x & 1) && p.present) { send_dropped_note(&p, mask); send_dropped_note(&p, mask); }
    }
    apply_drop(mask, F);
}

/* Does this console see for itself that x is out of the party?  Silence counts from 1.5 s (the initiator waited drop_ms). */
bool seems_gone(int x, uint64_t now) {
    const Peer& p = E.pl[x];
    uint64_t need = (uint64_t)E.drop_ms * 500ull;
    if (need > 1500000ull) need = 1500000ull;
    return !p.present || p.dropped || p.leaving || p.gone || p.finished || (now > p.last_rx && now - p.last_rx >= need);
}

/* "You were dropped" (P_DROPPED).  True when every console this one still hears says so: then its session is over.  A single console saying it while others go
 * on playing has left them, or lies: it is the one that is treated as leaving. */
void told_service(uint64_t now) {
    /* Parts of a party that lost each other both went on, and now hear each other again (alone_service knocks).  Who was away gives way to who was not (Engine::away);
     * between equals the part with the lowest console stays.  So a party never ends for a console that stayed because others were away.  Giving way is "dropped": this
     * console gets the rejoin window. */
    const int away = E.away ? E.away : alone() ? (int)Engine::AWAY_MAYBE : 0;
    if (away) {
        int lowest = E.me;
        for (int i = E.me - 1; i >= 0; i--) if (alive(i) && !E.pl[i].told_at) lowest = i;
        for (int i = 0; i < MAXP; i++) {
            Peer& p = E.pl[i];
            if (i == E.me || !p.present || !p.told_at) continue;
            if (p.told_away < away || (p.told_away == away && i < lowest)) {
                mp5net_log("mp5net: console %d plays on in this party too (away %d, here %d): this one gives way", i, p.told_away, away);
                end_session(MP5NET_END_DROPPED, false);
                return;
            }
            /* ours goes on.  Not dropped here yet: it plays without us already, so it is out */
            if (alive(i)) { p.told_at = 0; if (!p.leaving) { p.leaving = true; note_acting_host(); } }
        }
    }
    for (int i = 0; i < MAXP; i++) if (E.pl[i].dropped) E.pl[i].told_at = 0;   /* it is out for us and does not come first */
    bool any = false, all = true;
    for (int i = 0; i < MAXP; i++) {
        if (i == E.me || !alive(i)) continue;
        if (E.pl[i].told_at) any = true;
        else if (!seems_gone(i, now)) all = false;
    }
    if (!any) return;
    if (all) { end_session(MP5NET_END_DROPPED, false); return; }
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        if (i == E.me || !alive(i) || !p.told_at || p.leaving || now - p.told_at < 2000000ull) continue;
        mp5net_log("mp5net: console %d says it goes on without this one, the others do not: it is out", i);
        p.leaving = true;
        note_acting_host();
    }
}

void away_service(uint64_t now) {
    uint64_t newest = 0;
    int n = 0;
    bool together = true;
    const bool stood = E.last_service && now - E.last_service >= 1500000ull;
    E.last_service = now;
    for (int i = 0; i < MAXP; i++) {
        const Peer& p = E.pl[i];
        if (i == E.me || !alive(i) || p.leaving) continue;
        n++;
        if (p.last_rx > newest) newest = p.last_rx;
        if ((now > p.last_rx && now - p.last_rx > 1000000ull) || p.told_at) together = false;
    }
    if (!n) return;
    if (stood) E.away = Engine::AWAY_YES;
    else if (now > newest && now - newest >= 1500000ull && !E.away) E.away = Engine::AWAY_MAYBE;
    if (stood || !E.away) E.away_drops = E.st.drops;
    if (stood || !together) E.away_at = now;
    else if (E.away && E.st.drops == E.away_drops && now - E.away_at > 3000000ull) E.away = Engine::AWAY_NO;   /* a short gap, nobody was dropped */
}

/* the last console knocks at the ones it dropped, once a second: a console that comes back hears that it is out (P_DROPPED) and can ask to rejoin */
void alone_service(uint64_t now) {
    if (!E.rs.enabled || !alone()) return;
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        if (i == E.me || !p.present || !p.dropped || p.gone || p.rejoin || now - p.last_dropnote <= 1000000ull) continue;
        p.last_dropnote = now;
        send_dropped_note(&p, dropped_now());
    }
}

void drop_service(uint64_t now) {
    if (!lockstep_on()) return;
    away_service(now);
    told_service(now);
    if (!lockstep_on()) return;
    asked_service(now);
    uint64_t drop_us = (uint64_t)E.drop_ms * 1000ull;
    if (E.q.active) {
        /* complete? */
        bool all = true, timed_out = now - E.q.started > 3000000ull;
        uint8_t silent = 0;
        for (int i = 0; i < MAXP; i++) {
            if (i == E.me || !alive(i) || (E.q.mask >> i & 1)) continue;
            if (!E.q.replied[i]) { all = false; silent |= (uint8_t)(1u << i); }
        }
        if (all) { query_decide(); return; }
        if (timed_out) {
            uint8_t heard = 0;   /* no answer, but it still talks to us: it hears the one we miss (asked_service waits), so WE are the one who is cut off */
            for (int i = 0; i < MAXP; i++) if ((silent >> i & 1) && !seems_gone(i, now)) heard |= (uint8_t)(1u << i);
            silent &= (uint8_t)~heard;
            if (silent) {
                mp5net_log("mp5net: drop agreement: consoles %x did not answer, adding them", silent);
                query_start((uint8_t)(E.q.mask | silent), now);
                return;
            }
            if (now - E.q.started > 5000000ull) {   /* (2 s more: a console that died just now is still "heard" at first) */
                mp5net_log("mp5net: consoles %x still play with consoles %x, which this one cannot hear any more: this console is out", heard, E.q.mask);
                end_session(MP5NET_END_DROPPED, false);
            }
            return;
        }
        /* resend queries that may have been lost is the reliable channel's job */
        return;
    }
    uint8_t targets = 0;
    for (int i = 0; i < MAXP; i++) {
        if (i == E.me || !alive(i)) continue;
        Peer& p = E.pl[i];
        if (p.leaving || (p.last_rx && now - p.last_rx >= drop_us)) targets |= (uint8_t)(1u << i);
    }
    if (!targets) return;
    if (!valid_initiator(E.me, targets)) return; /* the lowest surviving console runs it */
    query_start(targets, now);
    if (!E.q.active) return;
    /* only this console left alive? decide at once */
    bool any = false;
    for (int i = 0; i < MAXP; i++) if (i != E.me && alive(i) && !(targets >> i & 1)) any = true;
    if (!any) query_decide();
}

/* Somebody runs a drop agreement.  Its targets below it (the host, usually) have to be out of the party in THIS console's eyes too, or one guest could
 * have the others throw the host out: until then the query waits (asked_service).  Targets above it are the decision of the acting host. */
void on_drop_query(int slot, const uint8_t* d, int len) {
    if (len < 5 || !lockstep_on()) return;
    uint8_t mask = d[0];
    if (!valid_initiator(slot, mask) || (mask >> E.me & 1)) return;
    Asked& a = E.asked[slot];
    a = Asked();
    a.active = true; a.slot = slot; a.mask = mask; a.nonce = rd32(d + 1);
    asked_service(now_us());
}

void asked_one(Asked& a, uint64_t now) {
    if (!a.active || a.answered) return;
    const int slot = a.slot;
    const uint8_t mask = a.mask;
    if (!alive(slot) || E.pl[slot].leaving) { a = Asked(); return; }
    for (int j = 0; j < slot; j++) if ((mask >> j & 1) && !seems_gone(j, now)) return;
    a.answered = true;
    const uint32_t nonce = a.nonce;
    if (E.q.active) E.q = Query(); /* a lower console runs it: yield */
    freeze_mask(mask);
    uint8_t out[1 + 4 + 4 * MAXP];
    int n = 0;
    wr32(out, nonce); n = 4;
    out[n++] = mask;
    for (int x = 0; x < MAXP; x++) if (mask >> x & 1) { wr32(out + n, (uint32_t)E.pl[x].have); n += 4; }
    rel_send(&E.pl[slot], R_DROP_HAVE, out, n);
}

void asked_service(uint64_t now) { for (Asked& a : E.asked) asked_one(a, now); }

void on_drop_have(int slot, const uint8_t* d, int len) {
    if (!E.q.active || len < 5) return;
    if (slot < 0 || slot >= MAXP || E.pl[slot].dropped || (E.q.mask >> slot & 1)) return;
    uint32_t nonce = rd32(d);
    uint8_t mask = d[4];
    if (nonce != E.q.nonce || mask != E.q.mask) return;
    int n = 5;
    int64_t max_hv = (int64_t)E.frame + E.delay + 64;
    for (int x = 0; x < MAXP; x++) {
        if (!(mask >> x & 1)) continue;
        if (len < n + 4) return;
        int32_t hv = (int32_t)rd32(d + n); n += 4;
        if (hv < -1 || (int64_t)hv > (int64_t)E.frame + RING) return; /* M5-3: same bound as R_DROP (it becomes the agreed F) */
        if ((int64_t)hv > max_hv) hv = (int32_t)max_hv;
        E.q.have[slot][x] = hv;
    }
    E.q.replied[slot] = true;
}

void on_drop(int slot, const uint8_t* d, int len) {
    if (len < 1 || !lockstep_on()) return;
    uint8_t mask = d[0];
    if (!valid_initiator(slot, mask)) return;
    if (!E.asked[slot].active || !E.asked[slot].answered || E.asked[slot].mask != mask) return; /* only what this console was asked about and agreed to */
    int32_t F[MAXP];
    int n = 1;
    for (int x = 0; x < MAXP; x++) {
        F[x] = -1;
        if (!(mask >> x & 1)) continue;
        if (len < n + 4) return;
        F[x] = (int32_t)rd32(d + n); n += 4;
        if (F[x] < -1 || F[x] > E.frame + RING) return; /* M5-3: a drop frame no console can hold (INT_MAX overflowed F + 1 in apply_drop) */
    }
    E.asked[slot] = Asked();
    apply_drop(mask, F);
}

/* fetch missing frames of dropped consoles from the survivors */
void fwd_service(uint64_t now) {
    if (!lockstep_on()) return;
    for (int x = 0; x < MAXP; x++) {
        Peer& t = E.pl[x];
        if (!t.present || !t.dropped || t.have >= t.drop_frame) continue;
        for (int i = 0; i < MAXP; i++) {
            if (i == E.me || !alive(i)) continue;
            Peer& s = E.pl[i];
            if (now - s.last_fwdreq < 40000) continue;
            s.last_fwdreq = now;
            uint8_t b[HDR + 5];
            int n = put_hdr(b, P_FWDREQ, &s);
            b[n++] = (uint8_t)x;
            wr32(b + n, (uint32_t)(t.have + 1)); n += 4;
            tx_to(&s, b, n);
        }
    }
}

/* ---- rejoin (M5-4, design decision 6b) --------------------------------------------------------------------------------------------------- */
/* Survivor side: a dropped console sends P_REJOINREQ{nonce} (every 100 ms) to every console of the party.  Each survivor that agrees it is dropped resets its
 * reliable channel to it on a NEW nonce (both ends start at sequence 1) and lets it take part in the next turn boundary; the acting host answers with
 * P_REJOINACK{nonce, code 0, drop mask} and announces it to the others (R_RJ_ADD).  A party that is not running refuses (code 1); "not dropped yet" is code 2. */
uint8_t drop_mask_now() {
    uint8_t m = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present && E.pl[i].dropped && !E.pl[i].rejoin) m |= (uint8_t)(1u << i);
    return m;
}
uint8_t rejoin_mask() {
    uint8_t m = 0;
    for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && E.pl[i].rejoin) m |= (uint8_t)(1u << i);
    return m;
}
void rel_reset(Peer* p) { p->qn = 0; p->tx_seq = 1; p->rx_expect = 1; p->ack_dirty = false; }
void send_rejoin_ack(Peer* p, uint32_t nonce, uint8_t code, uint8_t dmask) {
    uint8_t body[6];
    wr32(body, nonce); body[4] = code; body[5] = dmask;
    send_simple(p, P_REJOINACK, body, 6);
}
void rejoin_cancel(int x, const char* why) {
    Peer& p = E.pl[x];
    if (!p.rejoin) return;
    p.rejoin = false; p.rj_ann = false; p.rj_nonce = 0;
    rel_reset(&p);
    mp5net_log("mp5net: console %d will not rejoin: %s", x, why);
}

void on_rejoin_req(Peer* p, int slot, const uint8_t* b, int n, uint64_t now) {
    if (n < HDR + 4 || E.state == MP5NET_REJOINING) return;
    uint32_t nonce = rd32(b + HDR);
    if (!nonce) return;
    if (!(lockstep_on() && E.rs.enabled)) { /* the party is over (or never started / cannot resync): no rejoin */
        if (now - p->rj_ack_at > 100000ull) { p->rj_ack_at = now; send_rejoin_ack(p, nonce, 1, 0); }
        return;
    }
    if (!p->dropped) { /* the drop is not agreed here yet: ask it to try again */
        if (now - p->rj_ack_at > 100000ull) { p->rj_ack_at = now; send_rejoin_ack(p, nonce, 2, 0); }
        return;
    }
    /* One console comes back per turn boundary: two at once reset their channels to each other at different times, and neither would know that the other one's seat
     * is human again.  The next one hears "not yet" and stays in line. */
    for (int i = 0; i < MAXP; i++) if (i != slot && E.pl[i].present && E.pl[i].rejoin) {
        if (now - p->rj_ack_at > 100000ull) { p->rj_ack_at = now; send_rejoin_ack(p, nonce, 2, 0); }
        return;
    }
    if (p->rj_nonce != nonce) {
        if (E.rs.waiting) return;
        p->rj_nonce = nonce;
        rel_reset(p);
        p->rejoin = true;
        mp5net_log("mp5net: console %d asks to rejoin at the next turn boundary", slot);
    }
    p->last_rx = now;
    E.rs.pending = true; E.rs.rj_pending = true;
    if (acting_host() == E.me) {
        if (!p->rj_ann) {
            p->rj_ann = true;
            uint8_t x[5];
            x[0] = (uint8_t)slot; wr32(x + 1, nonce);
            rel_all(R_RJ_ADD, x, 5, (uint8_t)(1u << slot));
        }
        if (now - p->rj_ack_at > 100000ull) { p->rj_ack_at = now; send_rejoin_ack(p, nonce, 0, drop_mask_now()); }
    }
}

/* rejoiner side: the answer of a survivor */
void on_rejoin_ack(Peer* p, int slot, const uint8_t* b, int n, uint64_t now) {
    (void)p;
    if (E.state != MP5NET_REJOINING || n < HDR + 6 || rd32(b + HDR) != E.rj.nonce) return;
    uint8_t code = b[HDR + 4], dmask = b[HDR + 5];
    if (code == 1) {
        if (!is_console(slot) || slot == E.me || !E.pl[slot].present || E.pl[slot].gone) return;
        if (E.rj.acked) return; /* the acting host said yes: one console's no does not count */
        E.rj.last_any = now;
        if (!E.refused_at) { E.refused_at = now; mp5net_log("mp5net: console %d refused the rejoin: the party is over", slot); }
        return; /* rejoin_service: over, unless another console says otherwise within a second */
    }
    if (code == 2) { E.rj.last_any = now; E.refused_at = 0; return; }
    if (code != 0 || !is_console(slot) || slot == E.me || !E.pl[slot].present || E.pl[slot].gone || (dmask >> slot & 1)) return;
    for (int j = 0; j < slot; j++)
        if (j != E.me && E.pl[j].present && !E.pl[j].gone && !(dmask >> j & 1)) return;
    /* two parts of the party may both take us in: the first one it is, as long as it answers */
    if (E.rj.acked && E.rj.host != slot && is_console(E.rj.host) && now - E.pl[E.rj.host].last_rx < 3000000ull) return;
    E.rj.last_any = now;
    E.rj.host = slot;
    if (!E.rj.acked) mp5net_log("mp5net: console %d accepted the rejoin: it happens at the next turn boundary", slot);
    E.rj.acked = true;
    E.rj.dropmask = dmask;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present) { E.pl[i].dropped = (dmask >> i & 1) != 0; E.pl[i].drop_frame = -1; }
}

/* the acting host gives up on a rejoiner that went silent (everybody else follows its R_RJ_CANCEL) */
void rejoin_watch(uint64_t now) {
    if (!lockstep_on() || acting_host() != E.me) return;
    for (int x = 0; x < MAXP; x++) {
        Peer& p = E.pl[x];
        if (x == E.me || !p.present || !p.rejoin) continue;
        if (p.last_rx && now - p.last_rx > 10000000ull) {
            rejoin_cancel(x, "it went silent");
            uint8_t xb = (uint8_t)x;
            rel_all(R_RJ_CANCEL, &xb, 1, (uint8_t)(1u << x));
        }
    }
}

void on_rel(Peer* p, int slot, const uint8_t* b, int n, uint64_t now) {
    if (n < HDR + 4) return;
    uint16_t seq = rd16(b + HDR);
    uint8_t type = b[HDR + 2], len = b[HDR + 3];
    if (len > RELMAX || n < HDR + 4 + len) return;
    p->ack_dirty = true;
    if (seq != p->rx_expect) return;
    p->rx_expect++;
    const uint8_t* d = b + HDR + 4;
    switch (type) {
    case R_ACK: break;
    case R_WELCOME:
        if (!E.host && slot == 0 && E.state == MP5NET_JOINING && len >= 4 + MP5NET_NAME_MAX) {
            int me = d[0];
            if (me < 1 || me >= MAXP) break;
            E.me = me;
            E.max_consoles = (d[1] >= 2 && d[1] <= MAXP) ? (int)d[1] : (int)MAXP;
            E.pl[0].nseats = d[3] >= 1 && d[3] <= SEATS ? d[3] : 1;
            mp5_text_clean(E.pl[0].name, MP5NET_NAME_MAX, d + 4, MP5NET_NAME_MAX);
            E.pl[0].present = true;
            E.pl[E.me].present = true;
            E.pl[E.me].nseats = E.my_seats;
            memcpy(E.pl[E.me].name, E.my_name, MP5NET_NAME_MAX);
            mp5net_log("mp5net: joined the room as console %d", E.me);
            set_state(MP5NET_LOBBY);
        }
        break;
    case R_ROSTER:
        if (!E.host && slot == E.hslot) roster_get(d, len);
        break;
    case R_START:
        /* M5-3: only once the welcome gave this console its slot (E.me >= 1): a START in JOINING with no welcome left E.me = -1 and mp5net_begin indexed E.pl[-1] */
        if (!E.host && slot == E.hslot && E.me >= 1 && (E.state == MP5NET_LOBBY || E.state == MP5NET_JOINING)) on_start_msg(d, len);
        break;
    case R_BLOCK:
        if (!E.host && slot == E.hslot && E.state == MP5NET_LOBBY) on_block_msg(d, len);
        break;
    case R_BEGIN:
        if (is_console(slot) && len >= 1) E.pl[slot].begin_round = d[0];
        break;
    case R_BYE: {
        int reason = len >= 1 ? (int)d[0] : (int)MP5NET_END_LEFT;
        if (reason == MP5NET_END_DESYNC) { /* the acting host ends the party for everybody; any other console only for itself */
            bool others = false;
            for (int i = 0; i < MAXP; i++) if (i != E.me && i != slot && alive(i) && !E.pl[i].leaving) others = true;
            if (!lockstep_on() || !E.rs.enabled || slot == acting_host() || !others) { end_session(MP5NET_END_DESYNC); break; }
        }
        if (reason == MP5NET_END_FINISHED && lockstep_on()) { p->finished = true; mp5net_log("mp5net: console %d finished", slot); break; }
        p->gone = true;
        event(MP5NET_EV_PEER_LEFT, slot);
        if (E.state == MP5NET_READY) lost_before_begin(slot);
        else if (E.state == MP5NET_LOBBY || E.state == MP5NET_HOSTING) {
            if (E.host) { p->present = false; E.nconsoles--; broadcast_roster(); }
            else if (slot == E.hslot) lobby_host_lost(slot, reason == MP5NET_END_TIMEOUT ? MP5NET_END_TIMEOUT : MP5NET_END_HOSTLEFT);
            else p->present = false;
        } else if (lockstep_on()) {
            p->leaving = true; /* the drop agreement starts at once; its seats become CPUs on the agreed frame */
            note_acting_host();
        }
        break;
    }
    case R_RS_REQ:
        if (E.state == MP5NET_REJOINING) E.rj.last_any = now;
        if (E.rs.enabled && lockstep_on()) { E.rs.pending = true; E.rs.mute = true; E.rs.announced = true; }
        break;
    case R_RJ_ADD:
        if (E.rs.enabled && lockstep_on() && len >= 1 && slot == acting_host() && d[0] < MAXP && d[0] != E.me && E.pl[d[0]].present && E.pl[d[0]].dropped) {
            for (int i = 0; i < MAXP; i++) if (i != d[0] && E.pl[i].rejoin) rejoin_cancel(i, "the acting host took another one first");
            Peer& r = E.pl[d[0]];
            r.rejoin = true; r.rj_ann = true;
            /* The announcement can be here before the request itself.  The channel to it starts again now as well: with the old one still in place its READY was taken
             * for something this console had long had, was acknowledged and lost, and everybody waited at the boundary for a console that had said it. */
            if (len >= 5 && rd32(d + 1) && r.rj_nonce != rd32(d + 1)) { r.rj_nonce = rd32(d + 1); rel_reset(&r); }
            E.rs.pending = true; E.rs.rj_pending = true;
        }
        break;
    case R_RJ_CANCEL:
        if (lockstep_on() && len >= 1 && d[0] < MAXP && d[0] != E.me && slot == acting_host()) rejoin_cancel(d[0], "the host cancelled it");
        break;
    case R_RS_READY:
        if (is_console(slot)) {
            E.rs.ready[slot] = true;
            if (!E.rs.ready_at) E.rs.ready_at = now;
            if (len >= 1 && d[0] == 1) E.rs.skip |= (uint8_t)(1u << slot); else E.rs.skip &= (uint8_t)~(1u << slot);
            if (E.state == MP5NET_REJOINING) E.rj.last_any = now;
        }
        break;
    case R_RS_ACK:
        if (is_console(slot)) {
            E.rs.ack[slot] = true;
            if (E.state == MP5NET_REJOINING) E.rj.last_any = now;
        }
        break;
    case R_RS_BLOB:
        if (E.rs.waiting && slot == rs_source() && slot != E.me && len >= 3 && !E.rs.blob_ok) {
            int off = rd16(d);
            if (off == E.rs.blob_got && off + (len - 2) <= RS_BLOB_MAX) { memcpy(E.rs.blob + off, d + 2, (size_t)(len - 2)); E.rs.blob_got += len - 2; }
            if (E.state == MP5NET_REJOINING) E.rj.last_any = now;
        }
        break;
    case R_RS_END:
        if (E.rs.waiting && slot == rs_source() && slot != E.me && len >= 2 + 32 + 4 + 3) {
            E.rs.blob_len = rd16(d);
            memcpy(E.rs.sha, d + 2, 32);
            E.rs.seed = rd32(d + 34);
            E.rs.end_epoch = d[38]; E.rs.end_drop = d[39]; E.rs.end_rj = d[40];
            E.rs.have_end = true;
            if (E.state == MP5NET_REJOINING) E.rj.last_any = now;
        }
        break;
    case R_KICK:
        if (!E.host && slot == E.hslot) end_session(MP5NET_END_KICKED);
        break;
    case R_DROP_QUERY: on_drop_query(slot, d, len); break;
    case R_DROP_HAVE: on_drop_have(slot, d, len); break;
    case R_DROP: on_drop(slot, d, len); break;
    default:
        if (type >= R_APP && type < R_RJ_ADD && E.app_n < 16) {
            Engine::App& a = E.app[E.app_n++];
            a.type = type; a.len = len; a.from = (uint8_t)slot;
            memcpy(a.data, d, len);
        }
        break;
    }
    (void)now;
}

void on_beacon(const HdnetAddr& from, const uint8_t* b, int n, uint64_t now) {
    if (!E.lan_on || n < HDR + 4 + MP5NET_NAME_MAX + 4) return;
    if (b[2] != MP5NET_PROTO || rd32(b + HDR) != kBeaconMagic) return; /* not a Mario Party 5 host (Melee HD beacons are ignored) */
    Engine::Lan* slot = NULL;
    for (int i = 0; i < 8; i++)
        if (E.lan[i].used && E.lan[i].e.addr.ip == from.ip && E.lan[i].e.addr.port == from.port) slot = &E.lan[i];
    if (!slot) for (int i = 0; i < 8; i++) if (!E.lan[i].used) { slot = &E.lan[i]; break; }
    if (!slot) return;
    const uint8_t* q = b + HDR + 4;
    slot->used = true;
    slot->at = now;
    slot->e.addr = from;
    mp5_text_clean(slot->e.name, MP5NET_NAME_MAX, q, MP5NET_NAME_MAX);
    slot->e.consoles = q[MP5NET_NAME_MAX];
    slot->e.max_consoles = q[MP5NET_NAME_MAX + 1];
    slot->e.seats_used = q[MP5NET_NAME_MAX + 2];
    slot->e.in_session = q[MP5NET_NAME_MAX + 3];
}

/* Is the datagram from `from` really console p's?  The slot number in the header is only a claim.
 *   keyed transport (same Wi-Fi, Nearby)   the key it was made with is the one this console joined with; the address does not matter (a new one is taken over)
 *   internet room                          the address is the member's virtual one and proven by the path: it must be p's
 *   neither (tests)                        the first address, or a new one that is nobody else's */
bool sender_ok(Peer* p, int slot, const HdnetAddr& from, uint64_t now) {
    bool ok;
    if (keyed()) {
        uint8_t id[IDL];
        ok = p->has_id && E.tx->peer_id(from, id) && !memcmp(id, p->id, IDL);
    } else if (E.tx->authenticated()) {
        ok = p->addr.ip != 0 && p->addr.ip == from.ip;
    } else {
        Peer* owner = peer_by_addr(from);
        ok = p->addr.ip == from.ip && p->addr.port == from.port;
        if (!ok) ok = !(E.cfg.transport == HDNET_TX_VLINK && p->addr.ip != 0 && p->addr.ip != from.ip) && !(owner && owner != p);
    }
    if (!ok && now - E.last_stranger_log > 5000000ull) {
        E.last_stranger_log = now;
        mp5net_log("mp5net: a datagram that claims to be console %d is not from it: ignored", slot);
    }
    return ok;
}

void handle_datagram(const HdnetAddr& from, const uint8_t* b, int n, uint64_t now) {
    if (n < HDR || b[0] != 'M' || b[1] != 'H') return;
    E.st.bytes_rx += (uint64_t)n;
    uint8_t type = b[3];
    if (type == P_BEACON) { on_beacon(from, b, n, now); return; }
    if (type == P_JOIN) { on_join(from, b, n, now); return; }
    uint32_t sess = rd32(b + 4);
    if (type == P_REJECT) {
        if (E.state == MP5NET_JOINING && from.ip == E.host_addr.ip && from.port == E.host_addr.port && n >= HDR + 2 + MP5NET_VERSION_MAX + 8) {
            int why = b[HDR], sub = b[HDR + 1];
            char hv[MP5NET_VERSION_MAX];
            mp5_text_clean(hv, sizeof hv, b + HDR + 2, MP5NET_VERSION_MAX);
            if (why == MP5NET_END_INCOMPATIBLE) {
                if (sub == SUB_DISC)
                    snprintf(E.end_text, sizeof E.end_text, "The host's game disc is a different version or region than this console's. Both need the same Mario Party 5 (USA) disc.");
                else if (sub == SUB_BUILD && strcmp(hv, E.cfg.version) != 0)
                    snprintf(E.end_text, sizeof E.end_text, "This console has Mario Party 5 port %s, the host has %s. Update both to the same version.", E.cfg.version, hv);
                else if (sub == SUB_BUILD)
                    snprintf(E.end_text, sizeof E.end_text, "This console and the host run different builds of Mario Party 5 port %s. Install the same version on both.", hv);
                else
                    snprintf(E.end_text, sizeof E.end_text, "The host uses a different network protocol (port %s). Update both to the same version.", hv);
                E.end_reason = MP5NET_END_INCOMPATIBLE;
                mp5net_log("mp5net: refused: %s", E.end_text);
                set_state(MP5NET_ENDED);
            } else end_session(why);
        }
        return;
    }
    if (rd32(b + 8) != E.cfg.fingerprint || b[2] != MP5NET_PROTO) return;
    uint8_t fromb = b[12];
    Peer* p = NULL;
    int slot = -1;
    if (E.state == MP5NET_JOINING) {
        if (fromb == 0 && from.ip == E.host_addr.ip && from.port == E.host_addr.port && sess != 0) {
            E.session = sess;
            p = &E.pl[0];
            if (keyed()) { p->has_id = E.tx->peer_id(from, p->id); if (!p->has_id) return; } /* the host is whoever answered there: from now on only this key */
            slot = 0;
        } else return;
    } else {
        if (sess != E.session) return;
        if (fromb < MAXP && fromb != E.me) { slot = fromb; p = &E.pl[fromb]; }
        if (!p || !p->present) return;
        if (!sender_ok(p, slot, from, now)) return;
        if (p->addr.ip != from.ip || p->addr.port != from.port) {
            mp5net_log("mp5net: console %d moved to a new address", slot);
            p->addr = from;
        }
    }
    if (type == P_REJOINREQ) {
        uint64_t prev_rx = p->last_rx;
        note_link(p, b, now);
        p->last_rx = prev_rx;
        on_rejoin_req(p, slot, b, n, now);
        return;
    }
    note_link(p, b, now);
    if (type == P_REJOINACK) { on_rejoin_ack(p, slot, b, n, now); return; }
    if (type == P_DROPPED) {
        if (n >= HDR + 1 && lockstep_on() && (b[HDR] >> E.me & 1)) { if (!p->told_at) p->told_at = now; p->told_away = n >= HDR + 2 ? b[HDR + 1] : 0; } /* told_service: one console alone cannot decide that */
        if (lockstep_on() && p->dropped && !p->rejoin && now - p->last_dropnote > 1000000ull) { p->last_dropnote = now; send_dropped_note(p, dropped_now()); }   /* it knocks: say how it is here */
        return;
    }
    if (p->dropped && !p->rejoin) { /* a console we dropped is still talking: tell it (rate limited) */
        if (now - p->last_dropnote > 1000000ull) {
            p->last_dropnote = now;
            send_dropped_note(p, dropped_now());
        }
        return;
    }
    uint16_t rack = rd16(b + 14);
    if (p->qn) rel_acked(p, rack);
    if (p->reconnecting && !p->frozen) {
        p->reconnecting = false;
        event(MP5NET_EV_RECONNECTED, slot);
        if (E.state == MP5NET_RECONNECTING) {
            bool still = false;
            for (int i = 0; i < MAXP; i++) if (E.pl[i].reconnecting) still = true;
            if (!still) set_state(MP5NET_RUNNING);
        }
    }
    switch (type) {
    case P_INPUT:
        if (E.state == MP5NET_REJOINING || p->rejoin) break; /* not in the lockstep (yet): its frames mean nothing */
        if (b[13] != E.rs.epoch) break; /* an older (or newer, not yet committed) resync epoch: its frame numbers mean something else */
        if (!p->frozen) on_input(p, slot, b, n, now);
        break;
    case P_FWD: if (b[13] == E.rs.epoch && E.state != MP5NET_REJOINING) on_fwd(b, n); break;
    case P_FWDREQ: if (b[13] == E.rs.epoch && E.state != MP5NET_REJOINING) on_fwdreq(p, b, n); break;
    case P_REL: on_rel(p, slot, b, n, now); break;
    case P_PING: break;
    default: break;
    }
}

/* ---- pump ------------------------------------------------------------------------------------------------------------------- */
void send_beacon(uint64_t now) {
    if (!E.host || E.state != MP5NET_HOSTING || now - E.last_beacon < 1000000) return;
    E.last_beacon = now;
    uint8_t b[HDR + 4 + MP5NET_NAME_MAX + 4];
    int n = put_hdr(b, P_BEACON, NULL);
    wr32(b + n, kBeaconMagic); n += 4;
    memcpy(b + n, E.my_name, MP5NET_NAME_MAX); n += MP5NET_NAME_MAX;
    b[n++] = (uint8_t)E.nconsoles; b[n++] = (uint8_t)E.max_consoles; b[n++] = (uint8_t)seats_used(); b[n++] = 0;
    if (E.tx) E.tx->broadcast(b, (size_t)n);
}

/* START + the session block to every console (host_start; a host that took over after START repeats it) */
void send_start_all() {
    uint8_t s[RELMAX];
    int k = 0;
    wr32(s, E.seed); k = 4;
    s[k++] = E.round;
    wr32(s + k, (uint32_t)E.epoch); wr32(s + k + 4, (uint32_t)(E.epoch >> 32)); k += 8;
    k += roster_put(s + k);
    wr16(s + k, (uint16_t)E.block_len); k += 2;
    memcpy(s + k, E.block_sha, 32); k += 32;
    rel_all(R_START, s, k);
    for (int off = 0; off < E.block_len; off += BLOCKCHUNK) {
        int l = E.block_len - off < BLOCKCHUNK ? E.block_len - off : BLOCKCHUNK;
        uint8_t c[2 + BLOCKCHUNK];
        wr16(c, (uint16_t)off);
        memcpy(c + 2, E.block + off, (size_t)l);
        rel_all(R_BLOCK, c, 2 + l);
    }
}

void resend_start_to_lobby_peers() {
    E.start_resend_until = now_us() + 40000000ull;
    E.start_resend_at = 0;
}

/* ---- a console lost before the party began (host migration in the lobby, drop at the begin barrier) ----------------------------------------- */
/* LOBBY / HOSTING: the lobby host is gone.  The lowest console still present becomes the host (every guest picks the same one from the same roster; guests
 * already hold each other's addresses).  New joiners can no longer reach the room (the engine only accepts joins at slot 0), the people in it play on. */
void lobby_host_lost(int gone, int reason) {
    Peer& g = E.pl[gone];
    if (!g.present) return;
    g.present = false; g.gone = true;
    if (E.nconsoles > 0) E.nconsoles--;
    event(MP5NET_EV_PEER_LEFT, gone);
    int nh = -1, others = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present && !E.pl[i].gone) { if (nh < 0) nh = i; if (i != E.me) others++; }
    if (nh < 0 || others == 0) { end_session(reason == MP5NET_END_TIMEOUT ? MP5NET_END_TIMEOUT : MP5NET_END_HOSTLEFT); return; }
    E.hslot = nh;
    mp5net_log("mp5net: the host (console %d) left the lobby: console %d hosts now", gone, nh);
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) E.pl[i].last_rx = now_us();
    event(MP5NET_EV_HOST_CHANGED, nh);
    if (nh == E.me) {
        E.host = true;
        if (E.state == MP5NET_LOBBY) set_state(MP5NET_HOSTING);
        broadcast_roster();
    }
}

/* READY (START received, begin barrier pending or about to start): a console is gone before frame 0.  Every survivor treats it as dropped at frame -1: its seats
 * are CPUs from the first frame, the barrier no longer waits for it.  (Everybody sees the same silence / BYE; a digest mismatch catches the rare split view.) */
void lost_before_begin(int slot) {
    Peer& g = E.pl[slot];
    if (!g.present || g.dropped || slot == E.me) return;
    g.dropped = true; g.frozen = true; g.drop_frame = -1; g.gone = true; g.reconnecting = false;
    E.drop_log[slot] = -1;
    E.st.drops++;
    mp5net_log("mp5net: console %d left before the party began; its seats are CPUs from the first frame", slot);
    event(MP5NET_EV_PEER_DROPPED, slot);
    int others = 0, nh = -1;
    for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && !E.pl[i].dropped) others++;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present && !E.pl[i].dropped) { nh = i; break; }
    if (slot == E.hslot && nh >= 0) {
        E.hslot = nh;
        event(MP5NET_EV_HOST_CHANGED, nh);
        mp5net_log("mp5net: console %d is the host now", nh);
        if (nh == E.me) { E.host = true; resend_start_to_lobby_peers(); }
    }
    if (others == 0) end_session(MP5NET_END_LEFT);
}

/* rejoiner: ask every console of the party (the acting host answers) until the boundary; every 100 ms before the answer, 500 ms after */
void rejoin_service(uint64_t now) {
    if (E.refused_at && !E.rj.acked && now - E.refused_at > 1000000ull) { end_session(MP5NET_END_REJOIN_REFUSED, false); return; }
    if (now - E.rj.last_req < (E.rj.acked ? 500000ull : 100000ull)) return;
    E.rj.last_req = now;
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        if (i == E.me || !p.present) continue;
        uint8_t b[HDR + 4];
        int n = put_hdr(b, P_REJOINREQ, &p);
        wr32(b + n, E.rj.nonce); n += 4;
        tx_to(&p, b, n);
    }
}

void service_peers(uint64_t now) {
    for (int slot = 0; slot < MAXP; slot++) {
        Peer* p = &E.pl[slot];
        if (slot == E.me || !p->present || (p->dropped && !p->rejoin)) continue;
        rel_flush(p, now);
        bool idle = now - p->last_tx > 250000;
        if (p->ack_dirty || idle) {
            if (E.state == MP5NET_RUNNING || E.state == MP5NET_RECONNECTING || E.state == MP5NET_READY || E.state == MP5NET_LOBBY ||
                E.state == MP5NET_HOSTING || E.state == MP5NET_REJOINING) {
                send_simple(p, P_PING);
                p->last_ping = now;
            }
        }
        if (E.state == MP5NET_READY) {
            if (now > p->last_rx && now - p->last_rx > 12000000ull && p->last_rx) lost_before_begin(slot);
        } else if (E.state == MP5NET_LOBBY || E.state == MP5NET_HOSTING) {
            if (now > p->last_rx && now - p->last_rx > 12000000ull && p->last_rx) {
                if (E.host && slot != E.me) {
                    mp5net_log("mp5net: lobby console %d timed out", slot);
                    p->present = false; E.nconsoles--;
                    event(MP5NET_EV_PEER_LEFT, slot);
                    broadcast_roster();
                } else if (!E.host && slot == E.hslot) lobby_host_lost(slot, MP5NET_END_TIMEOUT);
            }
        }
    }
}

void service(uint64_t now) {
    if (E.state == MP5NET_JOINING) {
        if (now - E.join_started > 10000000ull) { end_session(MP5NET_END_TIMEOUT); return; }
        if (now - E.pl[0].join_sent > 250000) {
            E.pl[0].join_sent = now;
            uint8_t b[HDR + 2 + MP5NET_NAME_MAX + MP5NET_VERSION_MAX + 4];
            int n = put_hdr(b, P_JOIN, NULL);
            b[n++] = (uint8_t)(E.want_slot >= 0 ? ((E.want_slot + 1) << 4) : 0);
            b[n++] = (uint8_t)E.my_seats;
            memcpy(b + n, E.my_name, MP5NET_NAME_MAX); n += MP5NET_NAME_MAX;
            memset(b + n, 0, MP5NET_VERSION_MAX);
            snprintf((char*)b + n, MP5NET_VERSION_MAX, "%s", E.cfg.version);
            n += MP5NET_VERSION_MAX;
            wr32(b + n, E.cfg.disc_id); n += 4;
            if (E.tx) E.tx->send(E.host_addr, b, (size_t)n);
        }
        return;
    }
    if (E.state == MP5NET_IDLE || E.state == MP5NET_ENDED) return;
    send_beacon(now);
    if (E.state == MP5NET_REJOINING) rejoin_service(now);
    else rejoin_watch(now);
    if (E.state == MP5NET_READY && E.host && E.start_resend_until && now < E.start_resend_until && now - E.start_resend_at > 1000000ull) {
        E.start_resend_at = now;
        send_start_all();
    }
    service_peers(now);
    drop_service(now);
    alone_service(now);
    fwd_service(now);
}

static volatile int s_slept;   /* set by mp5net_note_sleep from any thread; consumed here on the thread that drives the engine */

void pump() {
    if (!E.tx) return;
    if (__atomic_exchange_n(&s_slept, 0, __ATOMIC_ACQ_REL)) {
        /* A sleep ends a lobby or a session (mp-design.md 4): the sockets died with the radio, the peers have been waiting on our inputs since the suspend and
         * may already be dropping our seats.  Tell them now (best effort) and end with a clear sentence; the save is untouched, rejoin is not in v1. */
        if (alone()) end_session(MP5NET_END_LEFT, false);   /* nobody to tell: the player goes on with CPUs, without a network */
        else if (E.state != MP5NET_IDLE && E.state != MP5NET_ENDED) {
            mp5net_log("mp5net: console slept in state %d: leaving", (int)E.state);
            send_bye_burst(MP5NET_END_LEFT);
            end_session(MP5NET_END_SLEEP, false);
        }
        return;
    }
    E.tx->admit_new(!lockstep_on()); /* every pair of a party has met before it begins */
    E.tx->service();
    HdnetAddr from;
    uint64_t now = now_us();
    for (int i = 0; i < 96; i++) {
        int n = E.tx->recv(&from, E.buf, sizeof E.buf);
        if (n < 0) {
            if (alone()) end_session(MP5NET_END_LEFT, false);
            else if (E.state == MP5NET_RUNNING || E.state == MP5NET_RECONNECTING || E.state == MP5NET_READY) {
                mp5net_log("mp5net: underlying transport link lost; ending session immediately");
                end_session(MP5NET_END_TIMEOUT, false);
            }
            break;
        }
        if (n == 0) break;
        handle_datagram(from, E.buf, n, now);
    }
    service(now_us());
}

/* ---- input send ------------------------------------------------------------------------------------------------------------- */
void send_inputs_to(Peer* p) {
    int32_t first = p->acked + 1;
    if (first < 0) first = 0;
    if (first > E.written) first = E.written;
    if (E.written < 0) return;
    int count = E.written - first + 1;
    int per = (MAXPKT - HDR - 10 - 12) / (E.my_seats * PADSZ);
    if (count > WINDOW) count = WINDOW;
    if (count > per) count = per;
    if (count < 1) return;
    uint8_t b[MAXPKT + 64];
    int n = put_hdr(b, P_INPUT, p);
    wr32(b + n, (uint32_t)(E.frame < 0 ? 0 : E.frame)); n += 4;
    wr32(b + n, (uint32_t)first); n += 4;
    b[n++] = (uint8_t)count;
    b[n++] = (uint8_t)E.my_seats;
    const Mp5Pad(*ring)[SEATS] = E.pl[E.me].ring;
    for (int i = 0; i < count; i++)
        for (int s = 0; s < E.my_seats; s++) { pad_put(b + n, ring[(first + i) & (RING - 1)][s]); n += PADSZ; }
    wr32(b + n, (uint32_t)p->have); n += 4;
    wr32(b + n, (uint32_t)E.last_ck_frame); n += 4;
    wr32(b + n, E.last_ck); n += 4;
    if (p->tx_hi >= first) E.st.resent += (uint32_t)((p->tx_hi < first + count - 1 ? p->tx_hi : first + count - 1) - first + 1);
    if (first + count - 1 > p->tx_hi) p->tx_hi = first + count - 1;
    tx_to(p, b, n);
}

void send_inputs() {
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && !E.pl[i].dropped && !E.pl[i].leaving) send_inputs_to(&E.pl[i]);
}

/* ---- lockstep ----------------------------------------------------------------------------------------------------------------- */
bool avail(Peer* p, int32_t f) { return f <= p->have || (p->dropped && f > p->drop_frame); }

bool stall_ui(uint64_t t0, uint64_t now) {
    int ms = (int)((now - t0) / 1000);
    E.stalled_ms_cur = ms;
    if (ms >= 40 && now - E.stall_cb_at > 16000 && E.cb.on_stall && !E.in_stall_cb) {
        E.stall_cb_at = now;
        E.in_stall_cb = true;
        E.cb.on_stall(ms, E.cb.ud);
        E.in_stall_cb = false;
        return true;
    }
    return false;
}

/* nobody but console x is left in the party with this one */
bool last_with_us(int x) {
    for (int i = 0; i < MAXP; i++) if (i != E.me && i != x && alive(i) && !E.pl[i].leaving) return false;
    return true;
}

/* Wait (bounded) until every input of frame f is here. False: the session ended while waiting. */
bool wait_frame(int32_t f) {
    uint64_t t0 = now_us();
    uint64_t last_send = 0;
    bool waited = false;
    uint64_t limit = ((uint64_t)E.drop_ms + 20000ull) * 1000ull;
    for (;;) {
        pump();
        if (E.state == MP5NET_ENDED) return false;
        int missing = -1;
        for (int i = 0; i < MAXP; i++)
            if (i != E.me && E.pl[i].present && !avail(&E.pl[i], f)) { missing = i; break; }
        if (missing < 0) break;
        uint64_t now = now_us();
        if (!waited) { waited = true; E.st.stalls++; }
        if (now - last_send > 8000) {
            last_send = now;
            send_inputs();
        }
        Peer* mp = &E.pl[missing];
        if (mp->finished && now - t0 > 1500000ull) { /* it ended its session cleanly: the party is over there */
            if (last_with_us(missing)) { end_session(MP5NET_END_FINISHED, false); return false; }
            mp->finished = false; mp->leaving = true; /* but not for the others: then it is a console that left */
        }
        if (now - t0 > (uint64_t)E.drop_ms * 1000ull + 10000000ull && !mp->leaving && !mp->dropped && (!last_with_us(missing) || (E.rs.enabled && E.me < missing))) {
            /* it talks but its pads do not come, long after any silence would have been settled: the party does not end for it (of two consoles the one with the
             * lower number goes on; the other one hears that it is out and can rejoin) */
            mp5net_log("mp5net: console %d answers but holds everybody up at frame %d: it is out", missing, f);
            mp->leaving = true;
        }
        uint64_t silent = now - (mp->last_rx ? mp->last_rx : t0);
        if (silent > 1500000ull && !mp->reconnecting && !mp->dropped) {
            mp->reconnecting = true;
            mp5net_log("mp5net: console %d silent for %d ms, waiting (it becomes a CPU after %d ms)", missing, (int)(silent / 1000), E.drop_ms);
            event(MP5NET_EV_RECONNECTING, missing);
            if (E.state == MP5NET_RUNNING) set_state(MP5NET_RECONNECTING);
        }
        if (now - t0 > limit) {
            mp5net_log("mp5net: gave up waiting for console %d at frame %d (%d ms)", missing, f, (int)((now - t0) / 1000));
            /* it is still there, only not where we are (out of sync, it waits at its turn boundary): this console goes, without a goodbye, and may rejoin there */
            if (E.rs.enabled && last_with_us(missing) && missing < E.me && !seems_gone(missing, now)) end_session(MP5NET_END_DROPPED, false);
            else end_session(MP5NET_END_TIMEOUT, true);
            return false;
        }
        stall_ui(t0, now);
        hdnet_sleep_us(400);
    }
    if (waited) {
        uint64_t now = now_us();
        uint32_t ms = (uint32_t)((now - t0) / 1000);
        E.st.stall_ms += ms;
        if (ms > E.st.max_stall_ms) E.st.max_stall_ms = ms;
        if (ms > 500) E.last_stall_end = now;
    }
    return true;
}

bool pads_idle(const Mp5Pad* p, int n) {
    for (int i = 0; i < n; i++)
        if (p[i].button || p[i].sx || p[i].sy || p[i].cx || p[i].cy || p[i].lt || p[i].rt) return false;
    return true;
}

void adapt_delay(const Mp5Pad* cur) {
    int want;
    int s = E.cfg.delay;
    if (s > 0) want = setting_to_delay(s);
    else want = auto_delay();
    if (want > E.delay) {
        E.delay = want;
        E.delay_stable = 0;
        mp5net_log("mp5net: input delay up to %d (rtt %.0f ms, jitter %.1f ms)", E.delay, worst_rtt(), worst_jit());
        event(MP5NET_EV_DELAY, E.delay);
        if (E.delay_hist_n < 8) E.delay_hist[E.delay_hist_n++] = (E.frame << 4) | E.delay;
    } else if (want < E.delay) {
        if (++E.delay_stable >= (s > 0 ? 1 : 300) && pads_idle(cur, E.my_seats)) {
            E.delay--;
            E.delay_stable = 0;
            mp5net_log("mp5net: input delay down to %d", E.delay);
            event(MP5NET_EV_DELAY, E.delay);
            if (E.delay_hist_n < 8) E.delay_hist[E.delay_hist_n++] = (E.frame << 4) | E.delay;
        }
    } else E.delay_stable = 0;
}

void reset_peer(Peer* p) { new (p) Peer(); }

void reset_session() {
    for (int i = 0; i < MAXP; i++) reset_peer(&E.pl[i]);
    E.me = -1; E.host = false; E.hslot = 0; E.nconsoles = 0; E.seed = 0; E.epoch = 0; E.session = 0; E.end_reason = 0; E.end_text[0] = 0;
    E.start_resend_until = 0; E.start_resend_at = 0;
    E.app_n = 0;
    { bool en = E.rs.enabled; E.rs = Resync(); E.rs.enabled = en; }
    E.rj = Rejoin();
    memset(E.kicked, 0, sizeof E.kicked); E.kicked_n = 0;
    E.block_len = E.block_got = 0; E.block_ok = false;
    for (int k = 0; k < SEATS; k++) E.seat_console[k] = -1;
    stream_reset();
    memset(&E.st, 0, sizeof E.st);
    E.delay_hist_n = 0;
    E.delay = 3;
    E.delay_stable = 0;
    E.stall_cb_at = 0; E.last_stall_end = 0;
}

uint32_t random_session() {
    uint32_t v = 0;
    if (NpNet::SystemRandom(0, &v, sizeof v) && v != 0) return v;
    uint64_t t = now_us();
    v = (uint32_t)(t ^ (t >> 32) ^ ((uintptr_t)&E >> 4) * 2654435761u);
    v ^= v << 13; v ^= v >> 17; v ^= v << 5;
    return v ? v : 1;
}

void hex8(char* o, uint32_t v) { static const char h[] = "0123456789abcdef"; for (int i = 7; i >= 0; i--) { o[i] = h[v & 15]; v >>= 4; } o[8] = 0; }

} // namespace

/* ======================================================================================================================== */
extern "C" {

int mp5net_init(const Mp5netConfig* cfg, const Mp5netCallbacks* cb) {
    if (E.up) mp5net_shutdown();
    E.cfg = *cfg;
    if (cb) E.cb = *cb; else memset(&E.cb, 0, sizeof E.cb);
    if (!mp5_text_clean_str(E.my_name, sizeof E.my_name, cfg->name)) mp5_text_clean_str(E.my_name, sizeof E.my_name, "Player");
    E.cfg.version[MP5NET_VERSION_MAX - 1] = 0;
    E.port = cfg->port ? cfg->port : (uint16_t)MP5NET_PORT;
    E.tx = cfg->transport == HDNET_TX_VLINK ? hdnet_tx_vlink_create() : hdnet_tx_udp_create();
    if (!E.tx) return -2;
    if (!cfg->no_auth && !E.tx->authenticated() && !MP5_TEST_ENV("MP5NET_NOAUTH")) E.tx = hdnet_tx_auth_wrap(E.tx);
    E.tx->set_fingerprint(cfg->fingerprint);
    if (!E.tx->open(E.port)) { delete E.tx; E.tx = NULL; return -1; }
    E.port = E.tx->local_port();
    E.max_consoles = cfg->max_consoles >= 2 && cfg->max_consoles <= MAXP ? cfg->max_consoles : 2;
    E.my_seats = cfg->local_seats >= 1 && cfg->local_seats <= SEATS ? cfg->local_seats : 1;
    E.drop_ms = cfg->drop_ms > 0 ? cfg->drop_ms : 20000;
    reset_session();
#ifdef MP5NET_TESTHOOKS
    if (const char* dv = getenv("MP5NET_TEST_DEAF")) { int a = -1, b = 0; if (sscanf(dv, "%d:%d", &a, &b) == 2) { E.deaf_slot = a; E.deaf_from = b; } }
#endif
    E.state = MP5NET_IDLE;
    E.up = true;
    mp5net_log("mp5net: up on %s port %u as '%s' (%d seat%s, fingerprint %08x, version %s)", E.tx->name(), E.port, E.my_name, E.my_seats,
               E.my_seats == 1 ? "" : "s", cfg->fingerprint, E.cfg.version);
    return 0;
}

void mp5net_shutdown(void) {
    if (!E.up) return;
    if (E.state != MP5NET_IDLE && E.state != MP5NET_ENDED) mp5net_leave();
    if (E.tx) { E.tx->close(); delete E.tx; E.tx = NULL; }
    E.up = false;
}

void mp5net_poll(void) {
    if (!E.up) return;
    pump();
}

void mp5net_set_passcode(const char* code) { hdnet_set_passcode(code); }

int mp5net_host(void) {
    if (!E.up) return -1;
    reset_session();
    E.host = true; E.me = 0;
    E.tx->room(true);
    E.session = random_session();
    E.state = MP5NET_HOSTING;
    Peer& h = E.pl[0];
    h.present = true;
    h.nseats = E.my_seats;
    snprintf(h.name, MP5NET_NAME_MAX, "%s", E.my_name);
    h.addr.ip = 0; h.addr.port = E.port;
    E.nconsoles = 1;
    event(MP5NET_EV_STATE, (int)E.state);
    mp5net_log("mp5net: hosting (session %08x, up to %d consoles)", E.session, E.max_consoles);
    return 0;
}

int mp5net_join_slot(const HdnetAddr* host, int want_slot) {
    if (!E.up || !host) return -1;
    reset_session();
    E.want_slot = want_slot >= 1 && want_slot < MAXP ? want_slot : -1;
    E.host = false;
    E.host_addr = *host;
    E.pl[0].addr = *host;
    E.state = MP5NET_JOINING;
    E.join_started = now_us();
    E.tx->room(false);
    E.pl[0].join_sent = 0;
    event(MP5NET_EV_STATE, (int)E.state);
    mp5net_log("mp5net: joining a room"); /* (no address: players post their logs) */
    pump();
    return 0;
}

int mp5net_join(const HdnetAddr* host) { return mp5net_join_slot(host, -1); }

int mp5net_host_start(uint32_t seed, uint64_t epoch, const void* block, int block_len) {
    if (!E.up || !E.host || E.state != MP5NET_HOSTING) return -1;
    if (block_len < 0 || block_len > MP5NET_BLOCK_MAX || (block_len > 0 && !block)) return -3;
    int n = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) n++;
    if (n < 2) return -2;
    E.nconsoles = n;
    E.seed = seed;
    E.epoch = epoch;
    stream_reset();
    compute_seats();
    E.round++;
    if (block_len) memcpy(E.block, block, (size_t)block_len);
    E.block_len = block_len; E.block_got = block_len; E.block_ok = true;
    Sha256 sh; sh.init(); sh.update(E.block, (size_t)block_len); sh.final(E.block_sha);
    send_start_all();
    set_state(MP5NET_READY);
    event(MP5NET_EV_START, 0);
    mp5net_log("mp5net: START sent (seed %08x, %d consoles, block %d bytes)", seed, n, block_len);
    pump();
    return 0;
}

int mp5net_begin(void) {
    if (!E.up || E.state != MP5NET_READY) return -1;
    uint64_t t0 = now_us();
    E.delay = E.cfg.delay > 0 ? setting_to_delay(E.cfg.delay) : auto_delay();
    E.delay_stable = 0;
    Mp5Pad neutral;
    memset(&neutral, 0, sizeof neutral);
    Peer& self = E.pl[E.me];
    for (int w = 0; w < E.delay; w++) for (int s = 0; s < SEATS; s++) self.ring[w][s] = neutral;
    E.written = E.delay - 1;
    self.begin_round = E.round;
    uint8_t br = E.round;
    rel_all(R_BEGIN, &br, 1);
    uint64_t last = 0;
    for (;;) {
        pump();
        if (E.state == MP5NET_ENDED) return -2;
        bool all = true;
        for (int i = 0; i < MAXP; i++)
            if (E.pl[i].present && !E.pl[i].gone && E.pl[i].begin_round != E.round) all = false;
        if (all) break;
        uint64_t now = now_us();
        if (now - t0 > 40000000ull) {
            for (int i = 0; i < MAXP; i++)
                if (E.pl[i].present) mp5net_log("mp5net: begin barrier: console %d begin_round=%d queued=%d tx_seq=%u rx_expect=%u last_rx %d ms ago", i,
                    E.pl[i].begin_round, E.pl[i].qn, E.pl[i].tx_seq, E.pl[i].rx_expect, (int)((now - E.pl[i].last_rx) / 1000));
            end_session(MP5NET_END_TIMEOUT, true);
            return -3;
        }
        if (now - last > 8000) { last = now; for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present) rel_flush(&E.pl[i], now); }
        stall_ui(t0, now);
        hdnet_sleep_us(500);
    }
    E.frame = 0;
    E.begin_us = now_us();
    E.last_ck_frame = -1;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) E.pl[i].last_rx = E.begin_us; /* silence is counted from here */
    E.acting_prev = acting_host();
    set_state(MP5NET_RUNNING);
    mp5net_log("mp5net: lockstep begins (delay %d, %d consoles, seed %08x, I am console %d, seats %d-%d)", E.delay, E.nconsoles, E.seed, E.me,
               self.first_seat, self.first_seat + self.nseats - 1);
    return 0;
}

void mp5net_finish(void) {
    if (!E.up || !lockstep_on()) return;
    uint64_t t0 = now_us();
    for (;;) {
        pump();
        if (E.state == MP5NET_ENDED) return;
        bool all = true;
        for (int i = 0; i < MAXP; i++) {
            Peer& p = E.pl[i];
            if (i == E.me || !p.present || p.dropped || p.leaving || p.finished) continue;
            if (p.acked < E.frame - 1 && now_us() - p.last_rx < 1500000ull) all = false;
        }
        if (all || now_us() - t0 > 1500000ull) break;
        send_inputs();
        stall_ui(t0, now_us());
        hdnet_sleep_us(500);
    }
    send_bye_burst(MP5NET_END_FINISHED);
    E.end_reason = MP5NET_END_FINISHED;
    set_end_text(MP5NET_END_FINISHED);
    set_state(MP5NET_ENDED);
}

void mp5net_note_sleep(void) { __atomic_store_n(&s_slept, 1, __ATOMIC_RELEASE); }

void mp5net_leave(void) {
    if (!E.up) return;
    if (E.state == MP5NET_IDLE || E.state == MP5NET_ENDED) return;
    send_bye_burst(MP5NET_END_LEFT);
    end_session(MP5NET_END_CANCELLED, false);
}

void mp5net_kick(int slot) {
    if (!E.up || !E.host || E.state != MP5NET_HOSTING) return;
    if (!is_console(slot) || slot == 0 || !E.pl[slot].present) return;
    Peer* p = &E.pl[slot];
    Engine::Kicked& k = E.kicked[E.kicked_n++ % 16];
    k.used = true; k.has_id = p->has_id; memcpy(k.id, p->id, IDL); k.addr = p->addr;
    rel_send(p, R_KICK, NULL, 0);
    for (int r = 0; r < 3; r++) {   /* nothing is repeated to a console that is out: say it three times now */
        if (p->qn > 0) p->q[p->qn - 1].sent_at = 0;
        rel_flush(p, now_us());
        if (E.tx) E.tx->service();
        if (r < 2) hdnet_sleep_us(2000);
    }
    p->present = false; p->has_id = false;
    E.nconsoles--;
    broadcast_roster();
    event(MP5NET_EV_PEER_LEFT, slot);
}

void mp5net_reset(void) {
    if (!E.up) return;
    reset_session();
    E.state = MP5NET_IDLE;
}

Mp5netState mp5net_state(void) { return E.state; }
int mp5net_end_reason(void) { return E.end_reason; }
const char* mp5net_end_text(void) { return E.end_text; }
int mp5net_my_slot(void) { return E.me; }
int mp5net_console_count(void) {
    int n = 0;
    for (int i = 0; i < MAXP; i++) if (E.pl[i].present) n++;
    return n;
}
int mp5net_acting_host(void) { return acting_host(); }
bool mp5net_is_acting_host(void) { return E.me >= 0 && acting_host() == E.me; }
uint32_t mp5net_seed(void) { return E.seed; }
uint64_t mp5net_epoch(void) { return E.epoch; }
const uint8_t* mp5net_block(int* len) {
    if (len) *len = E.block_ok ? E.block_len : 0;
    return E.block_ok ? E.block : NULL;
}
int32_t mp5net_frame(void) { return lockstep_on() ? E.frame : -1; }
int mp5net_local_seats(void) { return E.my_seats; }
int mp5net_local_first_seat(void) { return E.me >= 0 ? E.pl[E.me].first_seat : -1; }
int mp5net_seat_console(int seat) { return seat >= 0 && seat < SEATS ? E.seat_console[seat] : -1; }
int32_t mp5net_drop_frame(int c) { return is_console(c) && E.pl[c].dropped ? E.pl[c].drop_frame : -1; }

int mp5net_console_info(int slot, Mp5netConsoleInfo* out) {
    memset(out, 0, sizeof *out);
    out->first_seat = -1;
    if (!is_console(slot) || !E.pl[slot].present) return 0;
    Peer* p = &E.pl[slot];
    out->present = 1; out->slot = slot;
    out->connected = (slot == E.me) || (now_us() - p->last_rx < 1000000ull);
    out->dropped = p->dropped; out->leaving = p->leaving;
    out->nseats = p->nseats; out->first_seat = p->first_seat;
    memcpy(out->name, p->name, MP5NET_NAME_MAX);
    out->addr = p->addr;
    out->rtt_ms = p->rtt < 0 ? -1 : (int)(p->rtt + 0.5);
    out->jitter_ms = (int)(p->jit + 0.5);
    out->loss_permille = p->loss_permille;
    out->path_kind = E.tx ? E.tx->path_kind(p->addr) : 0;
    return 1;
}

void mp5net_stats(Mp5netStats* o) {
    Mp5netStats s = E.st;
    s.delay_setting = E.cfg.delay;
    s.delay_frames = E.delay;
    double r = worst_rtt();
    s.rtt_ms = r < 0 ? -1 : (int)(r + 0.5);
    s.jitter_ms = (int)(worst_jit() + 0.5);
    s.loss_permille = worst_loss();
    s.frame = lockstep_on() ? E.frame : -1;
    uint64_t now = now_us();
    int q = 0;
    if (E.state == MP5NET_RECONNECTING) q = 3;
    else if (E.last_stall_end && now - E.last_stall_end < 2000000ull) q = 2;
    else if (s.loss_permille > 20 || s.jitter_ms > 30 || (E.stalled_ms_cur > 100 && now - E.stall_cb_at < 1000000ull)) q = 1;
    s.quality = q;
    s.lead_x100 = (int)(lead_max() * 100.0);
    *o = s;
}

void mp5net_set_delay(int setting) { E.cfg.delay = setting; }

bool mp5net_lockstep(void) { return E.up && lockstep_on(); }

bool mp5net_tick_begin(const Mp5Pad local[4], Mp5Pad out[4], uint8_t seat_state[4]) {
    Mp5Pad neutral;
    memset(&neutral, 0, sizeof neutral);
    for (int i = 0; i < SEATS; i++) { out[i] = neutral; seat_state[i] = MP5NET_SEAT_CPU; }
    if (!mp5net_lockstep()) return false;
    int32_t f = E.frame;
    pump();
    if (E.state == MP5NET_ENDED) return false;
    adapt_delay(local);
    Peer& self = E.pl[E.me];
    for (int32_t w = E.written + 1; w <= f + E.delay; w++) {
        for (int s = 0; s < SEATS; s++) self.ring[w & (RING - 1)][s] = s < E.my_seats ? local[s] : neutral;
        E.written = w;
    }
    send_inputs();
    if (!wait_frame(f)) return false;
    for (int s = 0; s < SEATS; s++) {
        int c = E.seat_console[s];
        if (c < 0) continue;
        Peer& p = E.pl[c];
        int local_idx = s - p.first_seat;
        if (c == E.me || !p.dropped || f <= p.drop_frame) {
            out[s] = p.ring[f & (RING - 1)][local_idx];
            seat_state[s] = MP5NET_SEAT_HUMAN;
        } else {
            seat_state[s] = f == p.drop_frame + 1 ? MP5NET_SEAT_TAKEOVER : MP5NET_SEAT_CPU;
        }
    }
    return true;
}

void mp5net_tick_checksum(int32_t frame, uint32_t ck) {
    int idx = frame & (CKN - 1);
    E.my_ck[idx] = ck; E.my_ckf[idx] = frame;
    E.last_ck_frame = frame; E.last_ck = ck;
    mp5net_ck_log(frame, ck);   /* (before the comparison: the frame that shows a mismatch belongs in the log as well) */
    for (int i = 0; i < MAXP; i++) {
        Peer* p = &E.pl[i];
        if (i == E.me || !p->present || p->dropped || E.rs.mute) continue;
        if (p->ckf[idx] == frame && p->ck[idx] != ck) {
            mp5net_log("mp5net: digest mismatch at frame %d vs console %d (local %08x remote %08x)", frame, i, ck, p->ck[idx]);
            do_desync(frame);
            return;
        }
    }
}

void mp5net_tick_end(void) {
    if (!mp5net_lockstep()) return;
    E.frame++;
}


/* ---- turn-boundary resync (M5-2) -------------------------------------------------------------------------------------------------------- */
void mp5net_resync_enable(bool on) { E.rs.enabled = on; }
bool mp5net_resync_pending(void) { return E.up && E.rs.pending && lockstep_on(); }
bool mp5net_resync_waiting(void) { return E.rs.waiting; }
int mp5net_resync_count(void) { return E.rs.count; }
int mp5net_resync_fails(void) { return E.rs.fails; }
void mp5net_resync_give_up(void) { end_session(MP5NET_END_DESYNC, true); }
void mp5net_resync_request(void) { /* test / game: ask everybody to heal at the next turn boundary even without a digest mismatch (a rejoin) */
    if (!E.up || !E.rs.enabled || !lockstep_on()) return;
    E.rs.pending = true; E.rs.mute = true;
    if (!E.rs.announced) { E.rs.announced = true; rel_all(R_RS_REQ, NULL, 0); }
}

namespace {
uint32_t rs_next_seed() { return (E.seed * 2654435761u) ^ (uint32_t)(E.rs.epoch + 1) * 0x9E3779B9u ^ 0x5253594Eu; }

/* keep the other consoles' lockstep moving while this console waits at the boundary: neutral pads for frames they still need from us */
void rs_ghost_feed() {
    if (E.state == MP5NET_REJOINING) return; /* the rejoiner is not in the lockstep: nothing to feed */
    int32_t want = E.written;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && !E.pl[i].dropped && E.pl[i].rframe + E.delay + 4 > want) want = E.pl[i].rframe + E.delay + 4;
    /* no further than the ring holds of what somebody still has to receive (not from this console's own frame on: it stands still here) */
    int32_t floor = INT32_MAX;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && alive(i) && !E.rs.ready[i] && E.pl[i].acked < floor) floor = E.pl[i].acked;
    if (floor == INT32_MAX || floor < E.frame) floor = E.frame;
    if (want > floor + RING - 32) want = floor + RING - 32;
    Mp5Pad neutral;
    memset(&neutral, 0, sizeof neutral);
    Peer& self = E.pl[E.me];
    for (int32_t w = E.written + 1; w <= want; w++) {
        for (int s = 0; s < SEATS; s++) self.ring[w & (RING - 1)][s] = neutral;
        E.written = w;
    }
    send_inputs();
}

bool rs_part(int i) { /* takes part in the boundary exchange: alive, or a console that is rejoining (a dropped one with E.pl[i].rejoin) */
    if (i == E.me || !E.pl[i].present) return false;
    return E.pl[i].rejoin || (alive(i) && !E.pl[i].leaving);
}

/* The acting host strikes off a console that asked to rejoin and then never says what everybody else has said, long before anybody's own time limit (30 s) ends.
 * Struck off only at that limit, one console went on with the others' answers while the rest had given the attempt up, and the party fell apart. */
void rs_stuck_rejoiner(const bool* flags, uint64_t since, uint64_t now) {
    if (now - since < 14000000ull || acting_host() != E.me) return;
    for (int i = 0; i < MAXP; i++) if (rs_part(i) && !E.pl[i].rejoin && !flags[i]) return;   /* somebody else is missing as well */
    for (int i = 0; i < MAXP; i++) {
        if (!rs_part(i) || !E.pl[i].rejoin || flags[i]) continue;
        rejoin_cancel(i, "it never answered at the turn boundary");
        uint8_t xb = (uint8_t)i;
        rel_all(R_RJ_CANCEL, &xb, 1, (uint8_t)(1u << i));
    }
}

bool rs_all(const bool* flags) {
    for (int i = 0; i < MAXP; i++)
        if (rs_part(i) && !flags[i]) return false;
    return true;
}

void rs_fail(const char* why) {
    mp5net_log("mp5net: resync failed: %s", why);
    E.rs.fails++;
    for (int i = 0; i < MAXP; i++) E.rs.ready[i] = E.rs.ack[i] = false;
    E.rs.blob_got = E.rs.blob_len = 0; E.rs.have_end = false; E.rs.blob_ok = false; E.rs.waiting = false;
    E.rs.skip = 0; E.rs.ready_at = 0;
}
} // namespace

namespace {
/* The boundary exchange of every console: the survivors' (resync and/or rejoin) and the rejoiner's half (state REJOINING). */
int rs_exchange(const void* mine, int mine_len, void* out, int out_max, int* out_len, uint32_t* new_seed, bool skip = false) {
    const bool rejoiner = E.state == MP5NET_REJOINING;
    if (out_len) *out_len = 0;
    pump();
    if (E.state == MP5NET_ENDED) return -1;
    if (!rejoiner) {
        if (!E.rs.pending) return 0;
        if (mine_len < 0 || mine_len > RS_BLOB_MAX || mine_len > out_max || (mine_len > 0 && (!mine || !out))) return -1;
#ifdef MP5NET_TESTHOOKS
        { static int fail_left = -2; /* MP5NET_TEST_RSFAIL=<n>: the first n boundary attempts of this console fail (every console must set it alike) */
          if (fail_left == -2) { const char* e = getenv("MP5NET_TEST_RSFAIL"); fail_left = e ? atoi(e) : 0; }
          if (fail_left > 0) { fail_left--; rs_fail("test hook MP5NET_TEST_RSFAIL"); return -1; } }
#endif
        int others = 0;
        for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && alive(i)) others++;
        if (!others && !rejoin_mask()) { E.rs.pending = false; E.rs.mute = false; E.rs.announced = false; E.rs.rj_pending = false; return 0; } /* alone: nothing to agree with */
    }
    uint64_t t0 = now_us();
    /* 0. (rejoiner) the acting host must have accepted; (survivor) every rejoiner's request reached this console, so the reliable channel to it is reset */
    if (rejoiner) {
        while (!E.rj.acked) {
            pump();
            if (E.state == MP5NET_ENDED) return -1;
            uint64_t now = now_us();
            if (now - E.rj.last_any > 10000000ull) { E.rj.last_any = 0; end_session(MP5NET_END_REJOIN_REFUSED, false); return -1; }
            stall_ui(t0, now);
            hdnet_sleep_us(500);
        }
    } else {
        for (;;) {
            bool waitreq = false;
            for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].present && E.pl[i].rejoin && !E.pl[i].rj_nonce) waitreq = true;
            if (!waitreq) break;
            pump();
            if (E.state == MP5NET_ENDED) return -1;
            rs_ghost_feed();
            uint64_t now = now_us();
            rejoin_watch(now);
            for (int i = 0; i < MAXP; i++) if (E.pl[i].rejoin && !E.pl[i].rj_nonce && now - t0 > 5000000ull) rejoin_cancel(i, "its request never reached this console");
            stall_ui(t0, now);
            hdnet_sleep_us(500);
        }
    }
    E.rs.waiting = true;
    E.rs.blob_got = 0; E.rs.blob_len = 0; E.rs.have_end = false; E.rs.blob_ok = false;
    for (int i = 0; i < MAXP; i++) E.rs.ack[i] = false;
    E.rs.ready[E.me] = true;
    const uint8_t flag = skip ? 1 : 0;
    if (skip) E.rs.skip |= (uint8_t)(1u << E.me); else E.rs.skip &= (uint8_t)~(1u << E.me);
    rel_all(R_RS_READY, &flag, 1);
    if (skip) mp5net_log("mp5net: the others wait at the turn boundary: this console leaves its own turn and joins them there");
    mp5net_log("mp5net: at the turn boundary: waiting for everybody before the %s", rejoiner ? "rejoin" : (rejoin_mask() ? "resync / rejoin" : "resync"));
    /* 1. everybody at the boundary */
    uint64_t tw = now_us(), tall = tw;
    while (!rs_all(E.rs.ready)) {
        pump();
        if (E.state == MP5NET_ENDED) { E.rs.waiting = false; return -1; }
        rs_ghost_feed();
        uint64_t now = now_us();
        if (rejoiner) {
            if (now - E.rj.last_any > 10000000ull) { E.rj.last_any = 0; E.rs.waiting = false; end_session(MP5NET_END_REJOIN_REFUSED, false); return -1; }
            if (now - tw > 1800000000ull) { E.rs.waiting = false; end_session(MP5NET_END_TIMEOUT, false); return -1; } /* 30 minutes without a turn */
        } else {
            rejoin_watch(now);
            for (int i = 0; i < MAXP; i++) if (rs_part(i) && !E.pl[i].rejoin && !E.rs.ready[i]) tall = now;   /* since when only a console that comes back is missing */
            rs_stuck_rejoiner(E.rs.ready, tall, now);
            if (now - t0 > 90000000ull) { rs_fail("a console never reached the turn boundary"); return -1; }
        }
        stall_ui(t0, now);
        hdnet_sleep_us(500);
    }
    /* 2. the acting host's board data to everybody */
    int ah = rs_source();
    uint32_t seed_new = rs_next_seed();
    if (!rejoiner && ah == E.me) {
        Sha256 sh; sh.init(); sh.update(mine, (size_t)mine_len); sh.final(E.rs.sha);
        memcpy(E.rs.blob, mine, (size_t)mine_len); E.rs.blob_len = mine_len;
        for (int off = 0; off < mine_len; off += BLOCKCHUNK) {
            int l = mine_len - off < BLOCKCHUNK ? mine_len - off : BLOCKCHUNK;
            uint8_t c[2 + BLOCKCHUNK];
            wr16(c, (uint16_t)off);
            memcpy(c + 2, (const uint8_t*)mine + off, (size_t)l);
            rel_all(R_RS_BLOB, c, 2 + l);
        }
        uint8_t e[2 + 32 + 4 + 3];
        E.rs.end_epoch = (uint8_t)(E.rs.epoch + 1); E.rs.end_drop = drop_mask_now(); E.rs.end_rj = rejoin_mask();
        wr16(e, (uint16_t)mine_len); memcpy(e + 2, E.rs.sha, 32); wr32(e + 34, seed_new);
        e[38] = E.rs.end_epoch; e[39] = E.rs.end_drop; e[40] = E.rs.end_rj;
        rel_all(R_RS_END, e, sizeof e);
        E.rs.seed = seed_new;
        E.rs.blob_ok = true;
    } else {
        if (ah < 0) { E.rs.waiting = false; if (rejoiner) end_session(MP5NET_END_REJOIN_REFUSED, false); else rs_fail("no acting host"); return -1; }
        uint64_t tb = now_us();
        while (!(E.rs.have_end && E.rs.blob_got == E.rs.blob_len)) {
            pump();
            if (E.state == MP5NET_ENDED) { E.rs.waiting = false; return -1; }
            rs_ghost_feed();
            uint64_t now = now_us();
            if (now - tb > 30000000ull) { if (rejoiner) { E.rs.waiting = false; end_session(MP5NET_END_TIMEOUT, false); } else rs_fail("the board data from the host did not arrive"); return -1; }
            if (!alive(ah)) { if (rejoiner) { E.rs.waiting = false; end_session(MP5NET_END_TIMEOUT, false); } else rs_fail("the acting host left during the resync"); return -1; }
            stall_ui(t0, now);
            hdnet_sleep_us(500);
        }
        Sha256 sh; uint8_t h[32];
        sh.init(); sh.update(E.rs.blob, (size_t)E.rs.blob_len); sh.final(h);
        if (memcmp(h, E.rs.sha, 32) != 0 || E.rs.blob_len > out_max || (E.rs.blob_len > 0 && !out)) {
            if (rejoiner) { E.rs.waiting = false; end_session(MP5NET_END_BLOCK, false); } else rs_fail("the board data from the host did not verify");
            return -1;
        }
        E.rs.blob_ok = true;
        seed_new = E.rs.seed; /* the host's: a rejoiner (or a console that missed a resync) cannot derive it */
        if (!rejoiner) { /* the host's final list of rejoiners: whoever it dropped from the list stays dropped */
            for (int i = 0; i < MAXP; i++) if (i != E.me && E.pl[i].rejoin && !(E.rs.end_rj >> i & 1)) rejoin_cancel(i, "not in the host's list");
        }
    }
    /* 3. everybody has it: ack, wait for all acks, commit */
    E.rs.ack[E.me] = true;
    rel_all(R_RS_ACK, NULL, 0);
    uint64_t ta = now_us();
    while (!rs_all(E.rs.ack)) {
        pump();
        if (E.state == MP5NET_ENDED) { E.rs.waiting = false; return -1; }
        rs_ghost_feed();
        uint64_t now = now_us();
        if (!rejoiner) { rejoin_watch(now); rs_stuck_rejoiner(E.rs.ack, ta, now); }
        if (now - ta > 30000000ull) { if (rejoiner) { E.rs.waiting = false; end_session(MP5NET_END_TIMEOUT, false); } else rs_fail("a console did not confirm the board data"); return -1; }
        stall_ui(t0, now);
        hdnet_sleep_us(500);
    }
    /* commit: a new input epoch, frame 0 again on every console */
    if (rejoiner) { /* the survivors' final picture: who is dropped, the epoch the party is in */
        for (int i = 0; i < MAXP; i++)
            if (i != E.me && E.pl[i].present) { E.pl[i].dropped = (E.rs.end_drop >> i & 1) != 0; E.pl[i].drop_frame = -1; E.pl[i].rejoin = false; }
        E.rs.epoch = E.rs.end_epoch;
        E.pl[E.me].dropped = false;
    } else E.rs.epoch++;
    uint64_t now = now_us();
    E.rj.last_mask = 0;
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        if (!rejoiner && i != E.me && p.rejoin) { /* it is back: its seats are human again from frame 0 */
            p.rejoin = false; p.rj_ann = false; p.rj_nonce = 0;
            p.dropped = false; p.gone = false; p.leaving = false; p.finished = false; p.drop_frame = -1;
            E.drop_log[i] = -1;
            E.rj.last_mask |= (uint8_t)(1u << i);
        }
        p.told_at = 0;
        p.have = -1; p.acked = -1; p.tx_hi = -1; p.rframe = -1; p.lead_n = p.lead_i = 0; p.reconnecting = false;
        if (p.present && !p.dropped) { p.frozen = false; p.last_rx = now; }
        if (p.dropped) p.drop_frame = -1; /* its seats are already CPUs: they stay CPUs from frame 0 */
        for (int k = 0; k < CKN; k++) p.ckf[k] = -1;
    }
    if (rejoiner) E.rj.last_mask = (uint8_t)(1u << E.me);
    for (int k = 0; k < CKN; k++) E.my_ckf[k] = -1;
    E.q = Query();
    Mp5Pad neutral;
    memset(&neutral, 0, sizeof neutral);
    Peer& self = E.pl[E.me];
    for (int w = 0; w < E.delay; w++) for (int s = 0; s < SEATS; s++) self.ring[w][s] = neutral;
    E.written = E.delay - 1;
    E.frame = 0;
    E.last_ck_frame = -1;
    E.desync_frame = -1;
    for (Asked& a : E.asked) a = Asked();
    E.away = 0; E.last_service = 0;   /* everybody was here */
    E.begin_us = now;
    E.seed = seed_new;
    if (rejoiner) { set_state(MP5NET_RUNNING); E.acting_prev = acting_host(); }
    else if (E.state == MP5NET_RECONNECTING) set_state(MP5NET_RUNNING);
    for (int i = 0; i < MAXP; i++) { E.rs.ready[i] = E.rs.ack[i] = false; }
    E.rs.pending = false; E.rs.mute = false; E.rs.announced = false; E.rs.waiting = false; E.rs.rj_pending = false;
    E.rs.last_skip = E.rs.skip; E.rs.skip = 0; E.rs.ready_at = 0;
    E.rs.count++;
    if (E.rs.blob_len < 0 || E.rs.blob_len > out_max || (E.rs.blob_len > 0 && !out)) return -1;
    memcpy(out, E.rs.blob, (size_t)E.rs.blob_len);
    if (out_len) *out_len = E.rs.blob_len;
    if (new_seed) *new_seed = seed_new;
    for (int i = 0; i < MAXP; i++) if (E.rj.last_mask >> i & 1) event(MP5NET_EV_PEER_REJOINED, i);
    note_acting_host();
    mp5net_log("mp5net: %s #%d done: %d bytes of board data from console %d, new epoch %d, frame 0 again%s", rejoiner ? "rejoin" : "resync", E.rs.count, E.rs.blob_len, ah, E.rs.epoch,
               (E.rj.last_mask && !rejoiner) ? " (a console is back)" : "");
    return 1;
}
} // namespace

int mp5net_resync_boundary(const void* mine, int mine_len, void* out, int out_max, int* out_len, uint32_t* new_seed) {
    if (out_len) *out_len = 0;
    if (!E.up || !lockstep_on() || !E.rs.enabled) return 0;
    return rs_exchange(mine, mine_len, out, out_max, out_len, new_seed);
}

/* After a mismatch the consoles do not reach the end of the turn together: a minigame can last a minute longer on one than on the other.  How long have others been
 * waiting there for this one?  -1: nobody is. */
int mp5net_resync_behind_ms(void) {
    if (!E.up || !lockstep_on() || !E.rs.enabled || !E.rs.pending || !E.rs.mute || E.rs.waiting || !E.rs.ready_at) return -1;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && alive(i) && E.rs.ready[i] && !(E.rs.skip >> i & 1)) return (int)((now_us() - E.rs.ready_at) / 1000);
    return -1;
}

int mp5net_resync_skip(void* out, int out_max, int* out_len, uint32_t* new_seed) {
    if (out_len) *out_len = 0;
    if (mp5net_resync_behind_ms() < 0) return 0;
    return rs_exchange(NULL, 0, out, out_max, out_len, new_seed, true);
}

unsigned mp5net_resync_last_skip(void) { return E.rs.last_skip; }

bool mp5net_rejoin_possible(void) {
    return E.up && E.tx && E.state == MP5NET_ENDED && E.end_reason == MP5NET_END_DROPPED && E.session && E.me >= 0 && E.rs.enabled;
}

int mp5net_rejoin_begin(void) {
    if (!mp5net_rejoin_possible()) return -1;
    uint64_t now = now_us();
    E.rj = Rejoin();
    E.refused_at = 0;
    E.rj.nonce = random_session();
    if (!E.rj.nonce) E.rj.nonce = 1;
    E.rj.t0 = now; E.rj.last_any = now;
    for (int i = 0; i < MAXP; i++) {
        Peer& p = E.pl[i];
        p.gone = false; p.leaving = false; p.finished = false; p.frozen = false; p.dropped = false; p.reconnecting = false; p.rejoin = false;
        p.drop_frame = -1; p.have = -1; p.acked = -1; p.tx_hi = -1; p.told_at = 0;
        rel_reset(&p);
        if (p.present) p.last_rx = now;
    }
    E.end_reason = 0; E.end_text[0] = 0;
    E.rs.pending = true; E.rs.mute = false; E.rs.announced = true; E.rs.waiting = false; E.rs.rj_pending = false;
    E.rs.skip = 0; E.rs.ready_at = 0;
    for (int i = 0; i < MAXP; i++) E.rs.ready[i] = E.rs.ack[i] = false;
    E.q = Query();
    mp5net_log("mp5net: asking to rejoin the party (request %08x)", E.rj.nonce);
    set_state(MP5NET_REJOINING);
    return 0;
}

int mp5net_rejoin_boundary(void* out, int out_max, int* out_len, uint32_t* new_seed) {
    if (out_len) *out_len = 0;
    if (!E.up || E.state != MP5NET_REJOINING) return -1;
    return rs_exchange(NULL, 0, out, out_max, out_len, new_seed);
}

unsigned mp5net_rejoin_last_mask(void) { return E.rj.last_mask; }
bool mp5net_rejoin_waiting(void) { return E.up && E.rs.rj_pending && lockstep_on(); }

uint64_t mp5net_pace_adjust_ns(void) {
    if (!mp5net_lockstep()) return 0;
    double lead = lead_max();
    if (lead <= 0.6) return 0;
    double ns = (lead - 0.5) * 1.0e6;
    if (ns > 2.0e6) ns = 2.0e6;
    return (uint64_t)ns;
}

bool mp5net_app_send(uint8_t type, const void* payload, int len) {
    if (!E.up || type < R_APP || type >= R_RJ_ADD || len < 0 || len > RELMAX) return false;
    if (!lockstep_on() && E.state != MP5NET_READY && E.state != MP5NET_LOBBY && E.state != MP5NET_HOSTING) return false;
    for (int i = 0; i < MAXP; i++)
        if (i != E.me && E.pl[i].present && E.pl[i].qn >= RELQ - 2) return false;
    rel_all(type, payload, len);
    return true;
}

int mp5net_app_recv_from(uint8_t* type, void* payload, int max, int* from_slot) {
    if (E.app_n == 0 || !type || !payload || max < 0) return -1;
    Engine::App a = E.app[0];
    memmove(&E.app[0], &E.app[1], sizeof(Engine::App) * (size_t)(E.app_n - 1));
    E.app_n--;
    *type = a.type;
    if (from_slot) *from_slot = a.from;
    int l = (int)a.len > (int)RELMAX ? (int)RELMAX : (int)a.len;
    if (l > max) l = max;
    if (l > 0) memcpy(payload, a.data, (size_t)l);
    return l;
}

int mp5net_app_recv(uint8_t* type, void* payload, int max) { return mp5net_app_recv_from(type, payload, max, NULL); }

int mp5net_lan_listen(int on) {
    E.lan_on = on != 0;
    if (!on) memset(E.lan, 0, sizeof E.lan);
    return 0;
}

int mp5net_lan_list(Mp5netLanEntry* out, int max) {
    if (!E.up) return 0;
    pump();
    uint64_t now = now_us();
    int n = 0;
    for (int i = 0; i < 8; i++) {
        if (!E.lan[i].used) continue;
        if (now - E.lan[i].at > 4000000ull) { E.lan[i].used = false; continue; }
        if (n < max) { out[n] = E.lan[i].e; out[n].age_ms = (int)((now - E.lan[i].at) / 1000); n++; }
    }
    return n;
}

size_t mp5net_report_json(char* buf, size_t cap) {
    if (!E.up || !buf || cap < 64) return 0;
    char fp[9];
    hex8(fp, E.cfg.fingerprint);
    Mp5netStats s;
    mp5net_stats(&s);
    size_t n = 0;
    auto append = [&](const char* fmt, ...) -> bool {
        if (n >= cap) return false;
        va_list ap;
        va_start(ap, fmt);
        int w = vsnprintf(buf + n, cap - n, fmt, ap);
        va_end(ap);
        if (w < 0 || (size_t)w >= cap - n) return false;
        n += (size_t)w;
        return true;
    };
    if (!append("{\"v\":1,\"game\":\"mp5\",\"proto\":%d,\"fp\":\"%s\",\"ver\":\"%s\",\"frame\":%d,\"delay\":%d,\"rtt\":%d,\"jitter\":%d,\"loss\":%d,"
                "\"stalls\":%u,\"stall_ms\":%u,\"max_stall_ms\":%u,\"resent\":%u,\"desyncs\":%u,\"desync_frame\":%d,\"end\":%d,"
                "\"consoles\":%d,\"drops\":[",
                MP5NET_PROTO, fp, E.cfg.version, s.frame, s.delay_frames, s.rtt_ms, s.jitter_ms, s.loss_permille, s.stalls, s.stall_ms,
                s.max_stall_ms, s.resent, s.desyncs, E.desync_frame, E.end_reason, E.nconsoles)) return 0;
    bool first = true;
    for (int i = 0; i < MAXP; i++) {
        if (E.drop_log[i] < 0) continue;
        if (!append("%s[%d,%d]", first ? "" : ",", i, E.drop_log[i])) return 0;
        first = false;
    }
    if (!append("],\"delays\":[")) return 0;
    for (int i = 0; i < E.delay_hist_n; i++) {
        if (n + 40 >= cap) break;
        if (!append("%s[%d,%d]", i ? "," : "", E.delay_hist[i] >> 4, E.delay_hist[i] & 15)) return 0;
    }
    if (!append("],\"ck\":[")) return 0;
    first = true;
    for (int k = 0; k < CKN; k++) {
        if (E.my_ckf[k] < 0) continue;
        if (n + 40 >= cap) break;
        char h[9];
        hex8(h, E.my_ck[k]);
        if (!append("%s[%d,\"%s\"]", first ? "" : ",", E.my_ckf[k], h)) return 0;
        first = false;
    }
    if (!append("]}")) return 0;
    return n;
}

} // extern "C"

extern "C" void mp5net_ck_log(int32_t frame, uint32_t ck) {
    static FILE* f;
    static int init;
    if (!init) {
        init = 1;
        const char* p = MP5_TEST_ENV("MP5NET_CK_LOG");
        if (p && p[0]) f = fopen(p, "w");
    }
    if (!f) return;
    fprintf(f, "%d %08x\n", frame, ck);
    if ((frame & 31) == 0) fflush(f);
}

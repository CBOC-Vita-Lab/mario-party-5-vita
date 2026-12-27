/* mp5svc: see mp5svc.h. Adapted from Melee HD's hdsvc.cpp (same HTTP stack, account file, proof-of-work sign-up, pacing and sentences; its ranked / sets /
 * boards / solo / spectator / lobby-chat parts are gone) onto the mp5-online "party" profile (mp5-online PROTOCOL.md section 0). */
#include "../include/port/test_env.h"
#include "mp5svc.h"
#include "mp5net_ids.h"
#include "mp5_text_clean.h"
#include "vlink/online/np_http.h"
#include "vlink/online/np_json.h"
#include "vlink/online/np_net.h"
#include "vlink/online/np_online_api.h"
#include "vlink/hdsvc_pow.h"
#include "vlink/mp_name_filter.h"
#include "../vita/src/vita_safe_replace.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#if defined(__vita__)
#include <psp2/io/stat.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include <atomic>
#include <deque>
#include <string>
#include <vector>

#ifndef MP5SVC_BUILD
#define MP5SVC_BUILD "4d503500a001" /* "MP5" + the lockstep / rule-block revision: raise it whenever two builds would simulate differently */
#endif
#ifndef MP5SVC_URL
#define MP5SVC_URL "https://" MP5NET_SERVICE_HOST
#endif
#ifndef MP5SVC_DEFAULT_DIR
#define MP5SVC_DEFAULT_DIR "ux0:data/mp5/online"
#endif

using namespace NpNet;

namespace {

uint64_t nowms() { return SteadyNowMs(0); }

struct Cfg {
    std::string base = MP5SVC_URL, app = "1.0.0", build = MP5SVC_BUILD, dir;
} C;
std::string g_token;

enum Kind { K_NONE = 0, K_STATUS, K_INFO, K_CHAL, K_REGISTER, K_ROOMS, K_OP, K_ROOM_WATCH, K_ROOM_PEEK, K_FRIENDS, K_RECENT, K_PARTY, K_REPORT };
enum OpTag { OP_NONE = 0, OP_RENAME, OP_RELAY, OP_DELETE, OP_ROOM_CREATE, OP_ROOM_JOIN, OP_ROOM_QUICK, OP_ROOM_LEAVE, OP_ROOM_LEAVE_RECOVERY, OP_ROOM_KICK, OP_FRIEND };

struct Done {
    int status = 0; /* HTTP status, 0 = transport failure */
    std::string body, code, message, text, room;
    double retryAfter = 0;
    bool ok() const { return status >= 200 && status < 300; }
};
struct Req {
    int h = 0;
    int kind = K_NONE;
    int tag = 0;
    uint64_t t0 = 0;
    std::string method, path, body;
    uint32_t holdMs = 0;
};
const int kReqs = 8;
Req g_req[kReqs];

Mp5SvcStatus g_status;
Mp5SvcAccount g_acct;
Mp5SvcRoomView g_room;
Mp5SvcRooms g_rooms;
Mp5SvcFriends g_friends;
Mp5SvcState g_op = MP5SVC_IDLE;
char g_err[96];
bool g_errNoRoom = false;
std::deque<std::string> g_notices;
std::string g_toast, g_toastRoom, g_seenInvite;
bool g_inited = false;
bool g_haveInfo = false;
int g_leaseMax = 14400;
uint64_t g_infoAt = 0;
uint64_t g_busyUntil = 0; /* shared backoff window on 429 / 503 / status 0 */
uint32_t g_jitterSeed = 0x9E3779B9u;
bool g_updateRequired = false;
std::string g_roomCode, g_matchId;
uint32_t g_roomVersion = 0;
bool g_matchActive = false;
std::atomic<int> g_keepAwake{0};

/* M5-3: a number from the service's JSON is a double; casting an out-of-range or NaN double to int is undefined behaviour. Clamp first. */
int jint(double v, double lo, double hi) { return v != v ? int(lo) : v < lo ? int(lo) : v > hi ? int(hi) : int(v); }
unsigned juint(double v) { return v != v || v < 0 ? 0u : v > 4294967295.0 ? 4294967295u : unsigned(v); }

uint32_t clamp_delay_ms(double ms, uint32_t def_ms, uint32_t min_ms = 500u, uint32_t max_ms = 60000u) {
    if (!(ms > 0.0)) return def_ms; /* NaN, <= 0 */
    if (ms < double(min_ms)) return min_ms;
    if (ms > double(max_ms)) return max_ms;
    return uint32_t(ms);
}
uint32_t jitter_pct20(uint32_t ms) {
    g_jitterSeed ^= uint32_t(nowms());
    g_jitterSeed ^= g_jitterSeed << 13;
    g_jitterSeed ^= g_jitterSeed >> 17;
    g_jitterSeed ^= g_jitterSeed << 5;
    return uint32_t((uint64_t(ms) * (80u + (g_jitterSeed % 41u))) / 100u);
}
void note_busy(const Done& d) {
    if (d.status != 0 && d.status != 429 && d.status != 503) return;
    uint32_t base_ms = 5000u;
    if (d.retryAfter > 0.0) base_ms = clamp_delay_ms(d.retryAfter * 1000.0, 5000u, 5000u, 60000u);
    uint64_t until = nowms() + jitter_pct20(base_ms);
    if (until > g_busyUntil) g_busyUntil = until;
}
std::string trim(const std::string& s, size_t n) { return s.size() > n ? s.substr(0, n) : s; }
void copy(char* dst, size_t cap, const std::string& s) { mp5_text_clean(dst, cap, s.data(), s.size()); }   /* the service's and other players' text is shown in the game's window */
void set_err(const std::string& s) { copy(g_err, sizeof g_err, s); g_errNoRoom = false; }

/* ------------------------------------------------------------------------------------------------------------------- account file */
void make_dir(const std::string& p) {
#if defined(__vita__)
    (void) sceIoMkdir(p.c_str(), 0777);
#else
    (void) mkdir(p.c_str(), 0755);
#endif
}
void ensure_parent_dirs(const char* dir) {
    if (!dir || !*dir) return;
    std::string p(dir);
    while (p.size() > 1 && p.back() == '/') p.pop_back();
    if (p.empty() || p == ".") return;
    size_t pos = 0;
#if defined(__vita__)
    size_t colon = p.find(':'); /* never mkdir the device root "ux0:" */
    if (colon != std::string::npos) {
        pos = colon + 1;
        while (pos < p.size() && p[pos] == '/') ++pos;
    }
#endif
    if (pos == 0 && p[0] == '/') pos = 1;
    for (size_t i = pos; i <= p.size(); ++i) {
        if (i == p.size() || p[i] == '/') {
            if (i > pos) make_dir(p.substr(0, i));
            pos = i + 1;
        }
    }
}
std::string acct_dir() {
    std::string d = C.dir;
    if (d.empty()) {
        if (const char* e = MP5_TEST_ENV("MP5_ONLINE_DIR")) d = e;
#if defined(__vita__)
        else d = MP5SVC_DEFAULT_DIR;
#else
        else d = ".";
#endif
    }
    while (d.size() > 1 && d.back() == '/') d.pop_back();
    return d;
}
std::string acct_path() {
    std::string d = acct_dir();
    if (!d.empty() && d.back() != '/' && d.back() != ':') d += '/';
    return d + "online.dat";
}
/* .tmp, then the old file to .bak, then into place; a crash leaves one of the three readable (load tries all) */
bool safe_write(const std::string& path, const std::string& data) { return mp5_safe_write_file(path.c_str(), data.data(), data.size()) != 0; }
bool g_acctUnread;   /* the account's file is there and the card did not give it: nothing may be written over it, and no second account made */
std::string serialize_acct() {
    std::string out = "{\"token\":";
    JsonEscapeAppend(&out, g_token.c_str());
    out += ",\"name\":"; JsonEscapeAppend(&out, g_acct.name);
    out += ",\"code\":"; JsonEscapeAppend(&out, g_acct.code);
    out += ",\"base\":"; JsonEscapeAppend(&out, C.base.c_str());
    char tail[120];
    snprintf(tail, sizeof tail, ",\"region\":%d,\"relay\":%s,\"delay\":%d}", g_acct.region, g_acct.relay_only ? "true" : "false", g_acct.input_delay);
    out += tail;
    return out;
}
bool save_acct() {
    if (g_acctUnread) return false;
    ensure_parent_dirs(acct_dir().c_str());
    return safe_write(acct_path(), serialize_acct());
}
/* 1 = loaded, 0 = not there or not an account, -1 = there, and the card does not give it */
int try_load_acct_file(const std::string& p) {
    FILE* f = fopen(p.c_str(), "rb");
    if (!f) return mp5_safe_there(p.c_str()) == 0 ? 0 : -1;
    std::string s; char buf[512]; size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0 && s.size() < 8192) s.append(buf, n);
    const bool broke = ferror(f) != 0;
    fclose(f);
    if (broke) return -1;
    if (s.empty()) return 0;
    Json d;
    if (!d.Parse(s.data(), s.size())) return 0;
    int r = d.Root();
    if (d.TypeOf(r) != Json::OBJ) return 0;
    /* an account belongs to ONE server address: a token is never sent to another one */
    if (!d.GetStr(r, "base").empty() && d.GetStr(r, "base") != C.base) return 1;
    g_token = d.GetStr(r, "token");
    copy(g_acct.name, sizeof g_acct.name, d.GetStr(r, "name"));
    copy(g_acct.code, sizeof g_acct.code, d.GetStr(r, "code"));
    auto flag = [&](const char* key) { int node = d.Get(r, key); return d.TypeOf(node) == Json::BOOL ? d.Bool(node, false) : d.Num(node, 0) != 0; };
    g_acct.region = int(d.GetNum(r, "region", 2));
    g_acct.relay_only = flag("relay");
    g_acct.input_delay = int(d.GetNum(r, "delay", 0));
    g_acct.registered = g_token.size() == 43;
    return 1;
}
void load_acct() {
    std::string path = acct_path();
    static const char* const ext[3] = {"", ".bak", ".tmp"};
    for (int tries = 0; tries < 4; tries++) {   /* (a card that has just woken up refuses reads for a moment) */
        if (tries) usleep(150000);
        g_acctUnread = false;
        for (const char* e : ext) {
            const int r = try_load_acct_file(path + e);
            if (r > 0) { if (*e) (void) save_acct(); return; }
            if (r < 0) { g_acctUnread = true; break; }   /* an older copy must not take its place */
        }
        if (!g_acctUnread) return;
    }
}
/* before anything that needs or makes an account: another look at one that could not be read; false = still not */
bool acct_readable() {
    if (g_acctUnread) load_acct();
    if (g_acctUnread) { g_op = MP5SVC_ERROR; set_err("Your online name on the memory card cannot be read. Check the card and try again."); }
    return !g_acctUnread;
}
void backup_acct_lost() {
    std::string path = acct_path(), s;
    FILE* f = fopen(path.c_str(), "rb");
    if (f) { char buf[512]; size_t n; while ((n = fread(buf, 1, sizeof buf, f)) > 0 && s.size() < 8192) s.append(buf, n); fclose(f); }
    if (s.empty() && !g_token.empty()) s = serialize_acct();
    if (!s.empty()) { ensure_parent_dirs(acct_dir().c_str()); (void) safe_write(path + ".lost", s); }
}
void clear_room(bool notify = false);
void drop_account(bool backup_lost = false) {
    if (backup_lost && !g_token.empty()) backup_acct_lost();
    g_token.clear();
    g_acct.registered = false;
    g_acct.name[0] = 0;
    g_acct.code[0] = 0;
    clear_room();
    (void) save_acct();
}

/* ---------------------------------------------------------------------------------------------------------------- request layer */
std::vector<std::string> headers(bool auth) {
    std::vector<std::string> h;
    if (auth && !g_token.empty()) h.push_back("Authorization: Bearer " + g_token);
    h.push_back(std::string("X-Msc-Game: ") + MP5NET_GAME_HEADER);
    h.push_back("X-Msc-App: " + C.app);
    h.push_back("X-Msc-Proto: 1");
    if (!C.build.empty()) h.push_back("X-Msc-Build: " + C.build);
    return h;
}
Req* find_slot() { for (Req& r : g_req) if (!r.h) return &r; return 0; }
bool pending_kind(int kind) { for (Req& r : g_req) if (r.h && r.kind == kind) return true; return false; }

bool send(int kind, const char* method, const std::string& path, const std::string& body, uint32_t holdMs = 0, int tag = 0) {
    Req* r = find_slot();
    if (!r) { set_err("The game is busy talking to the service. Try again."); return false; }
    std::string err;
    std::vector<std::string> h = headers(kind != K_STATUS && kind != K_INFO && kind != K_CHAL && kind != K_REGISTER);
    if (!body.empty()) h.push_back("Content-Type: application/json");
    r->method = method; r->path = path; r->body = body; r->holdMs = holdMs; r->kind = kind; r->tag = tag; r->t0 = nowms();
    r->h = holdMs ? HttpStart(method, C.base + path, body, h, holdMs + 20000, HeldIoMs(holdMs), &err) : HttpStart(method, C.base + path, body, h, 25000, &err);
    if (!r->h) { set_err(err.empty() ? "The online service could not be reached." : trim(err, 90)); r->kind = K_NONE; return false; }
    return true;
}
std::string sentence(const Done& d) {
    if (d.status == 0) return d.text.empty() ? "The online service could not be reached. Check your connection." : trim(d.text, 90);
    if (d.status == 401) return "Your online account is gone. Register again.";
    std::string m = d.message;
    if (d.status == 426 || d.code == "update_required") return m.empty() ? "Please update the game to keep playing online." : trim(m, 90);
    if (d.status == 429 || d.status == 503) return m.empty() ? "Online play is busy. Please try again later." : trim(m, 90);
    if (d.code == "room_not_found") return "No room has that code.";
    if (d.code == "room_full") return "That room is full.";
    if (d.code == "room_started") return "That party has already started.";
    if (d.code == "room_closed" || d.code == "room_expired") return "That room is closed.";
    if (d.code == "build_mismatch") return "That room runs a different version of the game.";
    if (d.code == "player_not_found") return "No player has that code.";
    if (!m.empty()) return trim(m, 90);
    if (d.status == 404) return "That was not found.";
    return "The online service answered with an error (" + std::to_string(d.status) + ").";
}
Done make_done(const HttpResponse& r) {
    Done d;
    if (r.error) { d.status = 0; d.text = r.text; return d; }
    d.status = r.status;
    d.body = r.body;
    if (!d.ok()) {
        Json j;
        if (j.Parse(r.body.data(), r.body.size())) {
            int root = j.Root();
            int err = j.Get(root, "error");
            if (j.TypeOf(err) == Json::OBJ) {
                d.code = j.GetStr(err, "code");
                d.message = j.GetStr(err, "message");
                d.room = j.GetStr(err, "room");
                if (d.room.empty()) d.room = j.GetStr(root, "room");
                d.retryAfter = j.GetNum(err, "retryAfterSec", j.GetNum(root, "retryAfterSec", 0));
            } else {
                d.code = j.GetStr(root, "error");
                d.message = j.GetStr(root, "message");
                d.room = j.GetStr(root, "room");
                d.retryAfter = j.GetNum(root, "retryAfterSec", 0);
            }
        }
    }
    return d;
}

void kv_str(std::string* o, const char* k, const std::string& v, bool* first) {
    if (!*first) *o += ',';
    *first = false;
    *o += '"'; *o += k; *o += "\":";
    JsonEscapeAppend(o, v.c_str());
}
void kv_int(std::string* o, const char* k, long v, bool* first) {
    if (!*first) *o += ',';
    *first = false;
    char b[48];
    snprintf(b, sizeof b, "\"%s\":%ld", k, v);
    *o += b;
}
void kv_bool(std::string* o, const char* k, bool v, bool* first) {
    if (!*first) *o += ',';
    *first = false;
    *o += '"'; *o += k; *o += "\":"; *o += v ? "true" : "false";
}
bool is_safe_token(const std::string& s) {
    if (s.empty() || s.size() > 64) return false;
    for (char c : s) if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-')) return false;
    return true;
}
/* "KIRA#482" -> "KIRA-482" in a URL; strict [A-Z0-9_-] allowlist */
std::string code_path(const char* code) {
    std::string s;
    for (const char* p = code; p && *p && s.size() < 64; ++p) {
        unsigned char u = (unsigned char)*p;
        if (u == '#' || u == ' ') s += '-';
        else if ((u >= '0' && u <= '9') || (u >= 'A' && u <= 'Z') || u == '_' || u == '-') s += char(u);
        else if (u >= 'a' && u <= 'z') s += char(u - 32);
    }
    return s;
}
bool is_ruleset_token(const std::string& s) { /* [a-z0-9][a-z0-9_.-]{0,31} */
    if (s.empty() || s.size() > 32) return false;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        bool alnum = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if (!(alnum || (i > 0 && (c == '_' || c == '.' || c == '-')))) return false;
    }
    return true;
}
bool is_hex(const std::string& s, size_t lo, size_t hi) {
    if (s.size() < lo || s.size() > hi) return false;
    for (char c : s) if (!isxdigit((unsigned char)c)) return false;
    return true;
}
int mode_index(const std::string& m) { return m == "minigame" ? MP5SVC_MODE_MINIGAME : MP5SVC_MODE_PARTY; }
const char* mode_name(int m) { return m == MP5SVC_MODE_MINIGAME ? "minigame" : "party"; }
int vis_index(const std::string& s) { return s == "public" ? MP5SVC_VIS_PUBLIC : s == "friends" ? MP5SVC_VIS_FRIENDS : MP5SVC_VIS_CODE; }
const char* vis_name(int v) { return v == MP5SVC_VIS_PUBLIC ? "public" : v == MP5SVC_VIS_FRIENDS ? "friends" : "code"; }

/* ---------------------------------------------------------------------------------------------------------------------- views */
struct Watch { bool on = false; uint64_t next = 0; uint32_t gap = 2000, wait = 20; double scale = 1; };
Watch w_room, w_friends;

void clear_room(bool notify) {
    if (notify && g_room.state == MP5SVC_READY) g_notices.push_back("The room was closed.");
    memset(&g_room, 0, sizeof g_room);
    g_roomCode.clear(); g_matchId.clear();
    g_roomVersion = 0;
    w_room.on = false;
}

void note_room_gone(const std::string& why) {
    bool was = g_room.state == MP5SVC_READY;
    clear_room();
    if (!was) return;
    g_notices.push_back(why == "host_left" ? "The host left the room." : why == "kicked" ? "You were removed from the room."
                        : why == "party_end" ? "The party is over." : "The room was closed.");
}

void on_room_view(const Json& j, int v) {
    if (j.Has(j.Get(v, "changed")) && !j.GetBool(v, "changed", true)) return;
    if (!j.Has(j.Get(v, "state")) || !j.Has(j.Get(v, "code"))) return;
    const std::string state = j.GetStr(v, "state");
    if (state == "closed" || state == "expired") { note_room_gone(j.GetStr(v, "closedReason")); return; }
    const std::string rawCode = j.GetStr(v, "code");
    if (code_path(rawCode.c_str()).empty()) return;
    Mp5SvcRoomView& R = g_room;
    memset(&R, 0, sizeof R);
    R.state = MP5SVC_READY;
    g_roomCode = code_path(rawCode.c_str());
    copy(R.code, sizeof R.code, g_roomCode);
    copy(R.name, sizeof R.name, j.GetStr(v, "name"));
    R.mode = mode_index(j.GetStr(v, "mode"));
    R.visibility = vis_index(j.GetStr(v, "visibility"));
    R.max_players = jint(j.GetNum(v, "maxPlayers", 4), 0, 64);
    copy(R.ruleset, sizeof R.ruleset, j.GetStr(v, "ruleset"));
    copy(R.room_state, sizeof R.room_state, state);
    R.version = juint(j.GetNum(v, "version", 0));
    g_roomVersion = R.version;
    R.you_host = j.GetStr(v, "role") == "host";
    R.my_slot = jint(j.GetNum(v, "slot", j.GetNum(j.Get(v, "you"), "slot", -1)), -1, 63);
    R.host_slot = jint(j.GetNum(v, "hostSlot", -1), -1, 63);
    R.host_epoch = jint(j.GetNum(v, "hostEpoch", 0), 0, 2000000000);
    const int mid = j.Get(v, "matchId");
    g_matchId = j.Has(mid) ? (j.TypeOf(mid) == Json::STR ? j.Str(mid) : std::to_string((long long)j.Num(mid, 0))) : "";
    if (g_matchId == "0" || !is_safe_token(g_matchId)) g_matchId.clear();
    const int members = j.Get(v, "members");
    for (int i = 0; i < j.Size(members) && R.member_count < MP5SVC_MAX_MEMBERS; i++) {
        int m = j.At(members, i);
        Mp5SvcMember& o = R.members[R.member_count++];
        o.slot = jint(j.GetNum(m, "slot", i), -1, 63);
        copy(o.name, sizeof o.name, j.GetStr(m, "name"));
        copy(o.code, sizeof o.code, j.GetStr(m, "code"));
        o.host = j.GetBool(m, "host", false);
        o.you = o.slot == R.my_slot;
        const std::string& link = j.GetStr(m, "link");
        o.link = link == "lost" ? 2 : link == "quiet" ? 1 : 0;
        if (o.host && R.host_slot < 0) R.host_slot = o.slot;
    }
    bool relay = false;
    const int peers = j.Get(v, "peers");
    for (int i = 0; i < j.Size(peers); i++) if (j.GetBool(j.Get(j.At(peers, i), "steer"), "relay", false)) relay = true;
    R.p2p = !relay;
    w_room.on = !g_matchActive;
}

/* sets the next poll from the server's hints (with jitter and hot-loop guard) */
void pace(Watch* w, const Json& j, int root, bool wasHeld, uint64_t elapsedMs) {
    double nw = j.GetNum(root, "nextWaitSec", -1), np = j.GetNum(root, "nextPollMs", -1), sc = j.GetNum(root, "pollScale", 1);
    w->scale = (sc >= 1.0 && sc <= 3.0) ? sc : (sc > 3.0 ? 3.0 : 1.0);
    if (nw >= 0.0) { double scaled = nw * w->scale; w->wait = !(scaled >= 0.0) ? 0u : (scaled > 55.0 ? 55u : uint32_t(scaled)); }
    if (np >= 0.0) w->gap = clamp_delay_ms(np, w->gap, 500u, 60000u);
    double heldMs = j.GetNum(root, "heldMs", 0.0);
    bool unchanged = j.Has(j.Get(root, "changed")) && !j.GetBool(root, "changed", true);
    bool reallyHeld = wasHeld && ((heldMs >= 1000.0) || (unchanged && elapsedMs >= 1000u));
    if (reallyHeld) w->next = nowms() + 80u;
    else w->next = nowms() + jitter_pct20(clamp_delay_ms(double(w->gap) * w->scale, w->gap, 500u, 60000u));
}

void apply_me(const Json& j, int r) {
    copy(g_acct.name, sizeof g_acct.name, j.GetStr(r, "name"));
    copy(g_acct.code, sizeof g_acct.code, j.GetStr(r, "code"));
    int reg = jint(j.GetNum(r, "region", 2), 0, 1000);
    g_acct.region = (reg == 1 || reg == 2 || reg == 4 || reg == 8 || reg == 16 || reg == 32) ? reg : 2;
    g_acct.relay_only = j.GetBool(r, "relayOnly", false);
    g_acct.registered = !g_token.empty();
}

void apply_status(const Json& j, int r) {
    Mp5SvcStatus& S = g_status;
    memset(&S, 0, sizeof S);
    S.maintenance = j.GetBool(r, "maintenance", false);
    S.online = j.GetBool(r, "ok", true) && !S.maintenance;
    copy(S.message, sizeof S.message, j.GetStr(r, "message"));
    const int rooms = j.Get(r, "rooms");
    S.rooms_public = jint(j.GetNum(rooms, "public", 0), 0, 2000000000);
    S.rooms_open = jint(j.GetNum(rooms, "open", 0), 0, 2000000000);
    const int kill = j.Get(r, "kill");
    for (int i = 0; i < j.Size(kill); i++) {
        const std::string& k = j.Str(j.At(kill, i));
        if (k == "register") S.kill_register = true;
        else if (k == "rooms") S.kill_rooms = true;
        else if (k == "quick") S.kill_quick = true;
        else if (k == "friends") S.kill_friends = true;
        else if (k == "turn") S.kill_turn = true;
        else if (k == "report") S.kill_report = true;
    }
    S.state = MP5SVC_READY;
}

void apply_info(const Json& j, int r) {
    g_haveInfo = true;
    const int lease = jint(j.GetNum(j.Get(j.Get(r, "rooms"), "party"), "leaseMaxSec", 0), 0, 2000000000);
    if (lease >= 60) g_leaseMax = lease;
}

void apply_rooms(const Json& j, int r) {
    Mp5SvcRooms& R = g_rooms;
    memset(&R, 0, sizeof R);
    R.state = MP5SVC_READY;
    R.total = jint(j.GetNum(r, "total", 0), 0, 2000000000);
    const int rs = j.Get(r, "rooms");
    for (int i = 0; i < j.Size(rs) && R.count < MP5SVC_MAX_ROOMS; i++) {
        int q = j.At(rs, i);
        Mp5SvcRoomRow& o = R.rows[R.count++];
        copy(o.code, sizeof o.code, j.GetStr(q, "code"));
        copy(o.name, sizeof o.name, j.GetStr(q, "name"));
        const int host = j.Get(q, "host");
        copy(o.host, sizeof o.host, j.GetStr(host, "name"));
        copy(o.host_code, sizeof o.host_code, j.GetStr(host, "code"));
        copy(o.room_state, sizeof o.room_state, j.GetStr(q, "state"));
        copy(o.ruleset, sizeof o.ruleset, j.GetStr(q, "ruleset"));
        o.mode = mode_index(j.GetStr(q, "mode"));
        o.players = jint(j.GetNum(j.Get(q, "players"), "n", 0), 0, 1000000);
        o.max_players = jint(j.GetNum(j.Get(q, "players"), "max", 4), 0, 1000000);
        o.ping_ms = j.Has(j.Get(q, "pingMs")) ? jint(j.GetNum(q, "pingMs", -1), -1, 1000000) : -1;
        o.full = j.GetBool(q, "full", o.players >= o.max_players);
        o.joinable = j.GetBool(q, "joinable", true);
        o.compatible = j.GetBool(q, "compatible", true);
    }
}

int presence_of(const std::string& p) { return p == "online" ? MP5SVC_ONLINE : p == "room" ? MP5SVC_IN_ROOM : p == "match" ? MP5SVC_IN_PARTY : MP5SVC_OFFLINE; }
void apply_friends(const Json& j, int r) {
    Mp5SvcFriends& F = g_friends;
    if (j.Has(j.Get(r, "changed")) && !j.GetBool(r, "changed", true)) { F.state = MP5SVC_READY; return; }
    Mp5SvcFriend keepRecent[MP5SVC_MAX_RECENT];
    int keepN = F.recent_count;
    memcpy(keepRecent, F.recent, sizeof keepRecent);
    memset(&F, 0, sizeof F);
    memcpy(F.recent, keepRecent, sizeof keepRecent);
    F.recent_count = keepN;
    F.state = MP5SVC_READY;
    const int fr = j.Get(r, "friends");
    for (int i = 0; i < j.Size(fr) && F.count < MP5SVC_MAX_FRIENDS; i++) {
        int f = j.At(fr, i);
        Mp5SvcFriend& o = F.friends[F.count++];
        copy(o.name, sizeof o.name, j.GetStr(f, "name"));
        copy(o.code, sizeof o.code, j.GetStr(f, "code"));
        copy(o.status, sizeof o.status, j.GetStr(f, "status"));
        const int pr = j.Get(f, "presence");
        if (j.TypeOf(pr) == Json::OBJ) { o.presence = presence_of(j.GetStr(pr, "state")); copy(o.room, sizeof o.room, j.GetStr(pr, "room")); }
        else o.presence = presence_of(j.Str(pr));
        if (!j.GetStr(f, "room").empty()) copy(o.room, sizeof o.room, j.GetStr(f, "room"));
    }
    const int rq = j.Get(r, "requestsReceived");
    for (int i = 0; i < j.Size(rq) && F.request_count < MP5SVC_MAX_REQUESTS; i++) {
        Mp5SvcFriend& o = F.requests[F.request_count++];
        int q = j.At(rq, i);
        copy(o.name, sizeof o.name, j.GetStr(q, "name"));
        copy(o.code, sizeof o.code, j.GetStr(q, "code"));
    }
    const int inv = j.Get(r, "invites");
    for (int i = 0; i < j.Size(inv) && F.invite_count < MP5SVC_MAX_INVITES; i++) {
        int q = j.At(inv, i);
        Mp5SvcInvite& o = F.invites[F.invite_count++];
        copy(o.from_name, sizeof o.from_name, j.GetStr(j.Get(q, "from"), "name"));
        copy(o.from_code, sizeof o.from_code, j.GetStr(j.Get(q, "from"), "code"));
        copy(o.room, sizeof o.room, j.GetStr(q, "room"));
        o.age_sec = jint(j.GetNum(q, "ageSec", 0), 0, 2000000000);
        o.call = j.GetBool(q, "call", false);
        std::string key = std::string(o.from_code) + "/" + o.room;
        if (key != g_seenInvite && g_toast.empty()) {
            g_seenInvite = key;
            g_toast = std::string(o.from_name) + (o.call ? " is calling you" : " invited you to a room");
            g_toastRoom = o.room;
        }
    }
    F.blocked_count = j.Size(j.Get(r, "blocked"));
}
void apply_recent(const Json& j, int r) {
    Mp5SvcFriends& F = g_friends;
    F.recent_count = 0;
    const int pl = j.Get(r, "players");
    for (int i = 0; i < j.Size(pl) && F.recent_count < MP5SVC_MAX_RECENT; i++) {
        int p = j.At(pl, i);
        Mp5SvcFriend& o = F.recent[F.recent_count++];
        memset(&o, 0, sizeof o);
        copy(o.name, sizeof o.name, j.GetStr(p, "name"));
        copy(o.code, sizeof o.code, j.GetStr(p, "code"));
    }
}

/* ---- ops: one at a time, in order ------------------------------------------------------------------------------------------------ */
struct OpReq { int tag = OP_NONE; std::string method, path, body; bool retried = false; };
std::deque<OpReq> g_ops;
bool g_opBusy = false;

void op_pump_start() {
    if (g_opBusy || g_ops.empty()) return;
    OpReq& o = g_ops.front();
    g_op = MP5SVC_LOADING;
    if (!send(K_OP, o.method.c_str(), o.path, o.body, 0, o.tag)) { g_op = MP5SVC_ERROR; g_ops.pop_front(); return; }
    g_opBusy = true;
}
void op_add(int tag, const char* method, const std::string& path, const std::string& body) {
    OpReq o; o.tag = tag; o.method = method; o.path = path; o.body = body;
    g_ops.push_back(o);
    g_op = MP5SVC_LOADING;
    if (!g_opBusy) op_pump_start();
}
void refresh_friends(bool recent);

void op_done(const Done& d, int tag) {
    OpReq cur = g_ops.empty() ? OpReq() : g_ops.front();
    if (!g_ops.empty()) g_ops.pop_front();
    g_opBusy = false;
    if (tag == OP_DELETE && d.status == 401) { drop_account(false); g_op = MP5SVC_READY; op_pump_start(); return; }
    if (d.status == 401) drop_account(true);
    if (tag == OP_ROOM_LEAVE_RECOVERY) { if (!g_ops.empty()) op_pump_start(); else g_op = MP5SVC_READY; return; }
    if (!d.ok()) {
        note_busy(d);
        /* a stale room of an earlier crash: leave it once and retry the original request */
        if ((tag == OP_ROOM_CREATE || tag == OP_ROOM_JOIN || tag == OP_ROOM_QUICK) && d.code == "in_match" && !cur.retried) {
            std::string stale = code_path(d.room.c_str());
            if (!stale.empty()) {
                cur.retried = true;
                g_ops.push_front(cur);
                OpReq lv; lv.tag = OP_ROOM_LEAVE_RECOVERY; lv.method = "POST"; lv.path = "/v1/rooms/" + stale + "/leave"; lv.body = "{}"; lv.retried = true;
                g_ops.push_front(lv);
                op_pump_start();
                return;
            }
        }
        g_op = MP5SVC_ERROR;
        set_err(sentence(d));
        if (tag == OP_ROOM_QUICK && d.code == "no_room") { set_err("There is no open room right now. Create one!"); g_errNoRoom = true; }
        if (tag == OP_ROOM_LEAVE) { clear_room(); g_op = MP5SVC_READY; }
        op_pump_start();
        return;
    }
    Json j;
    bool parsed = j.Parse(d.body.data(), d.body.size());
    int r = parsed ? j.Root() : -1;
    switch (tag) {
    case OP_RENAME: case OP_RELAY: if (parsed) apply_me(j, r); (void) save_acct(); break;
    case OP_DELETE: drop_account(false); (void) remove((acct_path() + ".bak").c_str()); break;   /* (the copy still held the key) */
    case OP_ROOM_CREATE: case OP_ROOM_JOIN: case OP_ROOM_QUICK: if (parsed) { w_room.next = 0; on_room_view(j, r); } break;
    case OP_ROOM_LEAVE: clear_room(); break;
    case OP_FRIEND: refresh_friends(false); break;
    default: break;
    }
    g_op = MP5SVC_READY;
    op_pump_start();
}

void refresh_friends(bool recent) {
    if (!g_acct.registered || pending_kind(K_FRIENDS)) return;
    if (send(K_FRIENDS, "GET", "/v1/friends", "", 0, recent ? 1 : 0)) {}
}

/* ---- register: challenge, proof of work, register ------------------------------------------------------------------------------- */
hdsvc_pow::Solver g_solver;
bool g_solving = false, g_regWaiting = false;
std::string g_powChallenge, g_regName;
int g_regRegion = 2;

void send_register() {
    std::string b = "{";
    bool first = true;
    kv_str(&b, "name", g_regName, &first);
    kv_int(&b, "region", g_regRegion, &first);
    if (g_acct.relay_only) kv_bool(&b, "relayOnly", true, &first);
    if (!g_powChallenge.empty() && g_solver.nonce[0]) {
        b += ",\"pow\":{\"challenge\":"; JsonEscapeAppend(&b, g_powChallenge.c_str());
        b += ",\"nonce\":"; JsonEscapeAppend(&b, g_solver.nonce);
        b += "}";
    }
    b += "}";
    g_regWaiting = true;
    if (!send(K_REGISTER, "POST", "/v1/register", b)) { g_op = MP5SVC_ERROR; g_regWaiting = false; }
}
void begin_pow(const Json& j, int r) {
    int bits = jint(j.GetNum(r, "bits", 0), 0, 1000);
    std::string ch = j.GetStr(r, "challenge");
    if (!bits || ch.empty()) { send_register(); return; }
    if (!g_solver.Start(ch.c_str(), bits)) { g_op = MP5SVC_ERROR; set_err("Online play is busy. Please try again later."); return; }
    g_powChallenge = ch;
    g_solving = true;
}
void solve_slice() {
    if (!g_solving) return;
    uint64_t t0 = nowms();
    int rc = 0;
    do rc = g_solver.Step(2000); while (rc == 0 && nowms() - t0 < 5);
    if (rc == 1) { g_solving = false; send_register(); }
    else if (rc < 0) { g_solving = false; g_op = MP5SVC_ERROR; set_err("Online play is busy. Please try again later."); }
}

/* ---- the party calls: playing / lost / end / (report is separate) ---------------------------------------------------------------- */
enum PartyKind { PC_PLAYING = 0, PC_LOST, PC_END };
struct PartyCall {
    int kind = PC_PLAYING;
    int state = 1;           /* 1 sending, 2 done, -1 failed */
    int attempts = 0;
    uint64_t next = 0;
    bool inflight = false;
    std::string body;        /* the JSON, with "<ID>" replaced for END by the match id at send time */
    std::string room;        /* the room this call belongs to (the account may leave it meanwhile) */
};
std::deque<PartyCall> g_party;
int g_playingState = 0, g_lostState = 0, g_endState = 0;
unsigned g_lostRemoved = 0;
int g_peekCount = 0;
uint64_t g_peekNext = 0;

void set_party_state(int kind, int s) { (kind == PC_PLAYING ? g_playingState : kind == PC_LOST ? g_lostState : g_endState) = s; }

void party_tick(uint64_t t) {
    if (g_party.empty()) return;
    PartyCall& c = g_party.front();
    if (c.inflight || t < c.next || t < g_busyUntil) return;
    if (c.room.empty()) { set_party_state(c.kind, -1); g_party.pop_front(); return; }
    std::string path = "/v1/rooms/" + c.room + (c.kind == PC_PLAYING ? "/playing" : "/lost");
    std::string body = c.body;
    if (c.kind == PC_END) {
        /* needs the match id: ask the room until it names one (the members called started, the record exists) */
        if (g_matchId.empty() || c.room != g_roomCode) {
            if (pending_kind(K_ROOM_PEEK)) return;
            if (++c.attempts > 20) { set_party_state(c.kind, -1); set_err("The party could not be reported."); g_party.pop_front(); return; }
            c.next = t + 1000u;
            send(K_ROOM_PEEK, "GET", "/v1/rooms/" + c.room, "");
            return;
        }
        path = "/v1/matches/" + g_matchId + "/end";
    }
    if (pending_kind(K_PARTY)) return;
    if (send(K_PARTY, "POST", path, body, 0, c.kind)) c.inflight = true;
    else { if (++c.attempts > 6) { set_party_state(c.kind, -1); g_party.pop_front(); } else c.next = t + 2000u; }
}

void party_done(const Done& d, int kind) {
    if (g_party.empty() || g_party.front().kind != kind) return;
    PartyCall& c = g_party.front();
    c.inflight = false;
    c.attempts++;
    if (d.ok()) {
        Json j;
        bool parsed = j.Parse(d.body.data(), d.body.size());
        int r = parsed ? j.Root() : -1;
        if (kind == PC_LOST && parsed) {
            g_lostRemoved = 0;
            const int rm = j.Get(r, "removed");
            for (int i = 0; i < j.Size(rm); i++) { int s = jint(j.Num(j.At(rm, i), -1), -1, 1000); if (s >= 0 && s < 4) g_lostRemoved |= 1u << s; }
            if (j.Has(j.Get(r, "hostSlot")) && g_room.state == MP5SVC_READY) {
                g_room.host_slot = jint(j.GetNum(r, "hostSlot", g_room.host_slot), -1, 63);
                g_room.host_epoch = jint(j.GetNum(r, "hostEpoch", g_room.host_epoch), 0, 2000000000);
                for (int i = 0; i < g_room.member_count; i++) g_room.members[i].host = g_room.members[i].slot == g_room.host_slot;
                g_room.you_host = g_room.my_slot == g_room.host_slot;
            }
            if (c.body.find("slots") == std::string::npos) clear_room();   /* "I lost every peer": removed from the room */
            else if (parsed && j.GetStr(r, "state") == "closed") clear_room();
        }
        if (kind == PC_END) { clear_room(); }   /* the room is closed on the server */
        set_party_state(kind, 2);
        g_party.pop_front();
        return;
    }
    note_busy(d);
    const bool transient = d.status == 0 || d.status == 429 || d.status == 503 ||
                           (kind == PC_PLAYING && d.status == 409 && d.code == "room_not_started") ||
                           (kind == PC_END && d.status == 409 && d.code != "match_closed");
    const int cap = (d.status == 409) ? 12 : 6;
    if (d.status == 401) drop_account(true);
    if (transient && c.attempts < cap && d.status != 401) {
        uint32_t wait = d.status == 409 ? 1500u : clamp_delay_ms(d.retryAfter * 1000.0, 3000u, 1500u, 30000u);
        c.next = nowms() + wait;
        return;
    }
    set_err(sentence(d));
    set_party_state(kind, -1);
    g_party.pop_front();
}

/* ---- reports ----------------------------------------------------------------------------------------------------------------------- */
int g_repState = 0;
char g_repErr[96];

/* ---- dispatch ------------------------------------------------------------------------------------------------------------------------ */
void send_room_watch() {
    if (g_roomCode.empty() || pending_kind(K_ROOM_WATCH)) return;
    char q[128];
    uint32_t wait = w_room.wait ? w_room.wait : 20;
    if (wait > 25) wait = 25;
    snprintf(q, sizeof q, "/v1/rooms/%s?v=%u&wait=%u", g_roomCode.c_str(), (unsigned)g_roomVersion, (unsigned)wait);
    send(K_ROOM_WATCH, "GET", q, "", wait * 1000u);
}

void dispatch(Req& rq, const Done& d) {
    const int kind = rq.kind, tag = rq.tag;
    static int trace = -1;
    if (trace < 0) trace = MP5_TEST_ENV("MP5SVC_TRACE") != 0;
    if (trace) fprintf(stderr, "[mp5svc] %s %s -> %d%s%s\n", rq.method.c_str(), rq.path.c_str(), d.status, d.code.empty() ? "" : " ", d.code.c_str());
    Json j;
    bool parsed = !d.body.empty() && j.Parse(d.body.data(), d.body.size());
    int r = parsed ? j.Root() : -1;
    if (d.ok()) g_busyUntil = 0;
    switch (kind) {
    case K_STATUS:
        if (d.ok() && parsed) { g_updateRequired = false; apply_status(j, r); } else { note_busy(d); g_status.state = MP5SVC_ERROR; set_err(sentence(d)); }
        break;
    case K_INFO:
        if (d.ok() && parsed) { g_updateRequired = false; apply_info(j, r); } else note_busy(d);
        break;
    case K_CHAL:
        if (d.ok() && parsed) begin_pow(j, r); else { note_busy(d); g_op = MP5SVC_ERROR; set_err(sentence(d)); }
        break;
    case K_REGISTER:
        g_regWaiting = false;
        if (d.ok() && parsed) {
            g_token = j.GetStr(r, "token");
            g_acct.registered = g_token.size() == 43;
            apply_me(j, r);
            g_powChallenge.clear();
            bool saved = save_acct();
            if (!g_acct.registered) { g_op = MP5SVC_ERROR; set_err("The service sent an unexpected answer."); }
            else if (!saved) { g_op = MP5SVC_ERROR; set_err("Could not save your account to the memory card."); }
            else g_op = MP5SVC_READY;
        } else if (d.status == 428 && parsed && g_powChallenge.empty()) {
            int src = j.TypeOf(j.Get(r, "error")) == Json::OBJ ? j.Get(r, "error") : r;
            begin_pow(j, src);
        } else {
            note_busy(d);
            g_op = MP5SVC_ERROR;
            if (d.code == "name_taken") set_err("That name is taken. Pick another.");
            else if (d.code == "bad_name") set_err("That name is not allowed. Pick another.");
            else set_err(sentence(d));
            g_powChallenge.clear();
        }
        break;
    case K_ROOMS:
        if (d.ok() && parsed) apply_rooms(j, r); else { note_busy(d); g_rooms.state = MP5SVC_ERROR; set_err(sentence(d)); }
        if (d.status == 401) drop_account(true);
        break;
    case K_OP: op_done(d, tag); break;
    case K_FRIENDS:
        if (d.ok() && parsed) {
            apply_friends(j, r);
            if (tag == 1) send(K_RECENT, "GET", "/v1/friends/recent", "");
        } else if (d.status == 401) drop_account(true);
        else { note_busy(d); if (g_friends.state != MP5SVC_READY) { g_friends.state = MP5SVC_ERROR; set_err(sentence(d)); } }
        break;
    case K_RECENT:
        if (d.ok() && parsed) apply_recent(j, r);
        break;
    case K_ROOM_WATCH:
        if (d.ok() && parsed) {
            on_room_view(j, r);
            pace(&w_room, j, r, j.Has(j.Get(r, "changed")) && !j.GetBool(r, "changed", true), nowms() - rq.t0);
        } else if (d.status == 404 || d.status == 410 || (d.status == 403 && (d.code == "banned" || d.code == "kicked" || d.code == "not_member"))) {
            note_room_gone(d.status == 403 ? "kicked" : "closed");
        } else if (d.status == 401) drop_account(true);
        else {
            note_busy(d);
            w_room.next = nowms() + jitter_pct20(clamp_delay_ms(d.retryAfter * 1000.0, d.status == 0 ? 1500u : 3000u, 500u, 60000u));
        }
        break;
    case K_ROOM_PEEK:
        if (d.ok() && parsed) {
            /* only the match id and a closed room matter while a party runs: do not let a peek rewrite the lobby view of a member who is mid-party */
            const std::string st = j.GetStr(r, "state");
            if (st == "closed" || st == "expired") { if (g_party.empty() || g_party.front().kind != PC_END) note_room_gone(j.GetStr(r, "closedReason")); }
            else on_room_view(j, r);
        } else if (d.status == 401) drop_account(true);
        else note_busy(d);
        break;
    case K_PARTY: party_done(d, tag); break;
    case K_REPORT:
        if (d.ok()) g_repState = 2;
        else { g_repState = -1; copy(g_repErr, sizeof g_repErr, d.status == 429 ? std::string("You have already sent the most reports allowed today.") : sentence(d)); note_busy(d); }
        break;
    default: break;
    }
}

void pump_all() {
    for (Req& rq : g_req) {
        if (!rq.h) continue;
        HttpResponse resp;
        int pr = HttpPoll(rq.h, &resp);
        if (pr == 0) {
            /* a held poll gives way to a request that is waiting for the one HTTPS worker */
            if (rq.holdMs && HttpOthersWaiting(rq.h)) {
                HttpCancel(rq.h); rq.h = 0; int k = rq.kind; rq.kind = K_NONE;
                if (k == K_ROOM_WATCH) w_room.next = nowms() + 400;
            } else if (nowms() - rq.t0 > (rq.holdMs ? rq.holdMs + 40000u : 60000u)) {
                HttpCancel(rq.h);
                Done d; d.status = 0; d.text = "The online service did not answer.";
                Req c = rq; rq.h = 0; rq.kind = K_NONE; c.h = 0;
                dispatch(c, d);
            }
            continue;
        }
        Req c = rq;
        rq.h = 0; rq.kind = K_NONE;
        if (pr < 0) { Done d; d.status = 0; d.text = "The online service did not answer."; dispatch(c, d); continue; }
        Done d = make_done(resp);
        if (d.status == 426 || d.code == "update_required") { g_updateRequired = true; set_err(sentence(d)); }
        dispatch(c, d);
    }
}

void watch_tick() {
    uint64_t t = nowms();
    if (!g_acct.registered) return;
    if (!g_matchActive) {
        if (w_room.on && !g_roomCode.empty() && t >= w_room.next && !pending_kind(K_ROOM_WATCH)) send_room_watch();
        if (w_friends.on && t >= w_friends.next && t >= g_busyUntil) { refresh_friends(false); w_friends.next = t + jitter_pct20(45000u); }
    }
    party_tick(t);
    if (!g_opBusy && !g_ops.empty()) op_pump_start();
}

void init_once() {
    if (g_inited) return;
    g_inited = true;
    if (const char* e = MP5_TEST_ENV("MP5SVC_URL")) if (*e) { C.base = e; while (!C.base.empty() && C.base.back() == '/') C.base.pop_back(); }
    load_acct();
    memset(g_err, 0, sizeof g_err);
}
bool need_acct() {
    if (!g_inited) init_once();
    if (g_acct.registered) return true;
    if (!acct_readable()) return false;
    if (g_acct.registered) return true;
    g_op = MP5SVC_ERROR; set_err("Register an online name first.");
    return false;
}
std::string room_path(const char* suffix) {
    return g_roomCode.empty() ? std::string() : ("/v1/rooms/" + g_roomCode + suffix);
}
void refresh_keep_awake() {
    g_keepAwake.store((g_matchActive || (g_room.state == MP5SVC_READY && !g_roomCode.empty())) ? 1 : 0, std::memory_order_release);
}
void friend_op(const char* path, const char* code, const char* extraKey = 0, const std::string& extra = "") {
    if (!need_acct() || !code) return;
    std::string c = code_path(code);
    if (c.empty()) { g_op = MP5SVC_ERROR; set_err("That is not a connect code."); return; }
    std::string b = "{"; bool f = true;
    kv_str(&b, "code", c, &f);
    if (extraKey) kv_str(&b, extraKey, extra, &f);
    b += "}";
    op_add(OP_FRIEND, "POST", path, b);
}

} // namespace

/* ======================================================================================================== the interface */
extern "C" {

void mp5svc_configure(const char* base_url, const char* app_version, const char* build_hex, const char* data_dir) {
    if (base_url && *base_url) { C.base = base_url; while (!C.base.empty() && C.base.back() == '/') C.base.pop_back(); }
    if (const char* e = MP5_TEST_ENV("MP5SVC_URL")) if (*e) { C.base = e; while (!C.base.empty() && C.base.back() == '/') C.base.pop_back(); }
    if (app_version && *app_version) C.app = app_version;
    if (build_hex && *build_hex) C.build = build_hex;
    if (data_dir && *data_dir) C.dir = data_dir;
    for (Req& r : g_req) if (r.h) { HttpCancel(r.h); r.h = 0; r.kind = K_NONE; }
    g_ops.clear(); g_opBusy = false; g_party.clear();
    g_acctUnread = false;
    g_inited = false;      /* reload the account for the new address */
    g_token.clear(); memset(&g_acct, 0, sizeof g_acct); g_acct.region = 2;
    memset(&g_status, 0, sizeof g_status); memset(&g_rooms, 0, sizeof g_rooms); memset(&g_friends, 0, sizeof g_friends);
    clear_room();
    g_busyUntil = 0; g_updateRequired = false; g_matchActive = false; g_haveInfo = false;
    g_op = MP5SVC_IDLE; g_playingState = g_lostState = g_endState = 0; g_repState = 0; g_solving = false; g_regWaiting = false;
    g_notices.clear(); g_toast.clear(); g_seenInvite.clear(); w_friends.on = false;
    init_once();
}
void mp5svc_set_build(const char* build_hex) { C.build = build_hex ? build_hex : ""; }
const char* mp5svc_build_hex(void) { return C.build.c_str(); }
uint32_t mp5svc_build_fingerprint(void) {
    uint32_t h = 2166136261u;
    for (const char* s = C.build.c_str(); *s; s++) { h ^= (uint8_t)*s; h *= 16777619u; }
    return h ? h : 1u;
}
void mp5svc_pump(void) {
    if (!g_inited) init_once();
    solve_slice();
    pump_all();
    watch_tick();
    refresh_keep_awake();
}
void mp5svc_shutdown(void) {
    for (Req& r : g_req) if (r.h) { HttpCancel(r.h); r.h = 0; r.kind = K_NONE; }
    g_keepAwake.store(0, std::memory_order_release);
    if (g_inited && g_acct.registered) save_acct();
}
bool mp5svc_update_required(void) { return g_updateRequired; }
bool mp5svc_keep_awake_active(void) { return g_keepAwake.load(std::memory_order_acquire) != 0; }

void mp5svc_status_request(void) {
    if (!g_inited) init_once();
    if (pending_kind(K_STATUS)) return;
    g_status.state = MP5SVC_LOADING;
    if (!send(K_STATUS, "GET", "/v1/status", "")) g_status.state = MP5SVC_ERROR;
    if (!g_haveInfo && !pending_kind(K_INFO) && nowms() - g_infoAt > 8000) { send(K_INFO, "GET", "/v1/info", ""); g_infoAt = nowms(); }
}
const Mp5SvcStatus* mp5svc_status(void) { if (!g_inited) init_once(); return &g_status; }

const Mp5SvcAccount* mp5svc_account(void) { if (!g_inited) init_once(); return &g_acct; }
void mp5svc_register(const char* name) {
    if (!g_inited) init_once();
    if (g_opBusy || g_regWaiting || g_solving || pending_kind(K_CHAL)) return;
    if (!acct_readable()) return;
    if (g_acct.registered) { g_op = MP5SVC_READY; return; }
    g_regName = name ? name : "";
    if (g_regName.size() < 2) { g_op = MP5SVC_ERROR; set_err("A name needs at least 2 characters."); return; }
    if (g_regName.size() > 10) { g_op = MP5SVC_ERROR; set_err("A name can have at most 10 characters."); return; }
    if (mp_nf::Reason(g_regName.c_str(), g_regName.size())) { g_op = MP5SVC_ERROR; set_err("That name is not allowed. Pick another."); return; }
    g_regRegion = g_acct.region ? g_acct.region : 2;
    g_powChallenge.clear();
    g_solver.nonce[0] = 0;
    g_op = MP5SVC_LOADING;
    if (!send(K_CHAL, "GET", "/v1/register/challenge", "")) g_op = MP5SVC_ERROR;
}
void mp5svc_rename(const char* name) {
    if (!need_acct()) return;
    if (!name || strlen(name) < 2 || strlen(name) > 10 || mp_nf::Reason(name, strlen(name))) { g_op = MP5SVC_ERROR; set_err("That name is not allowed. Pick another."); return; }
    std::string b = "{"; bool f = true; kv_str(&b, "name", name, &f); b += "}";
    op_add(OP_RENAME, "PUT", "/v1/me", b);
}
void mp5svc_set_relay_only(bool on) {
    if (!need_acct()) return;
    std::string b = "{"; bool f = true; kv_bool(&b, "relayOnly", on, &f); b += "}";
    g_acct.relay_only = on;
    op_add(OP_RELAY, "PUT", "/v1/me", b);
}
void mp5svc_set_input_delay(int frames) { if (!g_inited) init_once(); g_acct.input_delay = frames < 0 ? 0 : frames > 8 ? 8 : frames; if (g_acct.registered) save_acct(); }
void mp5svc_delete_account(void) { if (need_acct()) op_add(OP_DELETE, "DELETE", "/v1/account", ""); }
int mp5svc_name_filtered(const char* utf8) { return utf8 && mp_nf::Reason(utf8, strlen(utf8)) ? 1 : 0; }
Mp5SvcState mp5svc_op(void) { return g_op; }
const char* mp5svc_error(void) { return g_err[0] ? g_err : "Something went wrong."; }
int mp5svc_op_failed(void) { return g_op == MP5SVC_ERROR; }
bool mp5svc_busy(void) { return g_opBusy || !g_ops.empty() || g_solving || g_regWaiting || pending_kind(K_CHAL); }

void mp5svc_rooms_request(int mode, bool open_only) {
    if (!need_acct()) { g_rooms.state = MP5SVC_ERROR; return; }
    if (pending_kind(K_ROOMS)) return;
    g_rooms.state = MP5SVC_LOADING;
    std::string q = "/v1/rooms/public?compatible=1";
    if (mode == MP5SVC_MODE_PARTY || mode == MP5SVC_MODE_MINIGAME) q += std::string("&mode=") + mode_name(mode);
    if (open_only) q += "&open=1";
    if (!send(K_ROOMS, "GET", q, "")) g_rooms.state = MP5SVC_ERROR;
}
const Mp5SvcRooms* mp5svc_rooms(void) { return &g_rooms; }

void mp5svc_room_create(const Mp5SvcRoomCreate* c) {
    if (!need_acct() || !c) return;
    int maxp = c->max_players >= 2 && c->max_players <= 4 ? c->max_players : 4;
    int mode = c->mode == MP5SVC_MODE_MINIGAME ? MP5SVC_MODE_MINIGAME : MP5SVC_MODE_PARTY;
    std::string ruleset = c->ruleset[0] ? c->ruleset : "party";
    if (!is_ruleset_token(ruleset)) { g_op = MP5SVC_ERROR; set_err("The party settings could not be shared. Update the game."); return; }
    std::string b = "{"; bool f = true;
    if (c->name[0]) kv_str(&b, "name", c->name, &f);
    kv_str(&b, "visibility", vis_name(c->visibility), &f);
    kv_str(&b, "mode", mode_name(mode), &f);
    kv_int(&b, "maxPlayers", maxp, &f);
    kv_str(&b, "ruleset", ruleset, &f);
    b += "}";
    op_add(OP_ROOM_CREATE, "POST", "/v1/rooms", b);
}
void mp5svc_room_join(const char* code) {
    if (!need_acct() || !code) return;
    std::string c = code_path(code);
    if (c.size() < 4) { g_op = MP5SVC_ERROR; set_err("A room code has 6 letters and numbers."); return; }
    std::string b = "{"; bool f = true; kv_str(&b, "code", c, &f); b += "}";
    op_add(OP_ROOM_JOIN, "POST", "/v1/rooms/join", b);
}
void mp5svc_room_quick(int mode) {
    if (!need_acct()) return;
    std::string b = "{"; bool f = true;
    if (mode == MP5SVC_MODE_PARTY || mode == MP5SVC_MODE_MINIGAME) kv_str(&b, "mode", mode_name(mode), &f);
    b += "}";
    op_add(OP_ROOM_QUICK, "POST", "/v1/quick/room", b);
}
bool mp5svc_error_is_no_room(void) { return g_op == MP5SVC_ERROR && g_errNoRoom; }
bool mp5svc_call(const char* code) {
    if (!need_acct() || !code || !*code) return false;
    std::string c = code_path(code);
    if (c.empty()) { g_op = MP5SVC_ERROR; set_err("That is not a connect code."); return false; }
    std::string b = "{"; bool f = true; kv_str(&b, "code", c, &f); b += "}";
    op_add(OP_ROOM_JOIN, "POST", "/v1/call", b);
    return true;
}
void mp5svc_room_leave(void) {
    if (g_roomCode.empty()) { clear_room(); return; }
    std::string path = room_path("/leave");
    clear_room();
    if (!path.empty()) op_add(OP_ROOM_LEAVE, "POST", path, "{}");
}
void mp5svc_hangup(void) { mp5svc_room_leave(); }
void mp5svc_room_kick(int slot) {
    std::string path = room_path("/kick");
    if (path.empty() || slot < 0 || slot > 3) return;
    op_add(OP_ROOM_KICK, "POST", path, "{\"slot\":" + std::to_string(slot) + "}");
    w_room.next = 0;
}
const Mp5SvcRoomView* mp5svc_room(void) { return &g_room; }
bool mp5svc_notice_take(char* out, int out_size) {
    if (g_notices.empty()) return false;
    snprintf(out, (size_t)out_size, "%s", g_notices.front().c_str());
    g_notices.pop_front();
    return true;
}
const char* mp5svc_room_code(void) { return g_roomCode.c_str(); }
const char* mp5svc_match_id(void) { return g_matchId.c_str(); }
const char* mp5svc_room_ruleset(void) { return g_room.ruleset; }
int mp5svc_room_player_count(void) { return g_room.member_count; }

void mp5svc_friends_request(void) {
    if (!need_acct()) { g_friends.state = MP5SVC_ERROR; return; }
    if (g_friends.state != MP5SVC_READY) g_friends.state = MP5SVC_LOADING;
    refresh_friends(true);
}
void mp5svc_friends_watch(bool on) {
    if (!g_inited) init_once();
    w_friends.on = on && g_acct.registered;
    w_friends.next = nowms() + 45000u;
}
const Mp5SvcFriends* mp5svc_friends(void) { return &g_friends; }
void mp5svc_friend_add(const char* code) { friend_op("/v1/friends/add", code); }
void mp5svc_friend_accept(const char* code) { friend_op("/v1/friends/add", code); }
void mp5svc_friend_decline(const char* code) { friend_op("/v1/friends/decline", code); }
void mp5svc_friend_remove(const char* code) { friend_op("/v1/friends/remove", code); }
void mp5svc_friend_block(const char* code) { friend_op("/v1/friends/block", code); }
void mp5svc_friend_invite(const char* code) {
    if (g_roomCode.empty()) friend_op("/v1/friends/invite", code);
    else friend_op("/v1/friends/invite", code, "room", g_roomCode);
}
void mp5svc_friend_set_status(const char* text) {
    if (!need_acct()) return;
    std::string clean;
    for (const char* p = text ? text : ""; *p && clean.size() < 40; ++p) if (*p >= 32 && *p < 127) clean += *p;
    std::string b = "{"; bool f = true; kv_str(&b, "text", clean, &f); b += "}";
    op_add(OP_FRIEND, "POST", "/v1/friends/status", b);
}
bool mp5svc_toast_take(char* out, int out_size, char* room_out) {
    if (g_toast.empty()) return false;
    snprintf(out, (size_t)out_size, "%s", g_toast.c_str());
    if (room_out) snprintf(room_out, 8, "%s", g_toastRoom.c_str());
    g_toast.clear(); g_toastRoom.clear();
    return true;
}

void mp5svc_set_match_active(bool on) {
    g_matchActive = on;
    g_peekCount = 0; g_peekNext = 0;
    if (!on) w_room.next = 0;
    refresh_keep_awake();
}
bool mp5svc_match_active(void) { return g_matchActive; }

bool mp5svc_playing(int lease_sec) {
    if (!g_acct.registered || g_roomCode.empty()) return false;
    PartyCall c; c.kind = PC_PLAYING; c.room = g_roomCode;
    c.body = "{";
    if (lease_sec > 0) {
        if (lease_sec < 60) lease_sec = 60;
        if (lease_sec > g_leaseMax) lease_sec = g_leaseMax;
        c.body += "\"leaseSec\":" + std::to_string(lease_sec);
    }
    c.body += "}";
    g_party.push_back(c);
    g_playingState = 1;
    return true;
}
int mp5svc_playing_state(void) { return g_playingState; }
bool mp5svc_lost(unsigned slots_mask) {
    if (!g_acct.registered || g_roomCode.empty()) return false;
    PartyCall c; c.kind = PC_LOST; c.room = g_roomCode;
    if (slots_mask == 0) c.body = "{}";
    else {
        c.body = "{\"slots\":[";
        bool first = true;
        for (int s = 0; s < 4; s++) if (slots_mask & (1u << s)) { if (!first) c.body += ','; first = false; c.body += std::to_string(s); }
        c.body += "]}";
    }
    g_party.push_back(c);
    g_lostState = 1;
    return true;
}
int mp5svc_lost_state(void) { return g_lostState; }
unsigned mp5svc_lost_removed(void) { return g_lostRemoved; }
bool mp5svc_end(int turns, int board, int mode, int frames, const char* digest_hex, const char* result) {
    if (!g_acct.registered || g_roomCode.empty() || !digest_hex || !result) return false;
    std::string dg = digest_hex, rs = result;
    if (!is_hex(dg, 8, 64) || !(rs == "ok" || rs == "desync" || rs == "lost")) return false;
    turns = turns < 0 ? 0 : turns > 99 ? 99 : turns;
    board = board < -1 ? -1 : board > 255 ? 255 : board;
    if (frames < 0) frames = 0;
    PartyCall c; c.kind = PC_END; c.room = g_roomCode;
    c.body = "{"; bool f = true;
    kv_int(&c.body, "turns", turns, &f);
    kv_int(&c.body, "board", board, &f);
    kv_str(&c.body, "mode", mode_name(mode), &f);
    kv_int(&c.body, "frames", frames, &f);
    kv_str(&c.body, "digest", dg, &f);
    kv_str(&c.body, "result", rs, &f);
    c.body += "}";
    g_party.push_back(c);
    g_endState = 1;
    return true;
}
int mp5svc_end_state(void) { return g_endState; }

int mp5svc_report_problem(const char* note, const char* log, const char* events, const char* conn) {
    if (!g_inited) init_once();
    if (!g_acct.registered || g_repState == 1) return -1;
    std::string l = log ? log : "", e = events ? events : "";
    if (l.size() > 24000) l = l.substr(l.size() - 24000);
    if (e.size() > 16000) e = e.substr(e.size() - 16000);
    std::string b;
    for (int guard = 0; guard < 20; guard++) {   /* the server takes 48 KiB of JSON; newlines and quotes double in JSON: cut the OLDEST part of the log until it fits (P6) */
        b = "{"; bool f = true;
        kv_int(&b, "v", 1, &f);
        kv_str(&b, "app", trim(C.app, 24), &f);
        if (is_hex(C.build, 8, 64)) kv_str(&b, "build", C.build, &f);
        kv_str(&b, "note", trim(note ? note : "", 400), &f);
        if (!l.empty()) kv_str(&b, "log", l, &f);
        if (!e.empty()) kv_str(&b, "events", e, &f);
        if (conn && *conn) kv_str(&b, "conn", trim(conn, 1200), &f);
        b += "}";
        if (b.size() <= 47000 || l.size() < 1000) break;
        l = l.substr(l.size() / 10);
    }
    g_repState = 1; g_repErr[0] = 0;
    if (!send(K_REPORT, "POST", "/v1/report", b)) { g_repState = -1; snprintf(g_repErr, sizeof g_repErr, "%s", g_err); return -1; }
    return 0;
}
int mp5svc_report_state(void) { return g_repState; }
const char* mp5svc_report_error(void) { return g_repErr; }

bool mp5svc_prepare_transport(void) {
    if (!g_inited) init_once();
    if (!g_acct.registered || g_token.empty()) return false;
    NpNetConfigureService(C.base.c_str(), g_token.c_str(), C.app.c_str(), C.build.c_str());
    return true;
}
const char* mp5svc_account_name(void) { return mp5svc_account()->name; }   /* (loads the account: Online Settings can be opened before the Online page) */
void mp5svc_account_options(int* relay_only, int* input_delay) {
    if (relay_only) *relay_only = g_acct.relay_only ? 1 : 0;
    if (input_delay) *input_delay = g_acct.input_delay;
}

} // extern "C"

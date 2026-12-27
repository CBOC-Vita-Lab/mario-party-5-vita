/* M5-3 wire fuzzing of the online service client (port/net/mp5svc.cpp): every HTTP answer the Worker can send (status line + JSON body) is fed to the real
 * client code through a fake NpNet HTTP layer, in the order its requests are made; the account file the client loads from the memory card is fuzzed too.
 * Input = [flags][acct_len][acct bytes][ops...]; op = [api][alen][arg bytes][nresp] then nresp x ([tag][status u16][blen u16][body bytes]).
 * A queued answer is handed to the first request whose category matches its tag (0 = any). Time is virtual (1 ms per clock read, 40 ms per pump). */
#include "fuzz_common.h"
#include "mp5svc.h"
#include "vlink/online/np_http.h"
#include "vlink/online/np_net.h"
#include "vlink/online/np_online_api.h"

#include <sys/stat.h>
#include <deque>
#include <map>
#include <tuple>

/* ---- virtual clock, transport hand-over stub, fake HTTP ------------------------------------------------------------------------------ */
static uint64_t g_ms = 100000;
namespace NpNet { uint64_t SteadyNowMs(void*) { return g_ms++; } }
extern "C" void NpNetConfigureService(const char*, const char*, const char*, const char*) {}

struct Ans { int tag; int status; std::string body; };
static std::deque<Ans> g_ans;
struct Pend { std::string path; };
static std::map<int, Pend> g_pend;
static int g_next_h = 1;
static int cat_of(const std::string& p) {
    if (p.find("/status") != std::string::npos) return 1;
    if (p.find("/info") != std::string::npos) return 2;
    if (p.find("challenge") != std::string::npos) return 3;
    if (p.find("/register") != std::string::npos) return 4;
    if (p.find("/rooms/public") != std::string::npos) return 5;
    if (p.find("/friends") != std::string::npos) return 7;
    if (p.find("/playing") != std::string::npos || p.find("/lost") != std::string::npos || p.find("/end") != std::string::npos) return 8;
    if (p.find("/report") != std::string::npos) return 9;
    return 6;
}
namespace NpNet {
int HttpStart(const char*, const std::string& url, const std::string&, const std::vector<std::string>&, uint32_t, std::string* err) {
    if (g_pend.size() > 12) { if (err) *err = "table full"; return 0; }
    size_t k = url.find("/v1/"); int h = g_next_h++; g_pend[h].path = k == std::string::npos ? url : url.substr(k); return h;
}
int HttpStart(const char* m, const std::string& url, const std::string& b, const std::vector<std::string>& hd, uint32_t t, uint32_t, std::string* err) { return HttpStart(m, url, b, hd, t, err); }
int HttpPoll(int h, HttpResponse* out) {
    auto it = g_pend.find(h);
    if (it == g_pend.end()) return -1;
    int c = cat_of(it->second.path);
    for (auto a = g_ans.begin(); a != g_ans.end(); ++a) {
        if (a->tag != 0 && a->tag != c) continue;
        if (a->status < 0) { out->error = 1; out->status = 0; out->text = a->body; } else { out->error = 0; out->status = a->status; out->body = a->body; }
        g_ans.erase(a); g_pend.erase(it); return 1;
    }
    return 0;
}
void HttpCancel(int h) { g_pend.erase(h); }
bool HttpOthersWaiting(int) { return false; }
void HttpFire(const char*, const std::string&, const std::string&, const std::vector<std::string>&, uint32_t) {}
unsigned HttpFireDropped() { return 0; }
void HttpPump() {}
}

static const char* kDir = "/tmp/mp5fuzz_svc_dir";

static void pump_n(int n) { for (int i = 0; i < n; i++) { g_ms += 40; mp5svc_pump(); } }

static void fuzz_one(const uint8_t* d, size_t n) {
    if (n < 2) return;
    g_ans.clear(); g_pend.clear(); g_next_h = 1; g_ms = 100000;
    size_t alen = d[1]; if (alen > n - 2) alen = n - 2;
    static bool made = false;
    if (!made) { made = true; mkdir(kDir, 0755); }
    for (const char* f : {"online.dat", "online.dat.bak", "online.dat.tmp"}) { char p[256]; snprintf(p, sizeof p, "%s/%s", kDir, f); unlink(p); }
    if (d[0] & 1) { char p[256]; snprintf(p, sizeof p, "%s/online.dat", kDir); if (FILE* f = fopen(p, "wb")) { fwrite(d + 2, 1, alen, f); fclose(f); } }
    mp5svc_configure("http://fuzz.invalid", "1.0", "4d50350000a1", kDir);
    size_t pos = 2 + alen;
    char tmp[512];
    int guard = 0;
    while (pos + 3 <= n && guard++ < 200) {
        int api = d[pos] % 34; size_t al = d[pos + 1]; int nresp = d[pos + 2] & 7; pos += 3;
        if (al > n - pos) al = n - pos;
        std::string arg((const char*)d + pos, al); pos += al;
        for (int i = 0; i < nresp && pos + 5 <= n; i++) {
            Ans a; a.tag = d[pos] % 10; int st = d[pos + 1] | d[pos + 2] << 8; size_t bl = d[pos + 3] | (d[pos + 4] & 3) << 8; pos += 5;
            a.status = (d[pos - 5] & 0x80) ? -1 : st % 1000; if (bl > n - pos) bl = n - pos;
            a.body.assign((const char*)d + pos, bl); pos += bl; g_ans.push_back(a);
        }
        const char* a = arg.c_str();
        switch (api) {
        case 0: mp5svc_status_request(); break;
        case 1: mp5svc_register(a); break;
        case 2: mp5svc_rooms_request(((int)al % 5) - 1, (al & 1) != 0); break;
        case 3: { Mp5SvcRoomCreate c; memset(&c, 0, sizeof c); snprintf(c.name, sizeof c.name, "%s", a); c.visibility = (int)al % 4; c.mode = (int)(al / 4) % 5; c.max_players = (int)al % 7 - 1; snprintf(c.ruleset, sizeof c.ruleset, "%s", a + (al > 3 ? 3 : 0)); mp5svc_room_create(&c); break; }
        case 4: mp5svc_room_join(a); break;
        case 5: mp5svc_room_quick((int)al % 5 - 1); break;
        case 6: (void)mp5svc_call(a); break;
        case 7: mp5svc_room_leave(); break;
        case 8: mp5svc_room_kick((int)al % 6 - 1); break;
        case 9: mp5svc_friends_request(); break;
        case 10: mp5svc_friends_watch((al & 1) != 0); break;
        case 11: mp5svc_friend_add(a); break;
        case 12: mp5svc_friend_accept(a); break;
        case 13: mp5svc_friend_decline(a); break;
        case 14: mp5svc_friend_remove(a); break;
        case 15: mp5svc_friend_block(a); break;
        case 16: mp5svc_friend_invite(a); break;
        case 17: mp5svc_friend_set_status(a); break;
        case 18: mp5svc_set_match_active((al & 1) != 0); break;
        case 19: (void)mp5svc_playing((int)al * 100 - 50); break;
        case 20: (void)mp5svc_lost((unsigned)al); break;
        case 21: (void)mp5svc_end((int)al, (int)al - 3, (int)al % 5, (int)al * 1000, a, al & 1 ? "ok" : a); break;
        case 22: (void)mp5svc_report_problem(a, a, a, a); break;
        case 23: mp5svc_rename(a); break;
        case 24: mp5svc_set_relay_only((al & 1) != 0); break;
        case 25: mp5svc_set_input_delay((int)al - 5); break;
        case 26: mp5svc_delete_account(); break;
        case 27: (void)mp5svc_name_filtered(a); break;
        case 28: (void)mp5svc_notice_take(tmp, (int)al % 600 - 20 > 0 && (int)al % 600 - 20 < (int)sizeof tmp ? (int)al % 600 - 20 : (int)sizeof tmp); break;
        case 29: { char room[8]; (void)mp5svc_toast_take(tmp, (int)sizeof tmp, (al & 1) ? room : NULL); break; }
        case 30: mp5svc_set_build(a); (void)mp5svc_build_fingerprint(); break;
        case 31: (void)mp5svc_prepare_transport(); { int r, dl; mp5svc_account_options(&r, &dl); } break;
        case 32: g_ms += (uint64_t)al * 1000; break;
        default: mp5svc_hangup(); break;
        }
        pump_n(1 + (int)(al & 3));
        /* read every view the pages read */
        (void)mp5svc_status(); (void)mp5svc_rooms(); (void)mp5svc_room(); (void)mp5svc_friends(); (void)mp5svc_account(); (void)mp5svc_op(); (void)mp5svc_error();
        (void)mp5svc_busy(); (void)mp5svc_room_code(); (void)mp5svc_match_id(); (void)mp5svc_room_ruleset(); (void)mp5svc_room_player_count();
        (void)mp5svc_playing_state(); (void)mp5svc_lost_state(); (void)mp5svc_lost_removed(); (void)mp5svc_end_state(); (void)mp5svc_report_state(); (void)mp5svc_report_error();
        (void)mp5svc_update_required(); (void)mp5svc_keep_awake_active(); (void)mp5svc_account_name(); (void)mp5svc_match_active(); (void)mp5svc_error_is_no_room();
    }
    pump_n(40);
    mp5svc_shutdown();
}

/* ---- seeds: a registration, a room, friends, a party, real-looking answers ---------------------------------------------------------------- */
static void op(Bytes& in, int api, const std::string& arg, std::initializer_list<std::tuple<int, int, std::string>> ans) {
    in.push_back((uint8_t)api); in.push_back((uint8_t)arg.size()); in.push_back((uint8_t)ans.size());
    in.insert(in.end(), arg.begin(), arg.end());
    for (auto& a : ans) {
        in.push_back((uint8_t)std::get<0>(a)); in.push_back((uint8_t)std::get<1>(a)); in.push_back((uint8_t)(std::get<1>(a) >> 8));
        in.push_back((uint8_t)std::get<2>(a).size()); in.push_back((uint8_t)(std::get<2>(a).size() >> 8));
        in.insert(in.end(), std::get<2>(a).begin(), std::get<2>(a).end());
    }
}
static std::vector<Bytes> make_seeds(void) {
    const std::string room = "{\"code\":\"ABC234\",\"state\":\"open\",\"name\":\"R\",\"mode\":\"party\",\"visibility\":\"public\",\"maxPlayers\":4,\"ruleset\":\"party\",\"version\":3,\"role\":\"host\",\"slot\":0,\"hostSlot\":0,\"hostEpoch\":1,\"matchId\":\"m1\",\"members\":[{\"slot\":0,\"name\":\"Ann\",\"code\":\"1234-5678\",\"host\":true,\"link\":\"ok\"},{\"slot\":1,\"name\":\"Bob\",\"code\":\"2345-6789\",\"link\":\"quiet\"}],\"peers\":[{\"steer\":{\"relay\":false}}],\"nextWaitSec\":20,\"nextPollMs\":2000,\"heldMs\":1500,\"changed\":true}";
    const std::string me = "{\"token\":\"0123456789012345678901234567890123456789012\",\"name\":\"Ann\",\"code\":\"1234-5678\",\"region\":2,\"relayOnly\":false}";
    const std::string acct = "{\"token\":\"0123456789012345678901234567890123456789012\",\"name\":\"Ann\",\"code\":\"1234-5678\",\"base\":\"http://fuzz.invalid\",\"relayOnly\":false}";
    const std::string rooms = "{\"total\":2,\"rooms\":[{\"code\":\"ABC234\",\"name\":\"R\",\"host\":{\"name\":\"H\",\"code\":\"1234-5678\"},\"state\":\"open\",\"ruleset\":\"party\",\"mode\":\"party\",\"players\":{\"n\":1,\"max\":4},\"pingMs\":40,\"full\":false,\"joinable\":true,\"compatible\":true}]}";
    const std::string fr = "{\"friends\":[{\"name\":\"F\",\"code\":\"2345-6789\",\"status\":\"hi\",\"presence\":{\"state\":\"room\",\"room\":\"ABC234\"}}],\"requestsReceived\":[{\"name\":\"Q\",\"code\":\"3456-7890\"}],\"invites\":[{\"from\":{\"name\":\"N\",\"code\":\"2345-6789\"},\"room\":\"ABC234\",\"ageSec\":3,\"call\":true}],\"blocked\":[]}";
    const std::string st = "{\"ok\":true,\"maintenance\":false,\"message\":\"m\",\"rooms\":{\"public\":1,\"open\":1},\"kill\":[\"turn\"]}";
    const std::string err = "{\"error\":{\"code\":\"room_full\",\"message\":\"full\",\"retryAfterSec\":2}}";
    const std::string chal = "{\"challenge\":\"abc123def\",\"bits\":8}";
    std::vector<Bytes> seeds;
    for (int withfile = 0; withfile < 2; withfile++) {
        Bytes in = {(uint8_t)withfile, (uint8_t)(withfile ? acct.size() : 0)};
        if (withfile) in.insert(in.end(), acct.begin(), acct.end());
        op(in, 0, "", {{1, 200, st}}); op(in, 31, "", {});
        if (!withfile) op(in, 1, "Ann", {{3, 200, chal}, {4, 200, me}});
        op(in, 2, "", {{5, 200, rooms}}); op(in, 3, "My room", {{6, 200, room}}); op(in, 4, "ABC234", {{6, 429, err}, {6, 200, room}});
        op(in, 9, "", {{7, 200, fr}, {7, 200, "{\"players\":[{\"name\":\"P\",\"code\":\"3456-7890\"}]}"}}); op(in, 16, "2345-6789", {{6, 200, "{}"}});
        op(in, 18, "\1", {}); op(in, 19, "x", {{8, 200, "{}"}}); op(in, 20, "\3", {{8, 200, room}}); op(in, 21, "0123abcd", {{6, 200, room}, {8, 200, "{}"}});
        op(in, 22, "report", {{9, 200, "{}"}}); op(in, 5, "", {{6, 404, err}}); op(in, 8, "\1", {{6, 403, err}});
        op(in, 32, "\3", {{0, 500, "{"}, {0, -1, "net down"}, {0, 426, "{\"error\":{\"code\":\"update_required\",\"message\":\"upd\"}}"}});
        seeds.push_back(in);
    }
    return seeds;
}

int main(int argc, char** argv) { return fuzz_main(argc, argv, "svc", fuzz_one, make_seeds()); }

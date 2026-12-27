/* The engine (mp5net_core.cpp) against one console of the party that does not play by the rules: names with control codes, datagrams in another console's name,
 * a guest that wants the host out.  The other consoles are the mocks of fuzz_net_env.h.  port/net/tests/sec_unit.sh */
#include "fuzz_common.h"
#include "fuzz_net_env.h"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s line %d: %s\n", g_test, __LINE__, #c); fails++; } } while (0)
static const char* g_test = "";
enum { P_REL_ = 2, P_PING_ = 6, P_REJECT_ = 8, P_DROPPED_ = 9, R_WELCOME_ = 1, R_BYE_ = 5, R_QUERY_ = 9, R_DROP_ = 11, R_APP_ = 0x10 };
static int g_hostchg = 0, g_talk = -1;   /* g_talk: that mock pings while the engine waits, but sends no pads */
static void ev(int e, int, void*) { if (e == MP5NET_EV_HOST_CHANGED) g_hostchg++; }

static void talk_service(void);
static void start(const char* name, int proof) {
    g_test = name; g_proof = proof; g_ids.clear(); g_hostchg = 0;
    for (int i = 0; i < 4; i++) g_ids[mock_addr(i).ip] = mock_id(i);
    mocks_reset(); mp5net_shutdown();
    Mp5netConfig c = base_cfg(1); c.drop_ms = 4000; c.transport = 0;
    Mp5netCallbacks cb; cb.on_event = ev; cb.on_stall = on_stall_cb; cb.ud = NULL;
    if (mp5net_init(&c, &cb) != 0) abort();
    g_service_hook = talk_service;
}
/* this console joins as `me`, the others are mocks; into the lockstep */
static void party(const char* name, int proof, int me) {
    start(name, proof);
    HdnetAddr h = mock_addr(0); g_sess_in = 0x1234ABCDu;
    int mask = 0;
    for (int i = 0; i < 4; i++) if (i != me) { g_mock[i].present = true; g_mock[i].slot = i; if (i) mask |= 1 << i; }
    mp5net_join(&h); settle(2); mock_welcome(me, 1); settle(2);
    static uint8_t blk[300]; mock_host_start(me, blk, sizeof blk, mask); settle(3);
    CHECK(mp5net_state() == MP5NET_READY);
    for (int i = 0; i < 4; i++) g_mock[i].active = g_mock[i].present;
    mock_begin_all(); settle(2);
    CHECK(mp5net_begin() == 0);
}
static void idle(int s) { std::vector<uint8_t> o; put_hdr(o, P_PING_, s, g_sess_in, g_mock[s].pseq++); push(s, o); }
static void talk_service(void) { static uint64_t at; if (g_talk >= 0 && g_now_us - at > 100000) { at = g_now_us; idle(g_talk); } mock_service(); }
/* n frames of the game; `quiet` = a mock that says nothing at all */
static int play(int n, int quiet = -1) {
    int done = 0;
    for (int i = 0; i < n && mp5net_lockstep(); i++) {
        for (int s = 0; s < 4; s++) if (g_mock[s].present && s != quiet) { g_mock[s].active = true; idle(s); }
        if (quiet >= 0) g_mock[quiet].active = false;
        Mp5Pad l[4], o[4]; uint8_t st[4]; memset(l, 0, sizeof l);
        if (!mp5net_tick_begin(l, o, st)) break;
        mp5net_tick_checksum(mp5net_frame(), 1); mp5net_tick_end(); g_now_us += 16667; done++;
    }
    return done;
}
static void raw(int addr_idx, int claim, int type, const std::vector<uint8_t>& body) { std::vector<uint8_t> o; put_hdr(o, type, claim, g_sess_in, g_mock[claim & 3].pseq++); o.insert(o.end(), body.begin(), body.end()); push(addr_idx, o); }
static void rel_from(int addr_idx, int claim, int rtype, const std::vector<uint8_t>& d) {
    Mock& m = g_mock[claim]; std::vector<uint8_t> b = {(uint8_t)m.relseq, (uint8_t)(m.relseq >> 8), (uint8_t)rtype, (uint8_t)d.size()};
    b.insert(b.end(), d.begin(), d.end()); raw(addr_idx, claim, P_REL_, b);
}
static int app_from(void) { uint8_t t, d[64]; int from = -1; return mp5net_app_recv_from(&t, d, sizeof d, &from) >= 0 ? from : -1; }
static bool dropped(int s) { Mp5netConsoleInfo ci; return !mp5net_console_info(s, &ci) || ci.dropped; }
static bool clean(const char* s, const char* want) { for (const char* p = s; *p; p++) if (*p < 0x20 || *p > 0x7E) return false; return !strcmp(s, want); }

int main() {
    static const char evil[MP5NET_NAME_MAX] = {'B', 31, (char)200, 'o', 15, 15, 'b', 10, (char)0xC3, (char)0xA9, 'Q', 'Q', 'Q', 'Q', 'Q', 'Q'}; /* no end mark either */
    Mp5netConsoleInfo ci;

    /* H1: every way a name comes in */
    start("names", 0); mp5net_host(); mock_join(1, 1, "x");
    memcpy(&g_inq.back().b[HDRN + 2], evil, sizeof evil); settle(3);
    CHECK(mp5net_console_info(1, &ci) && clean(ci.name, "BobQQQQQQ"));
    start("names", 0); mp5net_lan_listen(1);
    { std::vector<uint8_t> o; put_hdr(o, 7, 0, 0, 0); uint8_t m[4]; w32(m, 0x0035504Du); o.insert(o.end(), m, m + 4); o.insert(o.end(), evil, evil + sizeof evil); o.push_back(1); o.push_back(4); o.push_back(1); o.push_back(0); push(2, o); }
    settle(2); { Mp5netLanEntry e[8]; CHECK(mp5net_lan_list(e, 8) == 1 && clean(e[0].name, "BobQQQQQQ")); }
    { start("names", 0); HdnetAddr h = mock_addr(0); g_mock[0].present = true; g_sess_in = 0x1234ABCDu; mp5net_join(&h); settle(2);
      uint8_t w[4 + MP5NET_NAME_MAX] = {1, 4, 1, 1}; memcpy(w + 4, evil, sizeof evil); mock_rel(0, R_WELCOME_, w, sizeof w); settle(2);
      CHECK(mp5net_state() == MP5NET_LOBBY && mp5net_console_info(0, &ci) && clean(ci.name, "BobQQQQQQ"));
      mock_host_start(1, NULL, 0, 4); memcpy(&g_inq.back().b[HDRN + 4 + 13 + 1 + 2 * 36 + 1], evil, sizeof evil); settle(2);
      CHECK(mp5net_console_info(2, &ci) && clean(ci.name, "BobQQQQQQ")); }
    { start("names", 0); HdnetAddr h = mock_addr(0); mp5net_join(&h); settle(1); std::vector<uint8_t> o; put_hdr(o, P_REJECT_, 0, 0, 0); o.push_back(MP5NET_END_INCOMPATIBLE); o.push_back(0);
      uint8_t v[MP5NET_VERSION_MAX + 8]; memset(v, 31, sizeof v); o.insert(o.end(), v, v + sizeof v); push(0, o); settle(2);
      CHECK(mp5net_state() == MP5NET_ENDED); for (const char* p = mp5net_end_text(); *p; p++) CHECK(*p >= 0x20 && *p <= 0x7E); }

    /* H2: consoles 0, 2 and 3, this one is 1.  Console 2 speaks as console 3 or 0 */
    for (int proof = 1; proof <= 2; proof++) {
        party(proof == 1 ? "identity (address)" : "identity (key)", proof, 1); CHECK(play(20) == 20);
        while (app_from() >= 0) {}
        for (int victim : {0, 3}) { rel_from(2, victim, R_APP_, {1, 2, 3}); settle(1); CHECK(app_from() == -1); CHECK(mp5net_console_info(victim, &ci) && ci.addr.ip == mock_addr(victim).ip); }
        g_ids[mock_addr(5).ip] = mock_id(2);   /* the same console from an address nobody has seen yet */
        for (int victim : {0, 3}) { rel_from(5, victim, R_APP_, {1, 2, 3}); settle(1); CHECK(app_from() == -1); CHECK(mp5net_console_info(victim, &ci) && ci.addr.ip == mock_addr(victim).ip); }
        rel_from(3, 3, R_APP_, {7}); g_mock[3].relseq++; settle(1); CHECK(app_from() == 3);
        if (proof == 2) { /* and console 3 really moves (new address, same key): it stays in the party */
            g_ids[mock_addr(6).ip] = mock_id(3);
            rel_from(6, 3, R_APP_, {7}); g_mock[3].relseq++; settle(1); CHECK(app_from() == 3); CHECK(mp5net_console_info(3, &ci) && ci.addr.ip == mock_addr(6).ip);
        }
        CHECK(play(20) == 20);
    }
    /* a host: a JOIN from a known console at a new address is the same guest, not a second one; another key at a guest's address replaces it */
    start("join again", 2); mp5net_host(); mock_join(1, 1, "Ann"); settle(3); CHECK(mp5net_console_count() == 2);
    { Dgram d; mock_join(1, 1, "Ann"); d = g_inq.back(); g_inq.pop_back(); d.from = mock_addr(6); g_ids[mock_addr(6).ip] = mock_id(1); g_inq.push_back(d); settle(2);
      CHECK(mp5net_console_count() == 2 && mp5net_console_info(1, &ci) && ci.addr.ip == mock_addr(6).ip);
      g_ids[mock_addr(6).ip] = 0x55; mock_join(1, 1, "Cid"); d = g_inq.back(); g_inq.pop_back(); d.from = mock_addr(6); g_inq.push_back(d); settle(2);
      CHECK(mp5net_console_count() == 2 && mp5net_console_info(1, &ci) && !strcmp(ci.name, "Cid")); }

    /* M1: this console is 2; the host (0) and guest 3 are fine, guest 1 wants the host out */
    { uint8_t f[4]; party("drop the host", 2, 2); CHECK(play(30) == 30);
      w32(f, 40); rel_from(1, 1, R_DROP_, {1, f[0], f[1], f[2], f[3]}); g_mock[1].relseq++; settle(2); CHECK(!dropped(0)); /* without asking anybody */
      rel_from(1, 1, R_QUERY_, {1, 9, 9, 9, 9}); g_mock[1].relseq++; settle(2);
      rel_from(1, 1, R_DROP_, {1, f[0], f[1], f[2], f[3]}); g_mock[1].relseq++; settle(2);
      CHECK(!dropped(0)); CHECK(play(200) == 200); CHECK(!dropped(0) && !dropped(1) && !dropped(3) && mp5net_acting_host() == 0 && g_hostchg == 0);
      /* the same agreement when the host is really silent goes through */
      rel_from(1, 1, R_QUERY_, {1, 7, 7, 7, 7}); g_mock[1].relseq++;
      int32_t last = g_mock[0].sent - 1; g_mock[0].active = false; for (int i = 0; i < 400; i++) { idle(1); idle(3); settle(1); }
      w32(f, (uint32_t)last); rel_from(1, 1, R_DROP_, {1, f[0], f[1], f[2], f[3]}); g_mock[1].relseq++; settle(2);
      CHECK(dropped(0) && mp5net_drop_frame(0) == last); g_mock[0].present = false; CHECK(play(60) == 60); CHECK(mp5net_acting_host() == 1); }
    /* "you were dropped", said by one guest to the host's face; said by everybody it is true */
    party("told by one", 2, 2); CHECK(play(30) == 30);
    raw(1, 1, P_DROPPED_, {0x0F}); CHECK(play(30) == 30); CHECK(mp5net_lockstep());
    party("told by all", 2, 2); CHECK(play(30) == 30);
    for (int s : {0, 1, 3}) raw(s, s, P_DROPPED_, {0x04, 0});
    settle(3); CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_DROPPED);
    /* one guest's goodbye with the reason "finished" / "out of sync" ends its own part, not everybody's (this console is the host: it runs the agreement) */
    for (int reason : {MP5NET_END_FINISHED, MP5NET_END_DESYNC}) {
        start("one goodbye", 2); mp5net_host(); mp5net_resync_enable(true); mock_join(1, 1, "Ann"); settle(2); mock_join(2, 1, "Bob"); settle(3);
        CHECK(mp5net_host_start(1, 1, NULL, 0) == 0); mock_begin_all(); settle(2); g_mock[1].active = g_mock[2].active = true; CHECK(mp5net_begin() == 0);
        CHECK(play(30) == 30);
        rel_from(2, 2, R_BYE_, {(uint8_t)reason}); g_mock[2].relseq++;
        CHECK(play(60, 2) == 60); CHECK(mp5net_lockstep() && dropped(2) && !dropped(1));
        mp5net_resync_enable(false);
    }
    /* the link between consoles 0 and 1 breaks, both still hear this one (2) and ask it at the same time: 0 decides (it is the acting host), the second question
     * must not wipe the first one out (0 would wait for this console for ever) */
    { party("two questions at once", 2, 2); CHECK(play(30) == 30);
      uint8_t f[4]; const int32_t last = g_mock[1].sent - 1; w32(f, (uint32_t)last); g_mock[1].active = false; settle(1);
      rel_from(0, 0, R_QUERY_, {2, 5, 5, 5, 5}); g_mock[0].relseq++;
      rel_from(1, 1, R_QUERY_, {1, 6, 6, 6, 6}); g_mock[1].relseq++; settle(2);
      rel_from(0, 0, R_DROP_, {2, f[0], f[1], f[2], f[3]}); g_mock[0].relseq++; settle(2);
      CHECK(dropped(1) && !dropped(0) && mp5net_drop_frame(1) == last);
      g_mock[1].present = false; CHECK(play(60) == 60); }
    /* this console (1) does not hear the host any more; console 2 does, so it does not agree: this one is the one that is out.  "Dropped" offers the rejoin window */
    { party("host not heard", 2, 1); CHECK(play(30) == 30);
      g_mock[0].present = false; g_mock[2].active = false;
      for (int i = 0; i < 2600 && mp5net_lockstep(); i++) { if (i % 20 == 0) { idle(2); idle(3); } settle(1); }
      CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_DROPPED); }
    /* ... but when the other one is really gone too, the party goes on without both */
    { party("host and guest gone", 2, 1); CHECK(play(30) == 30);
      g_mock[0].present = g_mock[2].present = false; g_mock[0].active = g_mock[2].active = false;
      for (int i = 0; i < 2600 && !(dropped(0) && dropped(2)) && mp5net_lockstep(); i++) { if (i % 20 == 0) idle(3); settle(1); }
      CHECK(mp5net_lockstep() && dropped(0) && dropped(2) && !dropped(3)); }
    /* a guest leaves the lobby and another one gets its place: messages between the guests start at 1 again on both sides */
    { start("place filled again", 2); HdnetAddr h = mock_addr(0); g_sess_in = 0x1234ABCDu; g_mock[0].present = g_mock[2].present = true;
      mp5net_join(&h); settle(2); mock_welcome(1, 1); settle(2);
      auto roster = [&](bool two, uint8_t key) { std::vector<uint8_t> r(1 + 4 * 36, 0); r[0] = two ? 3 : 2;
        for (int i = 0; i < 4; i++) { uint8_t* e = &r[1 + (size_t)i * 36]; const bool pr = i < 2 || (i == 2 && two); e[0] = pr; snprintf((char*)e + 1, MP5NET_NAME_MAX, "P%d", i);
          w32(e + 17, mock_addr(i).ip); w16(e + 21, mock_addr(i).port); e[23] = 1; if (pr) memset(e + 24, i == 2 ? key : mock_id(i), 12); }
        mock_rel(0, 2, r.data(), (int)r.size()); settle(2); };
      roster(true, mock_id(2)); CHECK(mp5net_console_count() == 3);
      for (int i = 0; i < 5; i++) { rel_from(2, 2, R_APP_, {(uint8_t)i}); g_mock[2].relseq++; settle(1); CHECK(app_from() == 2); }
      roster(false, 0); CHECK(mp5net_console_count() == 2);
      g_ids[mock_addr(2).ip] = 0x66; g_mock[2].relseq = 1; roster(true, 0x66); CHECK(mp5net_console_count() == 3);
      rel_from(2, 2, R_APP_, {9}); g_mock[2].relseq++; settle(1); CHECK(app_from() == 2); }
    /* removed from the room: it stays out, by its address and (same Wi-Fi) by its key; somebody else gets in; a new room knows nothing of it */
    for (int proof = 1; proof <= 2; proof++) {
        start("kick", proof); mp5net_host(); mock_join(1, 1, "Eve"); settle(3); CHECK(mp5net_console_count() == 2);
        mp5net_kick(1); settle(1); CHECK(mp5net_console_count() == 1);
        mock_join(1, 1, "Eve"); settle(3); CHECK(mp5net_console_count() == 1);
        g_ids[mock_addr(1).ip] = 0x67; mock_join(1, 1, "Eve"); settle(3); CHECK(mp5net_console_count() == 1);   /* opened its link again: another key, the same address */
        if (proof == 2) { g_ids[mock_addr(6).ip] = mock_id(1); mock_join(1, 1, "Eve"); g_inq.back().from = mock_addr(6); settle(3); CHECK(mp5net_console_count() == 1); }
        mock_join(2, 1, "Ann"); settle(3); CHECK(mp5net_console_count() == 2);
        mp5net_reset(); mp5net_host(); g_ids[mock_addr(1).ip] = mock_id(1); mock_join(1, 1, "Eve"); settle(3); CHECK(mp5net_console_count() == 2);
    }
    /* two consoles, this one stays: the other one goes silent = the party stays open (a rejoin is possible); it says goodbye = this one plays on without a network.
     * While it is alone neither a sleep nor a dead link ends its game (END_LEFT = the player goes on with CPUs) */
    for (int how = 0; how < 4; how++) {
        static const char* const nm[] = {"last one: silence", "last one: goodbye", "last one: sleep", "last one: no link"};
        start(nm[how], 2); mp5net_host(); mp5net_resync_enable(true); mock_join(1, 1, "Ann"); settle(3);
        CHECK(mp5net_host_start(1, 1, NULL, 0) == 0); mock_begin_all(); settle(2); g_mock[1].active = true; CHECK(mp5net_begin() == 0); CHECK(play(30) == 30);
        if (how == 1) { rel_from(1, 1, R_BYE_, {(uint8_t)MP5NET_END_LEFT}); g_mock[1].relseq++; }
        const int n = play(400, 1);
        if (how == 1) { CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_LEFT); }
        else CHECK(n == 400 && mp5net_lockstep() && dropped(1));
        if (how == 2) mp5net_note_sleep();
        if (how == 3) g_tx_broken = true;
        if (how >= 2) { settle(2); CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_LEFT); }
        mp5net_resync_enable(false); g_tx_broken = false;
    }
    /* This console is the host; 1 and 2 go silent together.  They were away (they heard nobody, or stood still); they went on as a pair.  The host's party stays.
     * But when it was the HOST that was cut off (the pair says it heard each other all the time), the host is the one that goes */
    for (int pair_away = 0; pair_away <= 2; pair_away++) {
        static const char* const nm[] = {"pair was never away", "pair maybe away", "pair stood still"};
        start(nm[pair_away], 2); mp5net_host(); mp5net_resync_enable(true); mock_join(1, 1, "Ann"); settle(2); mock_join(2, 1, "Bob"); settle(3);
        CHECK(mp5net_host_start(1, 1, NULL, 0) == 0); mock_begin_all(); settle(2); g_mock[1].active = g_mock[2].active = true; CHECK(mp5net_begin() == 0); CHECK(play(30) == 30);
        g_mock[1].present = g_mock[2].present = false; g_mock[1].active = g_mock[2].active = false;
        CHECK(play(400) == 400 && dropped(1) && dropped(2));
        for (int s : {1, 2}) raw(s, s, P_DROPPED_, {0x01, (uint8_t)pair_away});
        const int n = play(100);
        if (pair_away) CHECK(n == 100 && mp5net_lockstep()); else CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_DROPPED);
        mp5net_resync_enable(false);
    }
    /* two consoles, the other one answers but its pads never come (it is somewhere else in the game): console 0 goes on and keeps the party open, console 1 is
     * the one that goes, with the rejoin window */
    { start("two, held up, host", 2); mp5net_host(); mp5net_resync_enable(true); mock_join(1, 1, "Ann"); settle(3); CHECK(mp5net_host_start(1, 1, NULL, 0) == 0); mock_begin_all(); settle(2);
      g_mock[1].active = true; CHECK(mp5net_begin() == 0); CHECK(play(30) == 30); g_mock[1].active = false; g_talk = 1;
      Mp5Pad l[4], o[4]; uint8_t st[4]; memset(l, 0, sizeof l); int n = 0;
      for (; n < 60 && mp5net_tick_begin(l, o, st); n++) { mp5net_tick_checksum(mp5net_frame(), 1); mp5net_tick_end(); g_now_us += 16667; }
      g_talk = -1; CHECK(n == 60 && mp5net_lockstep() && dropped(1)); mp5net_resync_enable(false); }
    { start("two, held up, guest", 2); mp5net_resync_enable(true); HdnetAddr h = mock_addr(0); g_sess_in = 0x1234ABCDu; g_mock[0].present = true; mp5net_join(&h); settle(2); mock_welcome(1, 1); settle(2);
      static uint8_t blk[8]; mock_host_start(1, blk, sizeof blk, 0); settle(3); g_mock[0].active = true; mock_begin_all(); settle(2); CHECK(mp5net_begin() == 0); CHECK(play(30) == 30);
      g_mock[0].active = false; g_talk = 0; Mp5Pad l[4], o[4]; uint8_t st[4]; memset(l, 0, sizeof l);
      for (int n = 0; n < 60 && mp5net_tick_begin(l, o, st); n++) { mp5net_tick_checksum(mp5net_frame(), 1); mp5net_tick_end(); g_now_us += 16667; }
      g_talk = -1; CHECK(mp5net_state() == MP5NET_ENDED && mp5net_end_reason() == MP5NET_END_DROPPED); mp5net_resync_enable(false); }
    mp5net_shutdown();
    printf(fails ? "engine_unit: %d FAILED\n" : "engine_unit: all passed\n", fails);
    return fails != 0;
}

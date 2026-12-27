/* M5-3 wire fuzzing of the hub (port/net/mp5net_hub.cpp): the rule block parser (what a host sends in START), the IPv4 text parser, the beacon browse list,
 * join / host flows over the same simulated network as fuzz_core, with the host's block verified and entering READY.
 * Input = [mode][flags][L][L bytes: text / block][steps...] (steps: see fuzz_core.cpp).
 *   mode 0: parsers only (rules_parse / rules_build round trip / parse_ipv4 on the L bytes)
 *   mode 1: BROWSE, beacons and joins by list entry / IP    mode 2: client: join by IP, welcome, START with the L-byte block as the host's rule block
 *   mode 3: host: open lobby (passcode from the L bytes), a console joins, start with a rule block built from the L bytes, begin. */
#include "fuzz_common.h"
#include "fuzz_net_env.h"
#include "fuzz_net_steps.h"
#include "mp5net_hub.h"

static void hub_queries(void) {
    Mp5HubEntry e[8]; Mp5HubPlayer pl[4]; int gl = 0;
    int n = mp5hub_list(e, 8);
    for (int i = 0; i < n; i++) if (e[i].name[MP5NET_NAME_MAX - 1] != 0 || e[i].ip[23] != 0) abort(); /* list rows are terminated strings */
    (void)mp5hub_players(pl, 4); (void)mp5hub_phase(); (void)mp5hub_why(); (void)mp5hub_link(); (void)mp5hub_closing(); (void)mp5hub_keep_awake();
    (void)mp5hub_sealed(); (void)mp5hub_passcode(); (void)mp5hub_join_may_need_passcode(); (void)mp5hub_local_ip(); (void)mp5hub_rules(); (void)mp5hub_gw(&gl);
}

static void fuzz_one(const uint8_t* d, size_t n) {
    if (n < 3) return;
    int mode = d[0] & 3, flags = d[1];
    size_t L = d[2]; if (L > n - 3) L = n - 3;
    const uint8_t* blob = d + 3;
    size_t pos = 3 + L;
    if (mode == 0) {
        Mp5HubRules r; const uint8_t* gw = NULL; int gl = 0;
        if (mp5hub_rules_parse(blob, (int)L, &r, &gw, &gl) == 0) {
            uint8_t out[MP5NET_BLOCK_MAX]; int w = mp5hub_rules_build(&r, gw, gl, out, sizeof out);
            if (w != (int)L) abort(); /* a parsed block rebuilds to the same length */
        }
        (void)mp5hub_rules_parse(blob, (int)L, NULL, NULL, NULL);
        char txt[300]; size_t k = L > 299 ? 299 : L; memcpy(txt, blob, k); txt[k] = 0;
        uint32_t ip; uint16_t port; (void)mp5hub_parse_ipv4(txt, (uint16_t)flags, &ip, &port); (void)mp5hub_parse_ipv4(txt, 0, NULL, NULL);
        Mp5HubRules rr; memset(&rr, flags, sizeof rr); uint8_t out[64]; (void)mp5hub_rules_build(&rr, blob, (int)(L > 40 ? 40 : L), out, (int)(flags % 80));
        return;
    }
    mocks_reset();
    mp5hub_close();
    Mp5HubConfig cfg; memset(&cfg, 0, sizeof cfg);
    cfg.net = base_cfg((flags & 3) + 1); cfg.link = MP5HUB_LINK_UDP;
    Mp5netCallbacks cb; cb.on_event = on_ev; cb.on_stall = on_stall_cb; cb.ud = NULL;
    g_service_hook = mock_service;
    if (mp5hub_open(&cfg, &cb) != 0) { mp5hub_close(); return; }
    char code[40] = {0}; { size_t k = L > 30 ? 30 : L; memcpy(code, blob, k); }
    switch (mode) {
    case 1: { /* BROWSE: a beacon first, then join the first entry or an IP */
        std::vector<uint8_t> o; put_hdr(o, 7, 0, 0, 0);
        uint8_t m[4 + MP5NET_NAME_MAX + 4] = {0x4D, 0x50, 0x35, 0}; memcpy(m + 4, blob, L > 16 ? 16 : L); m[20] = 2; m[21] = 4; m[22] = 1;
        o.insert(o.end(), m, m + sizeof m); push(1, o); mp5hub_poll(); hub_queries();
        if (flags & 4) mp5hub_join_ip(code, (flags & 8) ? "1234" : NULL); else mp5hub_join_entry(flags >> 4 & 3, NULL);
        break; }
    case 2: {
        mp5hub_join_ip("10.0.0.1:24600", (flags & 8) ? "1234" : NULL);
        g_mock[0].present = true; g_sess_in = 0x1234ABCDu; g_mock[2].present = (flags & 4) != 0;
        mp5hub_poll(); mock_welcome(1, 1); mp5hub_poll(); mp5hub_poll();
        mock_host_start(1, blob, (int)L, (flags & 4) ? 4 : 0);
        for (int i = 0; i < 4; i++) { g_now_us += 5000; mp5hub_poll(); }
        hub_queries();
        if (mp5hub_phase() == MP5HUB_READY) { g_mock[0].active = true; if (g_mock[2].present) g_mock[2].active = true; mock_begin_all(); mp5hub_begin(); }
        break; }
    default: {
        mp5hub_host((flags & 8) ? code : NULL); mock_join(1, 1, "Ann"); if (flags & 4) mock_join(2, 1, "Bob");
        for (int i = 0; i < 4; i++) { g_now_us += 5000; mp5hub_poll(); }
        hub_queries();
        Mp5HubRules r; memset(&r, flags, sizeof r);
        if (mp5hub_start((uint32_t)flags, (uint64_t)flags * 1000, &r, L ? blob : NULL, (int)L) == 0) { mock_begin_all(); mp5hub_poll(); mp5hub_begin(); }
        break; }
    }
    size_t guard = 0;
    while (pos < n && guard++ < 400) { step_run(d, n, &pos, mode); mp5hub_poll(); if (guard % 4 == 0) hub_queries(); }
    hub_queries();
    if (mp5hub_phase() == MP5HUB_HOSTING || mp5hub_phase() == MP5HUB_IN_ROOM) (void)mp5hub_leave_room();
    if (mp5hub_phase() == MP5HUB_ENDED) (void)mp5hub_return_to_lobby();
    mp5hub_poll();
    mp5hub_close();
}

static std::vector<Bytes> make_seeds(void) {
    std::vector<Bytes> seeds;
    Mp5HubRules r; memset(&r, 0, sizeof r); r.unlock_all = 1; r.mg_pack = 3; r.mess_speed = 2;
    uint8_t blk[64]; uint8_t gw[40]; for (int i = 0; i < 40; i++) gw[i] = (uint8_t)(i * 5);
    int bl = mp5hub_rules_build(&r, gw, 40, blk, sizeof blk);
    Bytes good(blk, blk + bl), bare(blk, blk + 16);
    bare[14] = 0; bare[15] = 0;
    Bytes ips; const char* ip = "192.168.1.42:24505"; ips.assign(ip, ip + strlen(ip));
    auto mk = [&](int mode, int flags, const Bytes& blob, const Bytes& steps) { Bytes in = {(uint8_t)mode, (uint8_t)flags, (uint8_t)blob.size()}; in.insert(in.end(), blob.begin(), blob.end()); in.insert(in.end(), steps.begin(), steps.end()); return in; };
    Bytes none;
    Bytes tail; put_step(tail, 0x13, 1, 4, cat(B({1}), cat(cat(le32(5), le32(3)), cat(B({2, 1}), Bytes(16, 7))))); put_step(tail, 0x7F, 90, 0, B({0}));
    put_step(tail, 0x10, 250, 0, B({0}));
    Bytes beac = cat(le32(0x0035504Du), cat(Bytes(16, 'B'), B({2, 4, 3, 0}))); Bytes bt; put_step(bt, 0x00, 1, 6, cat(B({3}), beac)); put_step(bt, 0x20, 1, 6, cat(B({2}), beac));
    seeds.push_back(mk(0, 0, good, none)); seeds.push_back(mk(0, 0, bare, none)); seeds.push_back(mk(0, 0, ips, none));
    seeds.push_back(mk(1, 0x10, none, bt)); seeds.push_back(mk(1, 4, ips, bt)); seeds.push_back(mk(1, 0x0C, ips, bt));
    seeds.push_back(mk(2, 0, good, tail)); seeds.push_back(mk(2, 4, good, tail)); seeds.push_back(mk(2, 8, bare, tail));
    seeds.push_back(mk(3, 0, good, tail)); seeds.push_back(mk(3, 12, Bytes{'1', '2', '3', '4'}, tail)); seeds.push_back(mk(3, 4, none, tail));
    return seeds;
}

int main(int argc, char** argv) { return fuzz_main(argc, argv, "hub", fuzz_one, make_seeds()); }

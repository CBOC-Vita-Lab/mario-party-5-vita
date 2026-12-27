/* M5-3 wire fuzzing of the lockstep engine (port/net/mp5net_core.cpp): every datagram parser (join, START + block chunks, reliable messages,
 * pad frames, forwards, drop agreement, beacons, rejects, digests) in 8 session states, host and client side. See fuzz_common.h for the driver.
 * Input = [scenario][flags][steps...]; step = [ctl][dt][kind][plen][payload]: ctl bits 0-3 mock peers that send valid input this step, bit4 run a
 * frame (tick_begin/checksum/tick_end), bit5 call every query function, bit6 a rare API call (dt&7 picks it), bit7 dt is in 100 ms units.
 * kind: 0 raw datagram, 1 framed (type,from,addr,body), 2 REL (valid seq), 3 REL (explicit seq/len), 4 INPUT, 5 JOIN, 6 BEACON, 7 REJECT/FWD/FWDREQ/PING/DROPPED. */
#include "fuzz_common.h"
#include "fuzz_net_env.h"
#include "fuzz_net_steps.h"

static void fuzz_one(const uint8_t* d, size_t n) {
    if (n < 2) return;
    int scen = d[0] & 7, seats = (d[1] & 3) + 1, blen = (d[1] >> 4) * 256;
    mocks_reset();
    mp5net_shutdown();
    Mp5netConfig cfg = base_cfg(seats);
    Mp5netCallbacks cb; cb.on_event = on_ev; cb.on_stall = on_stall_cb; cb.ud = NULL;
    if (mp5net_init(&cfg, &cb) != 0) abort();
    mp5net_lan_listen(1);
    mp5net_resync_enable((d[0] >> 3 & 1) != 0);   /* M5-2: half of the runs heal a mismatch at a turn boundary instead of ending */
    g_service_hook = mock_service;
    std::vector<uint8_t> blk((size_t)blen); for (int i = 0; i < blen; i++) blk[(size_t)i] = (uint8_t)(i * 7 + d[1]);
    switch (scen) {
    case 0: mp5net_host(); break;
    case 1: mp5net_host(); mock_join(1, 1, "Ann"); settle(3); break;
    case 2: case 6:
        mp5net_host(); mock_join(1, 1, "Ann"); if (scen == 2) mock_join(2, 1, "Bob"); else g_mock[1].nseats = 1;
        settle(3);
        if (getenv("FUZZ_DEBUG")) fprintf(stderr, "  pre-start: state %d consoles %d seats_ok\n", (int)mp5net_state(), mp5net_console_count());
        if (mp5net_host_start(0xABCD, 5, blen ? blk.data() : NULL, blen) == 0) { mock_begin_all(); settle(2); mp5net_begin(); }
        break;
    case 3: { HdnetAddr h = mock_addr(0); g_mock[0].present = true; g_sess_in = 0x1234ABCDu; mp5net_join(&h); settle(2); break; }
    case 4: case 7: { HdnetAddr h = mock_addr(0); g_mock[0].present = true; g_sess_in = 0x1234ABCDu; mp5net_join(&h); settle(2); mock_welcome(1, 1); settle(2);
            if (scen == 7) { g_mock[2].present = true; mock_host_start(1, blk.data(), blen, 4); settle(3); } break; }
    default: { HdnetAddr h = mock_addr(0); g_mock[0].present = true; g_mock[2].present = true; g_sess_in = 0x1234ABCDu; mp5net_join(&h); settle(2); mock_welcome(1, 1); settle(2);
            mock_host_start(1, blk.data(), blen, 4); settle(3);
            if (mp5net_state() == MP5NET_READY) { g_mock[0].active = g_mock[2].active = true; mock_begin_all(); settle(2); mp5net_begin(); }
            break; }
    }
    if (getenv("FUZZ_DEBUG")) fprintf(stderr, "scenario %d: state %d consoles %d me %d\n", scen, (int)mp5net_state(), mp5net_console_count(), mp5net_my_slot());
    if (getenv("FUZZ_DEBUG")) for (int i = 0; i < 4; i++) { Mp5netConsoleInfo ci; if (mp5net_console_info(i, &ci)) fprintf(stderr, "   console %d seats %d first %d dropped %d\n", i, ci.nseats, ci.first_seat, ci.dropped); }
    size_t pos = 2;
    int guard = 0;
    while (pos < n && guard++ < 600) step_run(d, n, &pos, scen);
    if (getenv("FUZZ_DEBUG")) for (int i = 0; i < 4; i++) { Mp5netConsoleInfo ci; if (mp5net_console_info(i, &ci)) fprintf(stderr, "   end: console %d rtt %d dropped %d frame %d state %d\n", i, ci.rtt_ms, ci.dropped, mp5net_frame(), (int)mp5net_state()); }
    poke();
    mp5net_shutdown();
}

/* ---- seeds: every parser reached once with a valid message ------------------------------------------------------------------------ */
static std::vector<Bytes> make_seeds(void) {
    std::vector<Bytes> seeds;
    Bytes rosterbody(1 + 4 * 36, 0); rosterbody[0] = 2; rosterbody[1] = 1; rosterbody[1 + 23] = 1; rosterbody[1 + 36] = 1; rosterbody[1 + 36 + 23] = 1;
    Bytes input = cat(cat(le32(5), le32(3)), cat(B({2, 1}), Bytes(16, 7)));  /* rframe first count ns pads */
    input = cat(input, cat(cat(le32(2), le32(0xFFFFFFFFu)), le32(0)));
    Bytes joinb(46, 0); joinb[1] = 1; joinb[2] = 'Z';
    Bytes beac = cat(le32(0x0035504Du), cat(Bytes(16, 'B'), B({2, 4, 3, 0})));
    Bytes rej = cat(B({4, 1}), Bytes(24 + 8, 0));
    for (int scen = 0; scen < 8; scen++) {
        Bytes in = B({scen, 0x10 | (scen == 2 ? 0 : scen & 3)});
        for (int s = 1; s <= 3; s++) put_step(in, 0x1F, 1, 4, cat(B({s}), input));
        put_step(in, 0x1F, 1, 2, cat(B({1, 2}), rosterbody));                 /* ROSTER */
        put_step(in, 0x1F, 1, 2, cat(B({0, 2}), rosterbody));
        put_step(in, 0x1F, 2, 2, B({1, 0x10, 1, 2, 3}));                      /* APP */
        put_step(in, 0x1F, 2, 2, B({1, 5, 4}));                               /* BYE reason 4 */
        put_step(in, 0x1F, 2, 2, B({2, 9, 0x06, 0x78, 0x56, 0x34, 0x12}));   /* DROP_QUERY mask 6 nonce */
        put_step(in, 0x1F, 2, 2, B({1, 11, 0x04, 5, 0, 0, 0}));              /* DROP mask 4 F=5 */
        put_step(in, 0x1F, 2, 2, B({1, 10, 0x78, 0x56, 0x34, 0x12, 0x04, 9, 0, 0, 0}));
        put_step(in, 0x1F, 2, 2, B({1, 8}));                                  /* KICK */
        put_step(in, 0x1F, 2, 2, B({0, 4, 5}));                               /* BEGIN */
        put_step(in, 0x1F, 2, 2, B({1, 12}));                                 /* R_RS_REQ */
        put_step(in, 0x1F, 2, 2, B({1, 13}));                                 /* R_RS_READY */
        put_step(in, 0x1F, 2, 2, cat(B({1, 14, 0, 0}), Bytes(40, 'S')));      /* R_RS_BLOB off 0 */
        put_step(in, 0x1F, 2, 2, cat(B({1, 15, 40, 0}), cat(Bytes(32, 'H'), le32(7))));  /* R_RS_END len 40 sha seed */
        put_step(in, 0x1F, 2, 2, B({1, 7}));                                  /* R_RS_ACK */
        put_step(in, 0x48, 12, 0, B({0}));                                    /* rare: resync enable */
        put_step(in, 0x4D, 13, 0, B({0}));                                    /* rare: resync request */
        put_step(in, 0x1F, 2, 7, B({0, 1, 2, 3, 4, 5, 6, 7}));                /* FWD / FWDREQ / PING / REJECT / DROPPED shapes */
        put_step(in, 0x1F, 2, 7, B({1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}));
        put_step(in, 0x1F, 2, 7, B({2, 1, 1, 0, 0, 0, 0}));
        put_step(in, 0x1F, 2, 7, cat(B({3, 0}), rej));
        put_step(in, 0x1F, 2, 7, B({4, 1, 0xF}));
        put_step(in, 0x1F, 2, 5, cat(B({3}), joinb));
        put_step(in, 0x1F, 2, 6, cat(B({3}), beac));
        put_step(in, 0x7F, 90, 0, B({0}));                                    /* silence for a while: reconnect / drop agreement */
        put_step(in, 0x10, 250, 0, B({0}));
        put_step(in, 0x30, 250, 0, B({0}));
        put_step(in, 0x70, 1, 0, B({4, 0}));
        seeds.push_back(in);
    }
    return seeds;
}

int main(int argc, char** argv) { return fuzz_main(argc, argv, "core", fuzz_one, make_seeds()); }

/* M5-3: the step interpreter shared by fuzz_core and fuzz_hub (see fuzz_core.cpp for the input format). Needs fuzz_net_env.h first. */
#ifndef MP5_FUZZ_NET_STEPS_H
#define MP5_FUZZ_NET_STEPS_H
static void put_step(Bytes& in, int ctl, int dt, int kind, const Bytes& pl) {
    in.push_back((uint8_t)ctl); in.push_back((uint8_t)dt); in.push_back((uint8_t)kind); in.push_back((uint8_t)pl.size());
    in.insert(in.end(), pl.begin(), pl.end());
}
static Bytes B(std::initializer_list<int> l) { Bytes b; for (int x : l) b.push_back((uint8_t)x); return b; }
static Bytes cat(Bytes a, const Bytes& b) { a.insert(a.end(), b.begin(), b.end()); return a; }
static Bytes le32(uint32_t v) { return B({(int)(v & 255), (int)(v >> 8 & 255), (int)(v >> 16 & 255), (int)(v >> 24 & 255)}); }

static void tick_once(int salt) {
    Mp5Pad local[4], out[4]; uint8_t st[4];
    memset(local, 0, sizeof local);
    for (int i = 0; i < 4; i++) { local[i].button = (uint16_t)(salt * 31 + i); local[i].sx = (int8_t)(salt + i); }
    if (mp5net_tick_begin(local, out, st)) {
        int32_t f = mp5net_frame();
        mp5net_tick_checksum(f, (uint32_t)(f * 2654435761u));
        mp5net_tick_end();
    }
}

static void poke(void) {
    Mp5netConsoleInfo ci; Mp5netStats s; Mp5netLanEntry le[8]; uint8_t t, pl[256]; int len = 0; char js[512];
    (void)mp5net_state(); (void)mp5net_end_reason(); (void)mp5net_end_text(); (void)mp5net_my_slot(); (void)mp5net_console_count();
    (void)mp5net_acting_host(); (void)mp5net_is_acting_host(); (void)mp5net_seed(); (void)mp5net_epoch(); (void)mp5net_block(&len);
    (void)mp5net_frame(); (void)mp5net_local_seats(); (void)mp5net_local_first_seat(); (void)mp5net_pace_adjust_ns();
    for (int i = -1; i < 6; i++) { (void)mp5net_console_info(i, &ci); (void)mp5net_seat_console(i); (void)mp5net_drop_frame(i); }
    mp5net_stats(&s); (void)mp5net_lan_list(le, 8);
    { int from = -2; /* the sender slot is the connection's: always a console slot other than ours */
      while (mp5net_app_recv_from(&t, pl, sizeof pl, &from) >= 0) if (from < 0 || from > 3 || from == mp5net_my_slot() || g_app_sent[from] == 0) abort(); }
    size_t n = mp5net_report_json(js, sizeof js);
    if (n && n < sizeof js && js[n] != 0) abort(); /* the report must be a terminated string */
    for (size_t i = 0; i < n; i++) if ((uint8_t)js[i] < 0x20) abort();
}

static void rare(int op, int arg) {
    switch (op & 15) {
    case 8: case 9: if (mp5net_state() == MP5NET_READY) (void)mp5net_begin(); break;
    case 10: { uint8_t blk[512]; for (int i = 0; i < 512; i++) blk[i] = (uint8_t)(i + arg); (void)mp5net_host_start((uint32_t)arg, (uint64_t)arg << 3, blk, (arg & 1) ? 0 : (arg * 3) % 320); break; }
    case 11: mp5net_set_passcode(arg & 1 ? "1234" : ""); break;
    case 0: mp5net_set_delay(arg); break;
    case 1: mp5net_kick(arg & 7); break;
    case 2: { uint8_t p[256] = {1, 2, 3}; (void)mp5net_app_send((uint8_t)(0x10 + (arg & 15)), p, arg & 63); break; }
    case 3: mp5net_lan_listen(arg & 1); break;
    case 4: if (arg & 1) mp5net_finish(); else mp5net_leave(); break;
    case 5: mp5net_reset(); break;
    case 6: g_tx_broken = (arg & 1) != 0; break;
    case 12: mp5net_resync_enable((arg & 1) != 0); break;                       /* M5-2 */
    case 13: mp5net_resync_request(); break;
    case 14: { uint8_t mine[300], out[4200]; int ol = 0; uint32_t ns = 0; for (int i = 0; i < 300; i++) mine[i] = (uint8_t)(i + arg);
               (void)mp5net_resync_boundary(mine, (arg & 7) * 40, out, sizeof out, &ol, &ns); break; }
    case 15: (void)mp5net_resync_fails(); (void)mp5net_resync_count(); (void)mp5net_resync_waiting(); (void)mp5net_resync_pending(); if (arg & 1) mp5net_resync_give_up(); break;
    default: { HdnetAddr a = mock_addr(arg & 3); (void)mp5net_join_slot(&a, (arg >> 2) & 7); break; }
    }
}

static void step_run(const uint8_t* p, size_t n, size_t* pos, int scen) {
    if (n - *pos < 4) { *pos = n; return; }
    int ctl = p[*pos], dt = p[*pos + 1], kind = p[*pos + 2] & 7, plen = p[*pos + 3];
    *pos += 4;
    if ((size_t)plen > n - *pos) plen = (int)(n - *pos);
    const uint8_t* pl = p + *pos; *pos += (size_t)plen;
    for (int s = 0; s < 4; s++) g_mock[s].active = (ctl >> s & 1) && g_mock[s].present;
    if (ctl & 0x40) rare(dt, plen ? pl[0] : 0);
    else g_now_us += (uint64_t)dt * ((ctl & 0x80) ? 100000ull : 4000ull);
    std::vector<uint8_t> o;
    int idx = 0;
    switch (kind) {
    case 0: if (plen >= 1) { idx = pl[0] & 7; o.assign(pl + 1, pl + plen); push(idx, o); } break;
    case 1: if (plen >= 3) {
            put_hdr(o, pl[0] & 15, pl[1], g_sess_in, (uint16_t)(g_tx_pkts + dt));
            if (pl[2] & 0x10) o[4] ^= 1; if (pl[2] & 0x20) o[8] ^= 1; if (pl[2] & 0x40) o[2] ^= 1;
            if (pl[2] & 0x80) { o[18] = pl[1]; w32(&o[22], (uint32_t)g_now_us - 3000); }
            o.insert(o.end(), pl + 3, pl + plen); push(pl[2] & 7, o); } break;
    case 2: if (plen >= 2) { int s = pl[0] & 3; Mock& m = g_mock[s]; put_hdr(o, 2, s, g_sess_in, m.pseq++);
            o.push_back((uint8_t)m.relseq); o.push_back((uint8_t)(m.relseq >> 8)); m.relseq++;
            int len = plen - 2; if (len > 255) len = 255;
            o.push_back(pl[1]); o.push_back((uint8_t)len); o.insert(o.end(), pl + 2, pl + 2 + len);
            push(pl[0] & 4 ? s ^ 1 : s, o); } break;
    case 3: if (plen >= 5) { int s = pl[0] & 3; put_hdr(o, 2, pl[0] >> 2 & 3 ? s : pl[0], g_sess_in, g_mock[s].pseq++);
            o.insert(o.end(), pl + 1, pl + plen); push(s, o); } break;
    case 4: if (plen >= 1) { int s = pl[0] & 3; put_hdr(o, 1, s, g_sess_in, g_mock[s].pseq++); o.insert(o.end(), pl + 1, pl + plen); push(s, o); } break;
    case 5: if (plen >= 1) { put_hdr(o, 5, 0xFF, 0, 0); o.insert(o.end(), pl + 1, pl + plen); push(pl[0] & 7, o); } break;
    case 6: if (plen >= 1) { put_hdr(o, 7, 0, 0, 0); o.insert(o.end(), pl + 1, pl + plen); push(pl[0] & 7, o); } break;
    default: if (plen >= 2) { static const int ty[5] = {3, 4, 6, 8, 9}; put_hdr(o, ty[pl[0] % 5], pl[1] & 3, g_sess_in, g_mock[pl[1] & 3].pseq++); o.insert(o.end(), pl + 2, pl + plen); push(pl[1] & 3, o); } break;
    }
    settle(1);
    if (ctl & 0x10) { int k = 1 + (dt & 3); for (int i = 0; i < k && mp5net_lockstep(); i++) { tick_once(i + dt); g_now_us += 16667; } }
    if (ctl & 0x20) poke();
}

#endif

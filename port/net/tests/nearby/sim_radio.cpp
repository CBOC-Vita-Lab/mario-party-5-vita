/* Simulated Vita ad hoc radio for host tests of Nearby (task M4-1). It implements the np_vita_radio_* API of vendor/vlink/vlink_vita_radio.h, which is
 * what the real vlink_vita.cpp (compiled here with fake psp2 headers, see build_nearby.sh) calls, so the host test runs the SAME ad hoc bring-up
 * state machine, the SAME PDP backend, the SAME link watch as the Vita build. Only the firmware is faked:
 *   - a "cell" is a set of processes on loopback that chose the same ad hoc group: each claims one of 16 UDP ports of its group's block (the group
 *     name hashes into one of 16 blocks, so a console with another group, or none, simply never hears the others, like a wrong group on the air);
 *   - a console's MAC is 02:4D:50:35:00:<slot>; a unicast PDP datagram goes to that slot's port, a broadcast to every other slot of the group;
 *   - bring-up: STARTING -> NetCheck DIALOG -> OPEN, then CLOSING -> DOWN on close; every phase takes wall time.
 * Environment (all optional):
 *   MP5SIM_RADIO_BASE=P       first UDP port of the simulated air (default 24800; the test runner gives every case its own)
 *   MP5SIM_GROUP=NAME         the ad hoc group this console asks for (default MP5VITA1); different groups cannot hear each other
 *   MP5SIM_DIALOG_MS=n        time from begin_link to OPEN (default 400: 100 STARTING, the rest the dialog)
 *   MP5SIM_DIALOG=cancel|fail|hang   the dialog is cancelled by the player / the firmware refuses (adhocctl error) / never ends
 *   MP5SIM_CLOSE_MS=n         CLOSING time after close (default 150)
 *   MP5SIM_DROP_AFTER_MS=n    the cell is "gone" n ms after OPEN (the radio closes itself, like a Vita walked out of range)
 *   MP5SIM_RADIO_LOSS=p       probability 0..1 that a received datagram is dropped
 * Host test code only; never part of the Vita build. */
#include "vlink_vita_radio.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" void np_vita_lan_frame(void);   // vlink_vita.cpp: the link watch and NpNetPoll, run first by the real pump

namespace {
const unsigned kSlots = 16;
struct Sim {
    NpRadioPhase phase = NP_RADIO_DOWN;
    NpRadioStatus status = NP_RADIO_OK;
    const char* stage = "module_net";
    uint32_t sce_error = 0, dropped = 0;
    int fd = -1, slot = -1;
    unsigned base = 0;
    uint64_t t0 = 0, t_open = 0;
    bool configured = false;
    unsigned dialog_ms = 400, close_ms = 150, drop_after_ms = 0;
    int dialog_mode = 0;  // 0 ok, 1 cancel, 2 fail, 3 hang
    double loss = 0;
    uint64_t rng = 88172645463325252ull;
} S;

uint64_t now_ms() { timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000 + (uint64_t)ts.tv_nsec / 1000000; }
unsigned env_u(const char* k, unsigned d) { const char* v = getenv(k); return v && *v ? (unsigned)strtoul(v, nullptr, 0) : d; }
double rnd() { S.rng ^= S.rng << 13; S.rng ^= S.rng >> 7; S.rng ^= S.rng << 17; return (double)(S.rng >> 11) / 9007199254740992.0; }
void configure() {
    if (S.configured) return;
    S.configured = true;
    S.dialog_ms = env_u("MP5SIM_DIALOG_MS", 400);
    S.close_ms = env_u("MP5SIM_CLOSE_MS", 150);
    S.drop_after_ms = env_u("MP5SIM_DROP_AFTER_MS", 0);
    const char* d = getenv("MP5SIM_DIALOG");
    S.dialog_mode = !d ? 0 : !strcmp(d, "cancel") ? 1 : !strcmp(d, "fail") ? 2 : !strcmp(d, "hang") ? 3 : 0;
    const char* l = getenv("MP5SIM_RADIO_LOSS");
    S.loss = l ? atof(l) : 0;
    S.rng ^= (uint64_t)getpid() * 0x9E3779B97F4A7C15ull;
    const char* g = getenv("MP5SIM_GROUP");
    uint32_t h = 2166136261u;
    for (const char* c = g && *g ? g : "MP5VITA1"; *c; c++) { h ^= (uint8_t)*c; h *= 16777619u; }
    S.base = env_u("MP5SIM_RADIO_BASE", 24800) + (h % 16) * kSlots;
}
void sock_close() { if (S.fd >= 0) { close(S.fd); S.fd = -1; } S.slot = -1; }
bool sock_open() {
    S.fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (S.fd < 0) return false;
    fcntl(S.fd, F_SETFL, fcntl(S.fd, F_GETFL, 0) | O_NONBLOCK);
    for (unsigned i = 0; i < kSlots; i++) {
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons((uint16_t)(S.base + i));
        if (bind(S.fd, (sockaddr*)&a, sizeof a) == 0) { S.slot = (int)i; return true; }
    }
    sock_close();
    return false;
}
void go_down(NpRadioStatus st, const char* stage, uint32_t err) { sock_close(); S.phase = NP_RADIO_DOWN; S.status = st; S.stage = stage; S.sce_error = err; }
void go_closing() { sock_close(); S.phase = NP_RADIO_CLOSING; S.t0 = now_ms(); S.stage = "close"; }
}  // namespace

extern "C" NpRadioStatus np_vita_radio_begin_link(void) {
    configure();
    if (S.phase == NP_RADIO_CLOSING) return NP_RADIO_AGAIN;
    if (S.phase != NP_RADIO_DOWN) return NP_RADIO_WRONG_PHASE;
    S.phase = NP_RADIO_STARTING; S.status = NP_RADIO_AGAIN; S.stage = "module_net"; S.sce_error = 0; S.t0 = now_ms();
    return NP_RADIO_AGAIN;
}
extern "C" void np_vita_radio_pump(void) {
    np_vita_lan_frame();   // as the real pump: the link watch first
    const uint64_t t = now_ms();
    switch (S.phase) {
    case NP_RADIO_STARTING:
        S.stage = "adhoc";
        if (t - S.t0 >= S.dialog_ms / 4) { S.phase = NP_RADIO_DIALOG; S.stage = "dialog_poll"; }
        break;
    case NP_RADIO_DIALOG:
        if (S.dialog_mode == 3) break;   // the dialog never ends
        if (t - S.t0 < S.dialog_ms) break;
        if (S.dialog_mode == 1) { go_down(NP_RADIO_CLOSED, "dialog_result", 1u /* SCE_COMMON_DIALOG_RESULT_USER_CANCELED */); break; }
        if (S.dialog_mode == 2) { go_down(NP_RADIO_CLOSED, "adhocctl", 0x80410B01u); break; }
        S.stage = "socket";
        if (!sock_open()) { go_down(NP_RADIO_LIMIT, "socket", 0x80410110u); break; }
        S.phase = NP_RADIO_OPEN; S.status = NP_RADIO_OK; S.stage = "active"; S.t_open = t;
        break;
    case NP_RADIO_OPEN:
        if (S.drop_after_ms && t - S.t_open >= S.drop_after_ms) { go_closing(); S.status = NP_RADIO_CLOSED; S.sce_error = 0x80410B0Au; }
        break;
    case NP_RADIO_CLOSING:
        if (t - S.t0 >= S.close_ms) { S.phase = NP_RADIO_DOWN; S.stage = "close"; }
        break;
    case NP_RADIO_DOWN: break;
    }
}
extern "C" int np_vita_radio_link_send(const uint8_t* mac, const void* bytes, size_t length) {
    if (S.phase != NP_RADIO_OPEN || S.fd < 0) return -1;
    if (length > 1444) return -1;   // the PDP limit: the link above fragments, so a longer send is a bug
    int sent = 0;
    for (unsigned i = 0; i < kSlots; i++) {
        if ((int)i == S.slot) continue;
        if (mac && !(mac[0] == 0x02 && mac[1] == 0x4D && mac[2] == 0x50 && mac[3] == 0x35 && mac[4] == 0 && mac[5] == i)) continue;
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = htons((uint16_t)(S.base + i));
        // the datagram carries the sender's slot in front, as the PDP header carries the sender's MAC
        uint8_t buf[1444 + 1];
        buf[0] = (uint8_t)S.slot;
        memcpy(buf + 1, bytes, length);
        if (sendto(S.fd, buf, length + 1, 0, (sockaddr*)&a, sizeof a) >= 0) sent++;
    }
    return (int)length;
}
extern "C" int np_vita_radio_link_recv(uint8_t mac[6], void* bytes, size_t capacity) {
    if (S.phase != NP_RADIO_OPEN || S.fd < 0) return -1;
    for (;;) {
        uint8_t buf[1444 + 8];
        ssize_t n = recv(S.fd, buf, sizeof buf, 0);
        if (n <= 1) return 0;
        if (S.loss > 0 && rnd() < S.loss) { S.dropped++; continue; }
        size_t len = (size_t)n - 1;
        if (len > capacity) len = capacity;
        memcpy(bytes, buf + 1, len);
        const uint8_t m[6] = {0x02, 0x4D, 0x50, 0x35, 0x00, buf[0]};
        memcpy(mac, m, 6);
        return (int)len;
    }
}
extern "C" bool np_vita_radio_link_mac(uint8_t mac[6]) {
    if (S.phase != NP_RADIO_OPEN || S.slot < 0) return false;
    const uint8_t m[6] = {0x02, 0x4D, 0x50, 0x35, 0x00, (uint8_t)S.slot};
    memcpy(mac, m, 6);
    return true;
}
extern "C" void np_vita_radio_close(void) {
    if (S.phase == NP_RADIO_DOWN || S.phase == NP_RADIO_CLOSING) return;
    go_closing(); S.status = NP_RADIO_CLOSED;
}
extern "C" void np_vita_radio_suspend(void) { np_vita_radio_close(); }
extern "C" bool np_vita_radio_closing(void) { return S.phase == NP_RADIO_CLOSING; }
extern "C" void np_vita_radio_snapshot(NpRadioSnapshot* out) {
    if (!out) return;
    memset(out, 0, sizeof *out);
    out->phase = S.phase; out->status = S.status; out->stage = S.stage; out->sce_error = S.sce_error; out->rx_dropped = S.dropped;
}
extern "C" void np_vita_radio_note_leftovers(const char*) {}
extern "C" void np_vita_radio_set_dialog_ready(bool) {}
extern "C" int np_vita_radio_dialog_prepare(bool) { return 0; }
extern "C" void np_vita_radio_dialog_render(void) {}
extern "C" bool np_vita_radio_dialog_active(void) { return S.phase == NP_RADIO_DIALOG; }

/* the platform glue the real Vita build gets from vlink_vita_radio.cpp (frame pump) and the rest of the platform layer */
extern "C" void NpNetFrame(void) { np_vita_radio_pump(); }
extern "C" int np_vita_online_ip_changed(void) { return 0; }

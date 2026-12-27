/* M5-3 wire fuzzing of the vendored datagram authentication (vendor/hdnet_auth.cpp, X25519 + XChaCha20-Poly1305 over any HdTx).
 * Two real wrappers (A under test, B its peer) are joined by in-memory transports; the fuzz input drives forged HELLO / DATA / BEACON datagrams into A,
 * flips bytes of genuine datagrams in flight, replays them, and sends real payloads both ways. Properties checked besides the sanitizers:
 *   every datagram A hands up is a payload B really sent (no forgery, no replay accepted twice) or an engine-shaped beacon.
 * Input = [flags][steps...]; step = [op][addr][len][data...]. */
#include "fuzz_common.h"
#include "hdnet_tx.h"

#include <deque>
#include <set>

static uint64_t g_now = 1000000;
extern "C" uint64_t hdnet_now_us(void) { return g_now; }
extern "C" void hdnet_sleep_us(unsigned) {}
static uint64_t g_rs = 0x9E3779B97F4A7C15ull;
namespace NpNet { bool SystemRandom(void*, void* out, size_t n) { for (size_t i = 0; i < n; i++) { g_rs ^= g_rs << 13; g_rs ^= g_rs >> 7; g_rs ^= g_rs << 17; ((uint8_t*)out)[i] = (uint8_t)g_rs; } return true; } }

struct Pkt { HdnetAddr from; std::vector<uint8_t> b; };
struct MemTx : HdTx {
    std::deque<Pkt> in, out; HdnetAddr self;
    bool open(uint16_t) override { return true; }
    void close() override {}
    int send(const HdnetAddr& to, const void* d, size_t n) override { Pkt p; p.from = to; p.b.assign((const uint8_t*)d, (const uint8_t*)d + n); out.push_back(p); return (int)n; }
    int broadcast(const void* d, size_t n) override { return send(self, d, n); }
    int recv(HdnetAddr* f, void* buf, size_t cap) override {
        if (in.empty()) return 0;
        Pkt p = in.front(); in.pop_front();
        size_t n = p.b.size() < cap ? p.b.size() : cap; if (n) memcpy(buf, p.b.data(), n); *f = p.from; return (int)n;
    }
    uint16_t local_port() const override { return 1; }
    const char* name() const override { return "mem"; }
};

static HdnetAddr addr(int i) { HdnetAddr a; a.ip = 0x0A000000u + (uint32_t)i; a.port = (uint16_t)(5000 + i); return a; }
static std::multiset<std::vector<uint8_t>> g_sent_by_b;
static uint64_t g_genuine = 0; /* genuine datagrams that got through (the property check is not vacuous) */

static void drain_a(HdTx* A) {
    for (int g = 0; g < 40; g++) {
        uint8_t buf[1500]; HdnetAddr f;
        int n = A->recv(&f, buf, sizeof buf);
        if (n <= 0) break;
        std::vector<uint8_t> v(buf, buf + n);
        bool beacon = n >= 4 && buf[0] == 'M' && buf[1] == 'H' && buf[3] == 7;
        auto it = g_sent_by_b.find(v);
        if (it == g_sent_by_b.end() && !beacon) { fprintf(stderr, "auth: A accepted a datagram B never sent (%d bytes)\n", n); abort(); }
        if (it != g_sent_by_b.end()) { g_sent_by_b.erase(it); g_genuine++; } /* each genuine datagram may be accepted once */
    }
}

static void fuzz_one(const uint8_t* d, size_t n) {
    if (n < 1) return;
    g_rs = 0x9E3779B97F4A7C15ull ^ d[0]; g_now = 1000000; g_sent_by_b.clear();
    hdnet_set_passcode((d[0] & 1) ? "1234" : "");
    MemTx* ia = new MemTx; MemTx* ib = new MemTx; ia->self = addr(1); ib->self = addr(2);
    HdTx* A = hdnet_tx_auth_wrap(ia); HdTx* B = hdnet_tx_auth_wrap(ib);
    A->open(1); B->open(1);
    if (d[0] & 2) hdnet_set_passcode((d[0] & 4) ? "1234" : "9999"); /* B with a different code: the keys must not match */
    const HdnetAddr aa = addr(1), ab = addr(2);
    std::vector<uint8_t> last;
    auto shuttle = [&](MemTx* from, HdTx* to_tx, MemTx* to_in, const HdnetAddr& as, const uint8_t* mut, size_t mutlen) {
        while (!from->out.empty()) {
            Pkt p = from->out.front(); from->out.pop_front();
            last = p.b;
            if (mutlen >= 2 && !p.b.empty()) p.b[mut[0] % p.b.size()] ^= mut[1] ? mut[1] : 1;
            p.from = as; to_in->in.push_back(p);
        }
        (void)to_tx;
    };
    size_t pos = 1; int guard = 0;
    while (pos + 3 <= n && guard++ < 300) {
        int op = d[pos] & 7, ai = d[pos + 1] & 7; size_t len = d[pos + 2]; pos += 3;
        if (len > n - pos) len = n - pos;
        const uint8_t* dat = d + pos; pos += len;
        std::vector<uint8_t> payload(dat, dat + len);
        g_now += 1000;
        switch (op) {
        case 0: { Pkt p; p.from = addr(ai); p.b = payload; ia->in.push_back(p); break; }
        case 1: { std::vector<uint8_t> pl(payload.begin() + (len > 2 ? 2 : 0), payload.end()); if (pl.size() > 1400) pl.resize(1400);
                  A->send(ab, pl.data(), pl.size()); shuttle(ia, B, ib, aa, len >= 2 ? dat : NULL, len >= 2 && (dat[2 > len ? 0 : 0] & 1) ? 2 : 0);
                  for (int g = 0; g < 8; g++) { uint8_t buf[1500]; HdnetAddr f; int r = B->recv(&f, buf, sizeof buf); if (r <= 0) break; }
                  shuttle(ib, A, ia, ab, NULL, 0); break; }
        case 2: { std::vector<uint8_t> pl(payload.begin() + (len > 2 ? 2 : 0), payload.end()); if (pl.size() > 1400) pl.resize(1400);
                  B->send(aa, pl.data(), pl.size()); g_sent_by_b.insert(pl);
                  shuttle(ib, A, ia, ab, len >= 2 ? dat : NULL, len >= 2 && (dat[0] & 0x80) ? 2 : 0); break; }
        case 3: if (!last.empty()) { Pkt p; p.from = ab; p.b = last; ia->in.push_back(p); } break;
        case 4: { Pkt p; p.from = addr(ai); p.b.assign(1, 0xE0); p.b.push_back(3); p.b.insert(p.b.end(), payload.begin(), payload.end()); p.b.resize(99, 0); ia->in.push_back(p); break; }
        case 5: { Pkt p; p.from = addr(ai); p.b.assign(1, 0xE1); p.b.insert(p.b.end(), payload.begin(), payload.end()); ia->in.push_back(p); break; }
        case 6: { Pkt p; p.from = addr(ai); p.b.assign(1, 0xE2); p.b.insert(p.b.end(), payload.begin(), payload.end()); ia->in.push_back(p); break; }
        default: g_now += (uint64_t)(len ? dat[0] : 1) * 100000ull; break;
        }
        A->service(); B->service();
        /* handshake traffic: A's hellos reach B, B's reach A, so the sessions come up */
        shuttle(ia, B, ib, aa, NULL, 0); shuttle(ib, A, ia, ab, NULL, 0);
        for (int g = 0; g < 4; g++) { uint8_t buf[1500]; HdnetAddr f; if (B->recv(&f, buf, sizeof buf) <= 0) break; }
        shuttle(ib, A, ia, ab, NULL, 0);
        drain_a(A);
    }
    delete A; delete B;
}

static std::vector<Bytes> make_seeds(void) {
    std::vector<Bytes> seeds;
    auto st = [](Bytes& in, int op, int ai, const Bytes& d) { in.push_back((uint8_t)op); in.push_back((uint8_t)ai); in.push_back((uint8_t)d.size()); in.insert(in.end(), d.begin(), d.end()); };
    Bytes hello(97, 0x42), data(60, 0x11), beacon = {'M', 'H', 0x53, 7, 'x', 'y'};
    Bytes payload = {0, 0, 'M', 'H', 0x53, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9}, flip = {5, 1, 'M', 'H', 0x53, 1, 1, 2, 3};
    for (int fl = 0; fl < 4; fl++) {
        Bytes in = {(uint8_t)fl};
        st(in, 1, 0, payload); st(in, 2, 0, payload); st(in, 7, 0, Bytes{3}); st(in, 2, 0, flip); st(in, 1, 0, flip); st(in, 3, 0, {});
        st(in, 4, 3, hello); st(in, 5, 2, data); st(in, 6, 1, beacon); st(in, 0, 2, data); st(in, 2, 0, payload);
        seeds.push_back(in);
    }
    return seeds;
}

int main(int argc, char** argv) { int rc = fuzz_main(argc, argv, "auth", fuzz_one, make_seeds()); printf("auth: %llu genuine datagrams were accepted across the run\n", (unsigned long long)g_genuine); return rc; }

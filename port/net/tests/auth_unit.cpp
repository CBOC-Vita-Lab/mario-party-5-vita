/* The datagram authentication of the direct paths (vendor/hdnet_auth.cpp) against someone on the same network: recorded traffic played back, another address,
 * another passcode, lost packets, strangers during a party.  In-memory transports and a virtual clock.  port/net/tests/sec_unit.sh */
#include "hdnet_tx.h"
#include <chrono>
#include <deque>
#include <set>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <vector>

static uint64_t g_now = 10000000;
extern "C" uint64_t hdnet_now_us(void) { return g_now; }
extern "C" void hdnet_sleep_us(unsigned) {}
extern "C" void hdnet_set_passcode(const char*);
int hdnet_test_code_runs(void);
static uint64_t g_rs = 88172645463325252ull;
static uint64_t rnd() { g_rs ^= g_rs << 13; g_rs ^= g_rs >> 7; g_rs ^= g_rs << 17; return g_rs; }
namespace NpNet { bool SystemRandom(void*, void* o, size_t n) { for (size_t i = 0; i < n; i++) ((uint8_t*)o)[i] = (uint8_t)(rnd() >> 11); return true; } }
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

typedef std::vector<uint8_t> Bytes;
struct Pkt { HdnetAddr a; Bytes b; uint32_t to = 0; };
static HdnetAddr addr(uint32_t i) { HdnetAddr a; a.ip = 0x0A000000u + i; a.port = 5000; return a; }
struct Net;
struct MemTx : HdTx {
    Net* net; HdnetAddr self; std::deque<Pkt> in;
    bool open(uint16_t) override { return true; }
    void close() override {}
    int send(const HdnetAddr& to, const void* d, size_t n) override;
    int broadcast(const void*, size_t n) override { return (int)n; }
    int recv(HdnetAddr* f, void* buf, size_t cap) override {
        if (in.empty()) return 0;
        Pkt p = in.front(); in.pop_front();
        size_t n = p.b.size() < cap ? p.b.size() : cap; memcpy(buf, p.b.data(), n); *f = p.a; return (int)n;
    }
    uint16_t local_port() const override { return 5000; }
    const char* name() const override { return "mem"; }
};
struct Net {
    std::vector<MemTx*> t; std::vector<Pkt> log; int loss = 0; bool cut = false;   /* log: everything on the air, a = the sender */
    void deliver(const HdnetAddr& from, const HdnetAddr& to, const Bytes& b) { for (MemTx* m : t) if (m->self.ip == to.ip) { Pkt p; p.a = from; p.b = b; m->in.push_back(p); } }
} N;
int MemTx::send(const HdnetAddr& to, const void* d, size_t n) {
    Pkt p; p.a = self; p.b.assign((const uint8_t*)d, (const uint8_t*)d + n);
    p.to = to.ip; net->log.push_back(p);
    if (!net->cut && (int)(rnd() % 100) >= net->loss) net->deliver(self, to, p.b);
    return (int)n;
}
struct Con { MemTx* m; HdTx* x; std::vector<std::string> got; std::vector<HdnetAddr> from; };
static Con con(uint32_t ip) { Con c; c.m = new MemTx; c.m->net = &N; c.m->self = addr(ip); c.x = hdnet_tx_auth_wrap(c.m); c.x->open(0); N.t.push_back(c.m); return c; }
static void pull(Con& c) { char b[1500]; HdnetAddr f; for (int i = 0; i < 64; i++) { int n = c.x->recv(&f, b, sizeof b); if (n <= 0) break; c.got.push_back(std::string(b, (size_t)n)); c.from.push_back(f); } }
/* both sides talk like the engine does (repeats every 20 ms) */
static bool talk(Con& a, Con& b, int rounds, const char* msg = "hello") {
    size_t ga = a.got.size(), gb = b.got.size();
    for (int i = 0; i < rounds; i++) { a.x->send(b.m->self, msg, strlen(msg)); b.x->send(a.m->self, msg, strlen(msg)); g_now += 20000; for (int k = 0; k < 4; k++) { pull(a); pull(b); } }
    return a.got.size() > ga && b.got.size() > gb;
}
static void drop(Con& c) { for (size_t i = 0; i < N.t.size(); i++) if (N.t[i] == c.m) N.t.erase(N.t.begin() + (long)i); delete c.x; }
static size_t count(const Con& c, const char* s) { size_t n = 0; for (auto& g : c.got) n += g == s; return n; }

int main() {
    hdnet_set_passcode("");
    { /* two honest consoles; then a recording of all of it is played back to A: from B's address after a silence, and from a stranger's address */
        Con a = con(1), b = con(2);
        CHECK(talk(a, b, 10));
        a.got.clear();
        b.x->send(a.m->self, "once", 4); pull(a);
        CHECK(count(a, "once") == 1);
        std::vector<Pkt> rec = N.log;
        N.cut = true;   /* what A answers from here on reaches nobody (the recorder can only play back) */
        for (int pass = 0; pass < 3; pass++) {
            g_now += pass == 1 ? 1500000 : 12000000;
            for (uint32_t from : {2u, 77u}) for (auto& p : rec) if (p.a.ip == b.m->self.ip) { N.deliver(addr(from), a.m->self, p.b); pull(a); }
            for (auto& p : rec) if (p.a.ip == a.m->self.ip) { N.deliver(addr(2), a.m->self, p.b); pull(a); }   /* its own packets thrown back */
        }
        CHECK(count(a, "once") == 1); CHECK(a.got.size() == 1);
        /* no counter is used twice with one key: the same words never give the same bytes again */
        std::set<Bytes> seen; for (auto& p : rec) if (p.a.ip == a.m->self.ip && p.b[0] == 0xE1) seen.insert(p.b);
        size_t at = N.log.size();
        for (int i = 0; i < 20; i++) { a.x->send(addr(2), "hello", 5); a.x->send(addr(77), "hello", 5); }
        for (size_t i = at; i < N.log.size(); i++) if (N.log[i].b[0] == 0xE1) CHECK(seen.insert(N.log[i].b).second);
        N.cut = false;
        g_now += 100000;
        CHECK(talk(a, b, 20)); /* and the two still understand each other */
        drop(a); drop(b);
    }
    { /* one side loses its half (its table was needed for others): they meet again by themselves */
        Con a = con(1), b = con(2);
        CHECK(talk(a, b, 10));
        g_now += 15000000;
        for (uint32_t i = 0; i < 40; i++) { b.x->send(addr(100 + i), "x", 1); }
        CHECK(talk(a, b, 250));
        size_t n = b.got.size(); a.x->send(b.m->self, "after", 5); pull(b); CHECK(b.got.size() == n + 1);
        drop(a); drop(b);
    }
    { /* identity: the same console from a new address keeps its id, a stranger has another; during a party only known consoles are answered */
        Con a = con(1), b = con(2), c = con(3);
        CHECK(talk(a, b, 10));
        uint8_t ida[12], idb[12], own[12], idn[12];
        CHECK(a.x->keyed() && a.x->peer_id(addr(2), idb) && b.x->own_id(own) && !memcmp(idb, own, 12));
        CHECK(!a.x->peer_id(addr(3), ida));
        a.x->admit_new(false);
        size_t at = N.log.size();
        CHECK(!talk(c, a, 20));
        CHECK(!a.x->peer_id(addr(3), idn)); size_t sums = 0;
        for (size_t i = at; i < N.log.size(); i++) if (N.log[i].a.ip == 1 && N.log[i].b[0] == 0xE0 && (N.log[i].b[2] & 2)) sums++;
        CHECK(sums == 0); /* nothing was computed for the stranger */
        b.m->self = addr(9);
        for (int i = 0; i < 20 && !a.x->peer_id(addr(9), idn); i++) { b.x->send(addr(1), "moved", 5); g_now += 20000; for (int k = 0; k < 4; k++) { pull(a); pull(b); } if (i > 10) g_now += 200000; }
        /* b still has its old session with A's address: A finds it at the new one after the silence probe */
        for (int i = 0; i < 200 && !a.x->peer_id(addr(9), idn); i++) { b.x->send(addr(1), "moved", 5); g_now += 20000; for (int k = 0; k < 4; k++) { pull(a); pull(b); } }
        CHECK(a.x->peer_id(addr(9), idn) && !memcmp(idn, idb, 12));
        a.x->admit_new(true);
        CHECK(talk(c, a, 60));
        CHECK(a.x->peer_id(addr(3), idn) && memcmp(idn, idb, 12));
        drop(a); drop(b); drop(c);
    }
    { /* passcodes */
        hdnet_set_passcode("QX7MPA");
        Con a = con(1), b = con(2); a.x->room(true); b.x->room(false);
        auto t0 = std::chrono::steady_clock::now();
        CHECK(talk(a, b, 10));
        printf("passcode: 2 derivations took %.1f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
        hdnet_set_passcode("QX7MPB"); /* both programs share this process's code: a session made with the old one is over at once */
        size_t n = a.got.size();
        std::deque<Pkt> none; b.m->in.swap(none);
        for (auto& p : N.log) if (p.a.ip == 2) N.deliver(addr(2), addr(1), p.b);
        pull(a); CHECK(a.got.size() == n);
        uint8_t id[12]; CHECK(!a.x->peer_id(addr(2), id));
        g_now += 2000000; CHECK(talk(a, b, 150));
        drop(a); drop(b);
        /* two consoles with different codes: b's side is computed while the other code is set */
        Con c = con(1), d = con(2); c.x->room(true); d.x->room(false);
        for (int i = 0; i < 200; i++) {
            hdnet_set_passcode("AAAAAA"); c.x->send(addr(2), "hi", 2); pull(c);
            hdnet_set_passcode("BBBBBB"); d.x->send(addr(1), "hi", 2); pull(d);
            g_now += 20000;
        }
        CHECK(c.got.empty() && d.got.empty());
        drop(c); drop(d);
        hdnet_set_passcode("");
    }
    { /* a stranger and a room with a passcode: he gets no mac (with one he could try codes at home), whatever he sends, and costs the host nothing slow */
        hdnet_set_passcode("4711"); N.log.clear();
        Con h = con(1); const int r0 = hdnet_test_code_runs(); h.x->room(true); CHECK(hdnet_test_code_runs() == r0 + 1);
        auto hello = [](const uint8_t* pk, const uint8_t* n, const uint8_t* echo, const uint8_t* salt, int flags) {
            Bytes b(99, 0); b[0] = 0xE0; b[1] = 3; b[2] = (uint8_t)flags; memcpy(&b[3], pk, 32); memcpy(&b[35], n, 16); if (echo) memcpy(&b[51], echo, 16); if (salt) memcpy(&b[67], salt, 16);
            for (int i = 0; i < 16 && (flags & 2); i++) b[(size_t)(83 + i)] = (uint8_t)rnd();
            return b; };
        auto last = [](uint32_t to) -> const Bytes* { for (size_t i = N.log.size(); i-- > 0;) if (N.log[i].a.ip == addr(1).ip && N.log[i].to == addr(to).ip && N.log[i].b[0] == 0xE0) return &N.log[i].b; return NULL; };
        uint8_t pk[32], n[16]; NpNet::SystemRandom(0, pk, 32); NpNet::SystemRandom(0, n, 16);
        for (int round = 0; round < 30; round++) for (int flags : {1, 0, 3, 2}) {
            const Bytes* l = last(66); Bytes seen = l ? *l : Bytes();
            N.deliver(addr(66), addr(1), hello(pk, n, seen.empty() ? NULL : &seen[35], seen.empty() ? NULL : &seen[67], flags)); pull(h); g_now += 70000;
        }
        size_t macs = 0, hellos = 0;
        for (auto& p : N.log) if (p.a.ip == addr(1).ip && p.b[0] == 0xE0) { hellos++; for (int i = 83; i < 99; i++) if (p.b[(size_t)i] || (p.b[2] & 2)) { macs++; break; } }
        CHECK(hellos > 0); CHECK(macs == 0); CHECK(hdnet_test_code_runs() == r0 + 1);
        drop(h);
    }
    for (int rate : {60, 1000}) { /* and he keeps nobody out: `rate` packets a second with a new key each, a guest with the right code gets in at once */
        hdnet_set_passcode("QX7MPA"); int in = 0; const int runs = 20; uint64_t worst = 0;
        for (int k = 0; k < runs; k++) {
            Con h = con(1), g = con(2); N.log.clear(); const int r0 = hdnet_test_code_runs(); h.x->room(true); g.x->room(false);
            uint8_t pk[32], n[16]; NpNet::SystemRandom(0, n, 16); uint64_t t0 = g_now, evil = 0, join = 0; bool ok = false; Bytes hn;
            for (; g_now - t0 < 10000000 && !ok; g_now += 16667) {
                while (evil <= g_now - t0) {
                    NpNet::SystemRandom(0, pk, 32); Bytes b(99, 0); b[0] = 0xE0; b[1] = 3; b[2] = 3; memcpy(&b[3], pk, 32); memcpy(&b[35], n, 16);
                    for (size_t i = N.log.size(); i-- > 0;) if (N.log[i].a.ip == addr(1).ip && N.log[i].to == addr(66).ip) { memcpy(&b[51], &N.log[i].b[35], 16); memcpy(&b[67], &N.log[i].b[67], 16); break; }
                    N.deliver(addr(66), addr(1), b); evil += (uint64_t)(1000000 / rate);
                }
                if (g_now - t0 >= 1000000 && join <= g_now - t0) { g.x->send(addr(1), "JOIN", 4); join = g_now - t0 + 250000; }
                for (int q = 0; q < 6; q++) pull(h);
                pull(g); if (count(h, "JOIN")) ok = true;
                if (N.log.size() > 4000) N.log.erase(N.log.begin(), N.log.begin() + 2000);
            }
            in += ok; if (g_now - t0 - 1000000 > worst) worst = g_now - t0 - 1000000;
            CHECK(hdnet_test_code_runs() == r0 + 2);   /* one in each program: the room's */
            drop(h); drop(g);
        }
        printf("passcode, a stranger with %d packets/s: guest in %d of %d, at most %.2f s\n", rate, in, runs, (double)worst / 1e6);
        CHECK(in == runs && worst < 2000000);
    }
    { /* the guests of a room among themselves (they learnt the salt from the host); another room with the same code has another salt; the first host opens again */
        hdnet_set_passcode("QX7MPA");
        Con h = con(1), g = con(2), k = con(3), h2 = con(4);
        h.x->room(true); g.x->room(false); k.x->room(false); h2.x->room(true);
        CHECK(talk(g, h, 10)); CHECK(talk(k, h, 10)); CHECK(talk(g, k, 10));
        g.x->room(false); CHECK(talk(g, h2, 60)); CHECK(!talk(g, k, 0));
        const int r0 = hdnet_test_code_runs();
        h.x->room(true); CHECK(hdnet_test_code_runs() == r0);   /* same link, same code: the same room key */
        k.x->room(false); CHECK(talk(k, h, 10));
        drop(h); drop(g); drop(k); drop(h2);
        /* a guest who was told a code does not end up in a room without one, nor the other way round */
        Con o = con(1), j = con(2);
        for (int i = 0; i < 100; i++) {
            hdnet_set_passcode(""); if (!i) o.x->room(true); o.x->send(addr(2), "hi", 2); pull(o);
            hdnet_set_passcode("QX7MPA"); if (!i) j.x->room(false); j.x->send(addr(1), "hi", 2); pull(j);
            g_now += 20000;
        }
        CHECK(o.got.empty() && j.got.empty());
        drop(o); drop(j); hdnet_set_passcode("");
    }
    { /* a bad radio: 40 % loss, 30 pairs: every one gets through, nothing arrives twice */
        for (int k = 0; k < 30; k++) {
            Con a = con(1), b = con(2);
            N.loss = 40;
            CHECK(talk(a, b, 200));
            size_t sent = 200; CHECK(a.got.size() <= sent && b.got.size() <= sent && a.got.size() > 60 && b.got.size() > 60);
            N.loss = 0;
            drop(a); drop(b);
        }
    }
    printf(fails ? "auth_unit: %d FAILED\n" : "auth_unit: all passed\n", fails);
    return fails != 0;
}

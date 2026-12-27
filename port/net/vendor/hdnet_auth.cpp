/* hdnet datagram authentication for the direct paths (plain UDP / same Wi-Fi / ad hoc "Nearby").
 *
 * This wrapper sits between the engine and any HdTx and makes every game datagram an XChaCha20-Poly1305 message (monocypher), keyed per pair of consoles:
 *   HELLO  0xE0 | ver 3 | flags | pub[32] | nonce[16] | echo[16] | salt[16] | mac[16]
 *   DATA   0xE1 | ctr[8] | cipher | mac[16]      the engine datagram, associated data = the header
 *   BEACON 0xE2 | payload                        unauthenticated, ONLY engine beacons (LAN discovery) are accepted in this form
 * pub is the sender's X25519 key (made when the link opens; it is the console's identity for the engine, peer_id()).
 *   room salt   = 16 random bytes the host makes when it opens a room with a passcode; zero = no passcode.  A joiner takes it from the console it joins.
 *   code key    = Argon2id(passcode, room salt), nothing without a passcode: ONE slow derivation per room and console, on a thread of its own
 *   pair key    = BLAKE2b(X25519(my_sk, peer_pk) | lower_pk | higher_pk | code key)     the same for the life of both keys
 *   session key = BLAKE2b[pair key](label | nonce of the lower | nonce of the higher)
 *   mac         = BLAKE2b[pair key](the HELLO up to there)
 * The scheme is the one np_peer (vlink/online) uses for the internet path: both sides bring a random nonce, a key is only taken into use when the other side
 * has echoed OUR nonce under the pair key, and each of our nonces is used for at most one session key.  So a recorded HELLO can neither bring an old key
 * back (its counters would start over: repeated nonces, and recorded DATA would be accepted again) nor take an address over.
 *   1. A -> B  nonce a                2. B -> A  nonce b, echo a   (cheap: nothing is computed for an address that has not echoed)
 *   3. A -> B  nonce a, echo b, mac   4. B -> A  nonce b, echo a, mac   (B has the key; A has it when this arrives)
 * WHO SHOWS A MAC FIRST: the console that started the conversation (its engine sent something to that address: a guest to its host, the guests of one room to
 * each other).  A mac made with a passcode lets the one who gets it try codes at home, so a host never sends one to an address its engine has not
 * written to before that address has shown a right one: a stranger on the network learns nothing from it.
 * The two directions use different nonce prefixes, a 64-packet replay window rejects duplicates and old frames.
 * What stays: whoever a GUEST asks to be let in (a console that pretends to be the room, an active man in the middle) gets the guest's mac and can try codes
 * against it, at the price of one Argon2id (2 MiB, 8 passes) each: a code of 6 or more random characters holds, 4 digits do not.  And without a passcode
 * there is no protection against someone who answers the HELLO first.
 * The internet path does not use this wrapper: it is keyed per pair by the service inside np_peer (vlink/online). */
#include "hdnet_tx.h"
#include "vlink/online/third_party/monocypher/monocypher.h"

#include <string.h>
#include <stdlib.h>
#ifndef MP5_CODE_INLINE
#include <pthread.h>
#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#endif
#endif

namespace NpNet { bool SystemRandom(void*, void* out, size_t n); }

namespace {

enum { T_HELLO = 0xE0, T_DATA = 0xE1, T_BEACON = 0xE2, HELLO_VER = 3, NONCE = 16, SALT = 16, H_PUB = 3, H_NONCE = H_PUB + 32, H_ECHO = H_NONCE + NONCE, H_SALT = H_ECHO + NONCE, H_MAC = H_SALT + SALT,
       HELLO_LEN = H_MAC + 16, DATA_OVERHEAD = 1 + 8 + 16, MAXS = 12, KNOWN = 8 };
enum { F_WANT = 1 /* the sender has no session: answer */, F_MAC = 2 };
#ifndef MP5_CODE_BLOCKS
#define MP5_CODE_BLOCKS 2048   /* KiB; the fuzz build makes it small */
#endif
enum { CODE_BLOCKS = MP5_CODE_BLOCKS, CODE_PASSES = 8 };

char g_pass[32];
uint32_t g_pass_gen;   /* counts changes: sessions made with another code end */

/* one slow derivation: passcode + room salt -> code key.  Runs on its own thread (0.2 to 0.4 s are guessed on the Vita: too long for a game step); MP5_CODE_INLINE
 * (unit tests with a virtual clock) does it on the spot.  Whoever sets `done` second frees it (the pattern of np_online.cpp's resolver). */
struct CodeJob { char pass[32]; uint8_t salt[SALT], key[32]; bool ok; int done; };
#ifdef MP5_CODE_INLINE
int g_code_runs;   /* the unit tests count them */
#endif
void code_derive(CodeJob* j) {
#ifdef MP5_CODE_INLINE
    g_code_runs++;
#endif
    void* work = malloc((size_t)CODE_BLOCKS * 1024);
    j->ok = work != NULL;
    if (!work) return;
    crypto_argon2_config cfg;
    cfg.algorithm = CRYPTO_ARGON2_ID; cfg.nb_blocks = CODE_BLOCKS; cfg.nb_passes = CODE_PASSES; cfg.nb_lanes = 1;
    crypto_argon2_inputs in;
    in.pass = (const uint8_t*)j->pass; in.pass_size = (uint32_t)strlen(j->pass); in.salt = j->salt; in.salt_size = SALT;
    crypto_argon2(j->key, 32, work, cfg, in, crypto_argon2_no_extras);
    free(work);
}
void code_free(CodeJob* j) { crypto_wipe(j, sizeof *j); free(j); }
#ifndef MP5_CODE_INLINE
void* code_thread(void* arg) {
    CodeJob* j = (CodeJob*)arg;
#ifdef __vita__
    sceKernelChangeThreadCpuAffinityMask(SCE_KERNEL_THREAD_ID_SELF, SCE_KERNEL_CPU_MASK_USER_1 | SCE_KERNEL_CPU_MASK_USER_2);
    sceKernelChangeThreadPriority(SCE_KERNEL_THREAD_ID_SELF, 0x10000100 + 20);
#endif
    code_derive(j);
    int expected = 0;
    if (!__atomic_compare_exchange_n(&j->done, &expected, 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) code_free(j);   /* nobody waits for it any more */
    return NULL;
}
#endif
/* started; without a thread to be had it is done here */
CodeJob* code_start(const char* pass, const uint8_t* salt) {
    CodeJob* j = (CodeJob*)calloc(1, sizeof *j);
    if (!j) return NULL;
    memcpy(j->pass, pass, sizeof j->pass); memcpy(j->salt, salt, SALT);
#ifndef MP5_CODE_INLINE
    pthread_t th;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 128 * 1024);
    const int rc = pthread_create(&th, &attr, code_thread, j);
    pthread_attr_destroy(&attr);
    if (rc == 0) { pthread_detach(th); return j; }
#endif
    code_derive(j);
    j->done = 1;
    return j;
}
void code_abandon(CodeJob* j) {
    int expected = 0;
    if (!__atomic_compare_exchange_n(&j->done, &expected, 2, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) code_free(j);   /* already done: ours to free */
}

struct Sess {
    bool used = false;
    HdnetAddr addr{};
    /* the session in use */
    bool est = false, low = false;
    uint8_t pub[32], my_n[NONCE], peer_n[NONCE], key[32];
    uint64_t tx_ctr = 1, rx_max = 0, rx_mask = 0;
    uint64_t last_hello_tx = 0, last_probe = 0, last_data_rx = 0, est_at = 0;
    /* the next handshake: a nonce of ours that no key was made with yet, the peer's newest nonce, and the pair key of the last public key looked at */
    uint8_t hs_my[NONCE], hs_peer[NONCE], ks_pub[32], ks[32];
    bool hs_peer_ok = false, ks_ok = false;
    bool mine = false;                       /* our engine wrote to this address before there was a session: we show our mac first */
    uint64_t last_echo = 0, ks_at = 0;       /* rate limits per address: answers without a mac, and key agreements with a new public key */
};

/* pair keys that completed a handshake: a console that moves to another address does not cost the slow derivation again, and stays welcome during a party */
struct Known { bool used = false; uint8_t pub[32], ks[32]; uint64_t at = 0; };

uint64_t nowus() { return hdnet_now_us(); }

class AuthTx : public HdTx {
public:
    explicit AuthTx(HdTx* in) : in_(in) {}
    ~AuthTx() override { drop_code(); delete in_; crypto_wipe(sk_, sizeof sk_); }
    bool open(uint16_t port) override {
        if (!in_->open(port)) return false;
        if (!NpNet::SystemRandom(0, sk_, 32)) return false;
        crypto_x25519_public_key(pk_, sk_);
        pass_gen_ = g_pass_gen;
        return true;
    }
    void close() override { in_->close(); forget(); }
    void set_fingerprint(uint32_t fp) override { in_->set_fingerprint(fp); }
    int send(const HdnetAddr& to, const void* data, size_t len) override {
        if (len > 1400) return -1;
        check_code();
        Sess* s = find(to, true);
        if (!s) return -1;
        const uint64_t t = nowus();
        if (!s->est) { s->mine = true; greet(s, false); return (int)len; } /* dropped until the key exists; the engine repeats everything */
        /* silence: the other side may have lost its half (its table was full, someone sat on this address): offer a new handshake now and then */
        if (t - (s->last_data_rx ? s->last_data_rx : s->est_at) > 2000000ull && t - s->last_probe > 1000000ull) { s->last_probe = t; greet(s, true); }
        uint8_t b[1500];
        b[0] = T_DATA;
        uint64_t c = s->tx_ctr++;
        for (int i = 0; i < 8; i++) b[1 + i] = (uint8_t)(c >> (56 - 8 * i));
        uint8_t nonce[24];
        make_nonce(nonce, s->low, c);
        crypto_aead_lock(b + 9, b + 9 + len, s->key, nonce, b, 9, (const uint8_t*)data, len);
        return in_->send(to, b, len + DATA_OVERHEAD) >= 0 ? (int)len : -1;
    }
    int broadcast(const void* data, size_t len) override {
        uint8_t b[1500];
        if (len > 1400) return -1;
        b[0] = T_BEACON;
        memcpy(b + 1, data, len);
        return in_->broadcast(b, len + 1) >= 0 ? (int)len : -1;
    }
    int recv(HdnetAddr* from, void* buf, size_t cap) override {
        check_code();
        for (int guard = 0; guard < 16; guard++) {
            uint8_t b[1600];
            HdnetAddr f;
            int n = in_->recv(&f, b, sizeof b);
            if (n <= 0) return n;
            if (b[0] == T_BEACON) {
                /* only the engine's beacon type may travel unauthenticated: "MH" proto type 7 */
                if (n >= 5 && b[1] == 'M' && b[2] == 'H' && b[4] == 7 && (size_t)(n - 1) <= cap) { memcpy(buf, b + 1, n - 1); *from = f; return n - 1; }
                continue;
            }
            if (b[0] == T_HELLO && n == HELLO_LEN && b[1] == HELLO_VER) { on_hello(f, b); continue; }
            if (b[0] == T_DATA && n > DATA_OVERHEAD) {
                Sess* s = find(f, false);
                if (!s || !s->est) continue;
                uint64_t c = 0;
                for (int i = 0; i < 8; i++) c = (c << 8) | b[1 + i];
                if (c == 0 || replay(s, c)) continue;
                size_t len = (size_t)n - DATA_OVERHEAD;
                if (len > cap) continue;
                uint8_t nonce[24];
                make_nonce(nonce, !s->low, c); /* the sender's direction */
                if (crypto_aead_unlock((uint8_t*)buf, b + 9 + len, s->key, nonce, b, 9, b + 9, len) != 0) continue;
                mark(s, c);
                s->last_data_rx = nowus();
                *from = f;
                return (int)len;
            }
        }
        return 0;
    }
    void service() override { in_->service(); }
    uint16_t local_port() const override { return in_->local_port(); }
    const char* name() const override { return "udp+auth"; }
    int path_kind(const HdnetAddr& a) const override { return in_->path_kind(a); }
    bool authenticated() const override { return true; }
    bool keyed() const override { return true; }
    bool peer_id(const HdnetAddr& a, uint8_t out[HD_ID_LEN]) const override {
        for (const Sess& s : s_) if (s.used && s.est && s.addr.ip == a.ip && s.addr.port == a.port) { memcpy(out, s.pub, HD_ID_LEN); return true; }
        return false;
    }
    bool own_id(uint8_t out[HD_ID_LEN]) const override { memcpy(out, pk_, HD_ID_LEN); return true; }
    void admit_new(bool on) override { admit_ = on; }
    void room(bool host) override {
        check_code();
        host_ = host;
        if (host) {
            learn_ = false;
            if (!g_pass[0]) return;
            if (!own_salt_) { uint8_t n[SALT]; if (!NpNet::SystemRandom(0, n, SALT)) return; take_salt(n); own_salt_ = true; }
            (void)code_key();   /* starts it now, while the room opens */
        } else learn_ = true;   /* the next room may have another salt */
    }

private:
    static void make_nonce(uint8_t n[24], bool dir, uint64_t c) {
        memset(n, 0, 24);
        n[0] = dir ? 1 : 2;
        for (int i = 0; i < 8; i++) n[16 + i] = (uint8_t)(c >> (56 - 8 * i));
    }
    Sess* find(const HdnetAddr& a, bool create) {
        for (Sess& s : s_) if (s.used && s.addr.ip == a.ip && s.addr.port == a.port) return &s;
        if (!create) return NULL;
        for (Sess& s : s_) if (!s.used) return fresh(&s, a);
        /* Evict unestablished entries first, then HELLO-only entries that never sent valid DATA,
         * and only evict an active authenticated peer if it has been idle >= 10 s. */
        Sess* v = NULL;
        for (Sess& s : s_) if (!s.est && (!v || s.last_hello_tx < v->last_hello_tx)) v = &s;
        if (!v) {
            for (Sess& s : s_) if (s.last_data_rx == 0 && (!v || s.last_hello_tx < v->last_hello_tx)) v = &s;
        }
        if (!v) {
            uint64_t t = nowus();
            for (Sess& s : s_) {
                if (s.last_data_rx != 0 && t - s.last_data_rx >= 10000000ull &&
                    (!v || s.last_data_rx < v->last_data_rx)) {
                    v = &s;
                }
            }
        }
        if (!v) return NULL;
        return fresh(v, a);
    }
    static Sess* fresh(Sess* s, const HdnetAddr& a) {
        crypto_wipe(s, sizeof *s);
        *s = Sess();
        if (!NpNet::SystemRandom(0, s->hs_my, NONCE)) return NULL;   /* no randomness, no session */
        s->used = true; s->addr = a;
        return s;
    }
    void forget() {
        for (Sess& s : s_) { crypto_wipe(&s, sizeof s); s = Sess(); }
        for (Known& k : known_) { crypto_wipe(&k, sizeof k); k = Known(); }
    }
    /* another passcode: whoever was let in with the old one (or without one) has to show the new one */
    void check_code() {
        if (pass_gen_ == g_pass_gen) return;
        pass_gen_ = g_pass_gen;
        forget();
        drop_code();
        have_salt_ = own_salt_ = false; memset(salt_, 0, SALT);
        learn_ = !host_;
        if (host_) room(true);
    }
    void drop_code() {
        if (job_) { code_abandon(job_); job_ = NULL; }
        code_ok_ = false; crypto_wipe(code_, sizeof code_);
    }
    void take_salt(const uint8_t* n) {
        memcpy(salt_, n, SALT); have_salt_ = true; own_salt_ = false;
        drop_code();
        /* pair keys made with the old one are of no use; sessions that exist go on */
        for (Known& k : known_) { crypto_wipe(&k, sizeof k); k = Known(); }
        for (Sess& s : s_) s.ks_ok = false;
    }
    /* the code key of this room, NULL while it is not known yet (no salt, or still being computed) */
    const uint8_t* code_key() {
        if (code_ok_) return code_;
        if (!have_salt_) return NULL;
        if (!job_) {
            const uint64_t t = nowus();
            if (last_job_ && t - last_job_ < 250000 && !host_) return NULL;   /* (someone who offers one salt after the other) */
            last_job_ = t;
            job_ = code_start(g_pass, salt_);
            if (!job_) return NULL;
        }
        if (!__atomic_load_n(&job_->done, __ATOMIC_ACQUIRE)) return NULL;
        code_ok_ = job_->ok;
        if (code_ok_) memcpy(code_, job_->key, 32);
        code_free(job_); job_ = NULL;
        return code_ok_ ? code_ : NULL;
    }

    void put_hello(Sess* s, const uint8_t* nonce, const uint8_t* echo, bool mac, bool want) {
        uint8_t b[HELLO_LEN];
        memset(b, 0, sizeof b);
        b[0] = T_HELLO; b[1] = HELLO_VER; b[2] = (uint8_t)((want ? F_WANT : 0) | (mac ? F_MAC : 0));
        memcpy(b + H_PUB, pk_, 32);
        memcpy(b + H_NONCE, nonce, NONCE);
        if (echo) memcpy(b + H_ECHO, echo, NONCE);
        if (g_pass[0] && have_salt_) memcpy(b + H_SALT, salt_, SALT);
        if (mac) crypto_blake2b_keyed(b + H_MAC, 16, s->ks, 32, b, H_MAC);
        s->last_hello_tx = nowus();
        in_->send(s->addr, b, sizeof b);
    }
    /* our side of the next handshake, at most 10 a second */
    void greet(Sess* s, bool force) {
        if (!force && nowus() - s->last_hello_tx < 100000) return;
        put_hello(s, s->hs_my, s->hs_peer_ok ? s->hs_peer : NULL, false, true);
    }
    Known* known(const uint8_t* pub) {
        for (Known& k : known_) if (k.used && !memcmp(k.pub, pub, 32)) return &k;
        return NULL;
    }
    void remember(const uint8_t* pub, const uint8_t* ks) {
        const uint64_t t = nowus();
        Known* v = known(pub);
        for (Known& k : known_) if (!v && !k.used) v = &k;
        if (!v) { /* the one used longest ago, but never one that is talking to us right now */
            for (Known& k : known_) {
                bool busy = false;
                for (const Sess& s : s_) if (s.used && s.est && !memcmp(s.pub, k.pub, 32) && s.last_data_rx && t - s.last_data_rx < 30000000ull) busy = true;
                if (!busy && (!v || k.at < v->at)) v = &k;
            }
        }
        if (!v) return;
        v->used = true; v->at = t;
        if (v->pub != pub) memcpy(v->pub, pub, 32);
        if (v->ks != ks) memcpy(v->ks, ks, 32);
    }
    /* s->ks for this public key; false: a key no console can have, or the code key is not there yet */
    bool pair_key(Sess* s, const uint8_t* pub) {
        if (s->ks_ok && !memcmp(s->ks_pub, pub, 32)) return true;
        const uint8_t* code = g_pass[0] ? code_key() : NULL;
        if (g_pass[0] && !code) return false;
        if (const Known* k = known(pub)) { memcpy(s->ks_pub, pub, 32); memcpy(s->ks, k->ks, 32); s->ks_ok = true; return true; }
        /* a stranger can only make us work from an address of his own (it echoed our nonce): four agreements a second each.  An honest console keeps its key. */
        const uint64_t t = nowus();
        if (!s->mine && s->ks_at && t - s->ks_at < 250000) return false;
        s->ks_at = t;
        s->ks_ok = false;
        uint8_t shared[32];
        static const uint8_t zero32[32] = {};
        crypto_x25519(shared, sk_, pub);
        if (crypto_verify32(shared, zero32) == 0) return false; /* low-order point: all-zero DH shared secret */
        const bool low = memcmp(pk_, pub, 32) < 0;
        crypto_blake2b_ctx c;
        crypto_blake2b_init(&c, 32);
        crypto_blake2b_update(&c, shared, 32);
        crypto_blake2b_update(&c, low ? pk_ : pub, 32);
        crypto_blake2b_update(&c, low ? pub : pk_, 32);
        if (code) crypto_blake2b_update(&c, code, 32);
        crypto_blake2b_final(&c, s->ks);
        memcpy(s->ks_pub, pub, 32);
        s->ks_ok = true;
        crypto_wipe(shared, 32);
        return true;
    }
    void on_hello(const HdnetAddr& f, const uint8_t* b) {
        const uint8_t *pub = b + H_PUB, *pn = b + H_NONCE, *echo = b + H_ECHO;
        const bool want = (b[2] & F_WANT) != 0, mac = (b[2] & F_MAC) != 0;
        if (memcmp(pk_, pub, 32) == 0) return; /* our own key reflected */
        if (!admit_ && !known(pub)) return;
        Sess* s = find(f, true);
        if (!s) return;
        const uint64_t t = nowus();
        const bool same = s->est && !memcmp(s->pub, pub, 32);
        if (same && !memcmp(pn, s->peer_n, NONCE) && !memcmp(echo, s->my_n, NONCE)) { /* the handshake of the session we have: our last answer was lost */
            if (want && t - s->last_hello_tx >= 100000 && pair_key(s, pub)) put_hello(s, s->my_n, s->peer_n, true, false);
            return;
        }
        /* a different key from an address we are talking to: a restarted console, or an attacker; it has to wait until the old one is silent */
        if (s->est && !same && s->last_data_rx && t - s->last_data_rx < 3000000ull) return;
        if (memcmp(echo, s->hs_my, NONCE) != 0) { /* it has not seen our nonce: nothing is proven, not even its address */
            /* a console that lost its half of the session sends no data any more: while data comes in this is an old or a forged HELLO */
            if (s->est && t - (s->last_data_rx ? s->last_data_rx : s->est_at) < 1000000ull) return;
            if (t - s->last_hello_tx >= 100000 || !s->est) put_hello(s, s->hs_my, pn, false, true);
            return;
        }
        memcpy(s->hs_peer, pn, NONCE); s->hs_peer_ok = true;
        if (g_pass[0] && learn_ && s->mine) { /* the console we ask to be let in names the room's salt */
            static const uint8_t zero[SALT] = {};
            const uint8_t* salt = b + H_SALT;
            if (!memcmp(salt, zero, SALT)) return;   /* a room without a passcode, and we were told one: not the room we mean */
            if (!have_salt_ || memcmp(salt, salt_, SALT) != 0) take_salt(salt);
        }
        if (!mac) {
            if (s->mine) { if (pair_key(s, pub)) put_hello(s, s->hs_my, pn, true, true); return; }
            /* it asked us: it goes first (see the top of the file).  Nothing is computed, and two consoles that both wait do not answer each other for ever */
            if (!s->last_echo || t - s->last_echo >= 100000) { s->last_echo = t; put_hello(s, s->hs_my, pn, false, true); }
            return;
        }
        if (!pair_key(s, pub)) return;
        uint8_t want_mac[16];
        crypto_blake2b_keyed(want_mac, 16, s->ks, 32, b, H_MAC);
        if (crypto_verify16(want_mac, b + H_MAC) != 0) return; /* another passcode, or forged */
        uint8_t next[NONCE];
        if (!NpNet::SystemRandom(0, next, NONCE)) return;
        memcpy(s->pub, pub, 32);
        memcpy(s->my_n, s->hs_my, NONCE);
        memcpy(s->peer_n, pn, NONCE);
        memcpy(s->hs_my, next, NONCE); s->hs_peer_ok = false;
        s->low = memcmp(pk_, pub, 32) < 0;
        static const char label[] = "MP5 session v3";
        crypto_blake2b_ctx c;
        crypto_blake2b_keyed_init(&c, 32, s->ks, 32);
        crypto_blake2b_update(&c, (const uint8_t*)label, sizeof label);
        crypto_blake2b_update(&c, s->low ? s->my_n : s->peer_n, NONCE);
        crypto_blake2b_update(&c, s->low ? s->peer_n : s->my_n, NONCE);
        crypto_blake2b_final(&c, s->key);
        s->est = true; s->tx_ctr = 1; s->rx_max = 0; s->rx_mask = 0; s->last_data_rx = 0; s->est_at = t;
        remember(pub, s->ks);
        if (s->mine) learn_ = false;   /* we are in: this is the room's salt, also towards the other guests */
        put_hello(s, s->my_n, s->peer_n, true, false);
    }
    static bool replay(Sess* s, uint64_t c) {
        if (c > s->rx_max) return false;
        uint64_t d = s->rx_max - c;
        return d >= 64 || (s->rx_mask >> d & 1);
    }
    static void mark(Sess* s, uint64_t c) {
        if (c > s->rx_max) { uint64_t sh = c - s->rx_max; s->rx_mask = sh >= 64 ? 0 : s->rx_mask << sh; s->rx_mask |= 1; s->rx_max = c; }
        else s->rx_mask |= 1ull << (s->rx_max - c);
    }
    HdTx* in_;
    uint8_t sk_[32], pk_[32];
    Sess s_[MAXS];
    Known known_[KNOWN];
    uint32_t pass_gen_ = 0;
    bool admit_ = true;
    /* the room */
    bool host_ = false, learn_ = true;           /* learn_: joining, the salt is taken from the console we ask */
    bool have_salt_ = false, own_salt_ = false;
    uint8_t salt_[SALT] = {}, code_[32] = {};
    bool code_ok_ = false;
    CodeJob* job_ = NULL;
    uint64_t last_job_ = 0;
};

} // namespace

extern "C" void hdnet_set_passcode(const char* code) {
    char n[sizeof g_pass];
    memset(n, 0, sizeof n);
    snprintf(n, sizeof n, "%s", code ? code : "");
    if (!memcmp(n, g_pass, sizeof n)) return;
    memcpy(g_pass, n, sizeof n);
    g_pass_gen++;
}
HdTx* hdnet_tx_auth_wrap(HdTx* inner) { return inner ? new AuthTx(inner) : NULL; }
#ifdef MP5_CODE_INLINE
int hdnet_test_code_runs(void) { return g_code_runs; }
#endif

/* hdnet transport interface: unreliable datagrams between peers addressed by (ip, port) in host byte order.
 * ip is a real IPv4 address on the UDP transport and the VLink virtual IP on the VLink transport. Polled, never blocks. */
#ifndef HDNET_TX_H
#define HDNET_TX_H

#include "hdnet.h"

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

struct HdTx {
    virtual ~HdTx() {}
    virtual bool open(uint16_t port) = 0;
    virtual void close() = 0;
    /* bytes sent or <0; a full buffer counts as sent (UDP) */
    virtual int send(const HdnetAddr& to, const void* data, size_t len) = 0;
    virtual int broadcast(const void* data, size_t len) = 0;
    /* one datagram: its length, 0 when nothing is waiting, <0 when the socket is broken */
    virtual int recv(HdnetAddr* from, void* buf, size_t cap) = 0;
    /* releases delayed (simulated) datagrams; called every pump */
    virtual void service() {}
    virtual uint16_t local_port() const = 0;
    virtual const char* name() const = 0;
    /* how the path to a peer runs, for the UI badge: 0 unknown, 1 LAN/direct, 2 internet P2P, 3 relay, 4 ad hoc */
    virtual int path_kind(const HdnetAddr&) const { return 0; }
    /* the engine's build+ruleset fingerprint, for transports that filter by it (VLink) */
    virtual void set_fingerprint(uint32_t) {}
    /* true when every datagram is already authenticated and encrypted by the path itself (the internet path, np_peer, keyed by the service's room key) */
    virtual bool authenticated() const { return false; }
    /* MP5, who is at the other end.  Two kinds of proof exist: a KEYED transport (hdnet_auth.cpp) knows the public key every datagram of an address was made
     * with: peer_id() gives its first HD_ID_LEN bytes (false: no session with that address), own_id() this console's.  On an authenticated transport that is not
     * keyed (the internet room) the address itself is the proof: only the member it was given to can send from it. */
    enum { HD_ID_LEN = 12 };
    virtual bool keyed() const { return false; }
    virtual bool peer_id(const HdnetAddr&, uint8_t[HD_ID_LEN]) const { return false; }
    virtual bool own_id(uint8_t[HD_ID_LEN]) const { return false; }
    /* false while a party runs: consoles whose key is not known yet get no answer (their handshakes would cost the running game time) */
    virtual void admit_new(bool) {}
    /* this console opens a room now (true) or asks to be let into one (false): a transport with a passcode prepares its room key */
    virtual void room(bool /*host*/) {}
};

extern "C" uint64_t hdnet_now_us(void);
extern "C" void hdnet_sleep_us(unsigned us);
HdTx* hdnet_tx_udp_create(void);
/* VLink builds only (hdnet_tx_vlink.cpp); null elsewhere. */
HdTx* hdnet_tx_vlink_create(void);
/* hdnet_auth.cpp: wraps a transport so every datagram is authenticated and encrypted (X25519 + XChaCha20-Poly1305). Takes ownership. */
HdTx* hdnet_tx_auth_wrap(HdTx* inner);

#endif

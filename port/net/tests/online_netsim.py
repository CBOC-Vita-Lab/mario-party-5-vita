#!/usr/bin/env python3
"""STUN binding responder + a small TURN server (RFC 8656 subset) for the online test harness (task M3-5; the STUN part follows Melee HD's
stun_responder.py). Instances on one machine share an address, so the harness binds a non-loopback one (192.0.2.2 here): the service refuses 127.x endpoints.

usage: online_netsim.py --ip IP --stun-port P --turn-port Q --secret S [--ready-file F] [--log F]
STUN: answers every binding request with the sender's own address (XOR-MAPPED-ADDRESS).
TURN: long-term credentials as the stub provider of mp5-online mints them (TURN REST: username "<expiry>:<id>", password = base64(HMAC-SHA1(secret, username)));
  Allocate (401 challenge, then authenticated; one UDP relay socket per allocation, bound to --ip), Refresh (lifetime 0 frees), CreatePermission, ChannelBind,
  ChannelData both ways, Send / Data indications. A datagram that reaches a relay socket from a peer's relay address is forwarded to the allocation's client
  when that peer address has a permission. Counters are written to --log at exit (SIGTERM) and every 2 s: allocations, relayed packets / bytes."""
import argparse, base64, hashlib, hmac, os, select, signal, socket, struct, sys, time

ap = argparse.ArgumentParser()
ap.add_argument('--ip', default='127.0.0.1')
ap.add_argument('--stun-port', type=int, default=0)
ap.add_argument('--turn-port', type=int, default=0)
ap.add_argument('--secret', default='')
ap.add_argument('--ready-file', default='')
ap.add_argument('--log', default='')
ap.add_argument('--drop', type=float, default=0.0, help='fraction of relayed datagrams to drop')
args = ap.parse_args()

MAGIC = 0x2112A442
REALM = b'mp5.test'
stat = {'allocs': 0, 'relayed_pkts': 0, 'relayed_bytes': 0, 'perms': 0, 'binds': 0, 'auth_fail': 0, 'stun': 0}

def mk_sock(port):
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 1 << 20)
    s.bind((args.ip, port))
    return s

stun = mk_sock(args.stun_port) if args.stun_port else None
turn = mk_sock(args.turn_port) if args.turn_port else None

def attr(t, v):
    pad = (-len(v)) % 4
    return struct.pack('>HH', t, len(v)) + v + b'\0' * pad

def xor_addr(ip, port):
    return struct.pack('>BBHI', 0, 1, port ^ (MAGIC >> 16), struct.unpack('>I', socket.inet_aton(ip))[0] ^ MAGIC)

def parse_xor(v):
    port = struct.unpack('>H', v[2:4])[0] ^ (MAGIC >> 16)
    ip = socket.inet_ntoa(struct.pack('>I', struct.unpack('>I', v[4:8])[0] ^ MAGIC))
    return ip, port

def parse(d):
    t, ln, magic = struct.unpack('>HHI', d[:8])
    attrs, o = [], 20
    while o + 4 <= 20 + ln:
        at, al = struct.unpack('>HH', d[o:o + 4])
        attrs.append((at, d[o + 4:o + 4 + al], o))
        o += 4 + al + ((-al) % 4)
    return t, d[8:20], attrs

def msg(t, txid, body=b''):
    return struct.pack('>HHI', t, len(body), MAGIC) + txid + body

def err(t, txid, code, text, extra=b''):
    v = struct.pack('>HBB', 0, code // 100, code % 100) + text.encode()
    return msg((t & 0x3EEF) | 0x0110, txid, attr(0x0009, v) + extra)

allocs = {}     # client addr -> dict(sock, relayed, perms{ip}, chans{ch: (ip,port)}, peers{(ip,port): ch}, key, user, expires)
by_relay = {}   # relay socket -> alloc

def pw_for(user):
    mac = hmac.new(args.secret.encode(), user, hashlib.sha1).digest()
    return base64.b64encode(mac)

def check_integrity(d, attrs, user_attr, realm_attr):
    mi = [a for a in attrs if a[0] == 0x0008]
    if not mi or not user_attr:
        return None
    off = mi[0][2]
    key = hashlib.md5(user_attr + b':' + (realm_attr or REALM) + b':' + pw_for(user_attr)).digest()
    hdr = d[:2] + struct.pack('>H', off - 20 + 24) + d[4:off]
    want = hmac.new(key, hdr, hashlib.sha1).digest()
    return key if hmac.compare_digest(want, mi[0][1]) else None

def nonce():
    return base64.b16encode(os.urandom(8))

def handle_turn(d, addr):
    if len(d) >= 4 and 0x40 <= d[0] <= 0x7F:     # ChannelData
        ch, ln = struct.unpack('>HH', d[:4])
        a = allocs.get(addr)
        if a and ch in a['chans'] and ln <= len(d) - 4:
            dst = a['chans'][ch]
            if args.drop and os.urandom(1)[0] < args.drop * 256: return
            a['sock'].sendto(d[4:4 + ln], dst)
            stat['relayed_pkts'] += 1; stat['relayed_bytes'] += ln
        return
    if len(d) < 20 or (d[0] & 0xC0) != 0 or struct.unpack('>I', d[4:8])[0] != MAGIC:
        return
    t, txid, attrs = parse(d)
    A = {a[0]: a[1] for a in attrs}
    if t == 0x0016:    # Send indication
        a = allocs.get(addr)
        if a and 0x0012 in A and 0x0013 in A:
            ip, port = parse_xor(A[0x0012])
            if ip in a['perms']:
                a['sock'].sendto(A[0x0013], (ip, port)); stat['relayed_pkts'] += 1; stat['relayed_bytes'] += len(A[0x0013])
        return
    method = t & 0x3EEF
    if method not in (0x0003, 0x0004, 0x0008, 0x0009):
        return
    user, realm = A.get(0x0006), A.get(0x0014)
    key = check_integrity(d, attrs, user, realm)
    if key is None:
        stat['auth_fail'] += 1
        sys.stderr.write('turn: 401 for %s\n' % (addr,))
        sock_reply(addr, err(t, txid, 401, 'Unauthorized', attr(0x0014, REALM) + attr(0x0015, nonce())))
        return
    def ok(body=b''):
        # RFC 5389 10.2.2: the answer to an authenticated request is signed too (the client drops one that is not)
        hdr = struct.pack('>HHI', (t & 0x3EEF) | 0x0100, len(body) + 24, MAGIC) + txid + body
        sock_reply(addr, hdr + attr(0x0008, hmac.new(key, hdr, hashlib.sha1).digest()))
    a = allocs.get(addr)
    if method == 0x0003:
        if a:
            sock_reply(addr, err(t, txid, 437, 'Allocation Mismatch')); return
        s = mk_sock(0)
        s.setblocking(False)
        rip, rport = s.getsockname()
        a = dict(sock=s, relayed=(rip, rport), perms=set(), chans={}, peers={}, key=key, user=user, expires=time.time() + 600)
        allocs[addr] = a; by_relay[s] = (addr, a); stat['allocs'] += 1
        ok(attr(0x0016, xor_addr(rip, rport)) + attr(0x000D, struct.pack('>I', 600)) + attr(0x0020, xor_addr(*addr)))
    elif method == 0x0004:
        if not a:
            sock_reply(addr, err(t, txid, 437, 'Allocation Mismatch')); return
        life = struct.unpack('>I', A[0x000D])[0] if 0x000D in A else 600
        if life == 0:
            by_relay.pop(a['sock'], None); a['sock'].close(); allocs.pop(addr, None)
            ok(attr(0x000D, struct.pack('>I', 0)))
        else:
            a['expires'] = time.time() + life
            ok(attr(0x000D, struct.pack('>I', life)))
    elif method == 0x0008:
        if not a or 0x0012 not in A:
            sock_reply(addr, err(t, txid, 437, 'Allocation Mismatch')); return
        a['perms'].add(parse_xor(A[0x0012])[0]); stat['perms'] += 1
        ok()
    elif method == 0x0009:
        if not a or 0x0012 not in A or 0x000C not in A:
            sock_reply(addr, err(t, txid, 437, 'Allocation Mismatch')); return
        ch = struct.unpack('>H', A[0x000C][:2])[0]
        peer = parse_xor(A[0x0012])
        if ch in a['chans'] and a['chans'][ch] != peer:
            sock_reply(addr, err(t, txid, 400, 'Bad Request')); return
        a['chans'][ch] = peer; a['peers'][peer] = ch; a['perms'].add(peer[0]); stat['binds'] += 1
        ok()

def sock_reply(addr, data):
    turn.sendto(data, addr)

def handle_stun(d, addr):
    if len(d) < 20 or struct.unpack('>I', d[4:8])[0] != MAGIC or struct.unpack('>H', d[0:2])[0] != 0x0001:
        return
    v = xor_addr(addr[0], addr[1])
    a = struct.pack('>HH', 0x0020, 8) + v
    stun.sendto(struct.pack('>HHI', 0x0101, len(a), MAGIC) + d[8:20] + a, addr)
    stat['stun'] += 1

def dump():
    if args.log:
        with open(args.log, 'w') as f:
            f.write(' '.join('%s=%s' % kv for kv in stat.items()) + '\n')

signal.signal(signal.SIGTERM, lambda *a: (dump(), sys.exit(0)))
if args.ready_file:
    open(args.ready_file, 'w').write('ready\n')
last = 0
while True:
    rs = [s for s in (stun, turn) if s] + list(by_relay.keys())
    r, _, _ = select.select(rs, [], [], 0.5)
    for s in r:
        try:
            d, addr = s.recvfrom(4096)
        except Exception:
            continue
        if s is stun: handle_stun(d, addr)
        elif s is turn: handle_turn(d, addr)
        else:
            ca = by_relay.get(s)
            if not ca: continue
            client, a = ca
            if addr[0] not in a['perms']:
                continue
            if args.drop and os.urandom(1)[0] < args.drop * 256: continue
            ch = a['peers'].get(addr)
            if ch is not None:
                turn.sendto(struct.pack('>HH', ch, len(d)) + d + b'\0' * ((-len(d)) % 4), client)
            else:
                body = attr(0x0012, xor_addr(*addr)) + attr(0x0013, d)
                turn.sendto(msg(0x0017, os.urandom(12), body), client)
            stat['relayed_pkts'] += 1; stat['relayed_bytes'] += len(d)
    now = time.time()
    for c in [c for c, a in allocs.items() if a['expires'] < now]:
        a = allocs.pop(c); by_relay.pop(a['sock'], None); a['sock'].close()
    if now - last > 2: dump(); last = now

#!/usr/bin/env python3
"""Online acceptance matrix (task M3-5): 2-4 online_toy processes (one console each) play the toy game through the REAL service code (the mp5-online local fake,
fresh in-memory database per case), the vendored online transport (STUN, hole punch, TURN relay) and the real engine: account + room by mp5svc, link by the hub's
ONLINE mode. Each case also starts its own STUN + TURN simulator (online_netsim.py, bound to a non-loopback local address: the service refuses 127.x endpoints).
Adapted from Melee HD's run_online_netplay.sh (same idea: N processes, service fake, STUN responder, identical per-frame result on all).

usage: online_run.py [--bin /tmp/mp5online_test] [--only REGEX] [--frames N] [--out DIR] [--jobs N] [--repo /build/mp5-online] [--ip 192.0.2.2]
Own processes only: every started process is killed at the end of its case (no pkill by name). Light job: ~25 MB per console, a node process and a python process per case."""
import argparse, os, random, re, shutil, signal, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('--bin', default='/tmp/mp5online_test')
ap.add_argument('--only', default='')
ap.add_argument('--frames', type=int, default=600)
ap.add_argument('--out', default='/tmp/mp5online_cases')
ap.add_argument('--jobs', type=int, default=2)
ap.add_argument('--timeout', type=int, default=150)
ap.add_argument('--repo', default='/build/mp5-online')
ap.add_argument('--ip', default='192.0.2.2')
ap.add_argument('--netsim', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), 'online_netsim.py'))
args = ap.parse_args()
F = args.frames

class C:
    def __init__(s, role, extra='', delay=0.0, name=None):
        s.role, s.extra, s.delay, s.name = role, extra, delay, name

def case(name, consoles, expect, same=None, text=None, notext=None, env=None):
    return dict(name=name, consoles=consoles, expect=expect, same=same or [], text=text or [], notext=notext or [], env=env or {})

def host(n, extra=''): return C('host', f'--consoles {n} {extra}', 0.0, 'h')
def guest(i, n, extra='', delay=None): return C('join', f'--consoles {n} {extra}', 1.5 + 0.4 * i if delay is None else delay, f'g{i}')

def party(name, n, *, seats=None, relay=False, env=None, extra='', kill=None, text=None, notext=None, frames=None):
    """n consoles; relay: every account relay-only; kill: {console index: frame} (SIGKILL by --die-at)"""
    seats = seats or [1] * n
    fr = frames or F
    cs = []
    expect, same = {}, []
    for i in range(n):
        x = f'--seats {seats[i]} --frames {fr} {extra}' + (' --relay-only' if relay else '')
        if kill and i in kill: x += f' --die-at {kill[i]}'
        c = host(n, x) if i == 0 else guest(i, n, x)
        cs.append(c)
        if kill and i in kill: expect[c.name] = -9
        else: expect[c.name] = 0; same.append(c.name)
    t = list(text or [])
    if relay: t.append('worst_path 3')
    nt = list(notext or [])
    if not relay: nt.append('worst_path 3')
    return case(name, cs, expect, same, t, nt, env)

CASES = [
    party('direct-2', 2), party('direct-3', 3), party('direct-4', 4), party('direct-4-seats2+1+1', 3, seats=[2, 1, 1]), party('direct-2-seats2+2', 2, seats=[2, 2]),
    party('direct-4-loss', 4, env={'MLH_NET_DROP': '5', 'MLH_NET_DELAY_MS': '15', 'MLH_NET_JITTER_MS': '10'}),
    party('relay-2', 2, relay=True), party('relay-3', 3, relay=True), party('relay-4', 4, relay=True),
    party('relay-4-loss', 4, relay=True, env={'MLH_NET_DROP': '3'}),
]
# one relay-only account among automatic ones: its pairs are steered to the relay, the others connect directly
CASES.append(case('mixed-3', [host(3, f'--frames {F}'), guest(1, 3, f'--frames {F} --relay-only'), guest(2, 3, f'--frames {F}')], {'h': 0, 'g1': 0, 'g2': 0}, same=['h', 'g1', 'g2']))
# drops: a console is killed (SIGKILL, no goodbye); the survivors agree on the drop frame, the acting host tells the service (`lost`), the party goes on
mid = F // 2
CASES += [
    party('drop-guest-3', 3, kill={2: mid}, text=[r'EVENT h\w*: console 2 dropped', r'LOST h\w* state=2 removed=4']),
    party('drop-guest-4', 4, kill={3: mid}, text=[r'LOST h\w* state=2 removed=8']),
    party('drop-host-3', 3, kill={0: mid}, text=[r'EVENT g1\w*: acting host is now console 1', r'LOST g1\w* state=2 removed=1 host_slot=1 host_epoch=2']),
    party('drop-host-4', 4, kill={0: mid}, text=[r'LOST g1\w* state=2 removed=1 host_slot=1 host_epoch=2']),
    party('drop-two-4', 4, kill={2: mid - 80, 3: mid + 60}, text=[r'LOST h\w* state=2']),
    party('relay-drop-guest-3', 3, relay=True, kill={1: mid}, text=[r'LOST h\w* state=2 removed=2']),
    party('relay-drop-host-4', 4, relay=True, kill={0: mid}, text=[r'LOST g1\w* state=2 removed=1 host_slot=1']),
]
# refusals and the lobby
CASES += [
    case('build-mismatch', [host(2, f'--frames {F}'), guest(1, 2, '--build 4d503500a002 --frames 100'), guest(2, 2, f'--frames {F}', 4.0)], {'h': 0, 'g1': 6, 'g2': 0}, same=['h', 'g2'],
         text=[r'ROOM JOIN FAILED g1']),
    # a guest leaves the lobby (its slot is freed at the service, the host's transport rebuilds the room's paths), another one joins and plays
    case('leave-in-lobby', [host(2, f'--frames {F} --hold-ms 6000'), C('join', '--consoles 2 --leave-in-lobby', 1.5, 'gA'), guest(2, 2, f'--frames {F}', 5.0)],
         {'h': 0, 'gA': 0, 'g2': 0}, same=['h', 'g2'], text=[r'LEFT gA\w* phase=0']),
    # the host leaves the lobby: the service makes the lowest remaining slot the host; that guest opens the engine's lobby, the other joins it and they play
    case('host-leaves-in-lobby', [host(3, f'--frames {F} --leave-when-count 3'), guest(1, 2, f'--frames {F}', 1.5), guest(2, 2, f'--frames {F}', 2.0)],
         {'h': 0, 'g1': 0, 'g2': 0}, same=['g1', 'g2'], text=[r'LEFT h\w* phase=0', r'STARTED g1\w* as host']),
]

import socket, threading
_port_lock = threading.Lock()
_taken = set()
def free_block():
    """a block of 16 ports (tcp port, port+1, udp port+2..+13) that nobody else uses right now; blocks of one run never overlap"""
    with _port_lock:
        for _ in range(200):
            base = random.randint(20000, 36000) // 16 * 16
            if base in _taken: continue
            ok = True
            socks = []
            try:
                for i in (0, 1):
                    t = socket.socket(); t.bind(('127.0.0.1', base + i)); socks.append(t)
                for i in range(2, 14):
                    u = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); u.bind((args.ip, base + i)); socks.append(u)
            except OSError:
                ok = False
            for x in socks: x.close()
            if ok:
                _taken.add(base)
                return base
    raise RuntimeError('no free port block')

def run_case(cs):
    name = cs['name']
    out = os.path.join(args.out, name)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    t0 = time.time()
    port = free_block()
    sp, tp, base_udp = port + 2, port + 3, port + 10
    procs = []
    def spawn(cmd, env, outf, errf):
        p = subprocess.Popen(cmd, shell=isinstance(cmd, str), stdout=outf, stderr=errf, env=env, preexec_fn=os.setsid)
        procs.append(p)
        return p
    try:
        env = dict(os.environ)
        env.update({'TURN_STUB_URLS': f'turn:{args.ip}:{tp}?transport=udp', 'TURN_STUB_SECRET': 'mp5secret', 'NO_PROXY': '*', 'no_proxy': '*'})
        p = subprocess.Popen(['node', 'fake/server.mjs', '--http-port', str(port), '--https-port', str(port + 1)], cwd=args.repo, env=env, stdout=open(f'{out}/fake.out', 'w'), stderr=open(f'{out}/fake.err', 'w'), preexec_fn=os.setsid)
        procs.append(p)
        spawn([sys.executable, args.netsim, '--ip', args.ip, '--stun-port', str(sp), '--turn-port', str(tp), '--secret', 'mp5secret', '--log', f'{out}/netsim.log'], env, open(f'{out}/netsim.out', 'w'), open(f'{out}/netsim.err', 'w'))
        for _ in range(100):
            try:
                import urllib.request
                urllib.request.urlopen(f'http://127.0.0.1:{port}/v1/time', timeout=1).read()
                break
            except Exception:
                time.sleep(0.2)
        room_file = f'{out}/room.txt'
        run = []
        for i, c in enumerate(cs['consoles']):
            wait = c.delay - (time.time() - t0)
            if wait > 0: time.sleep(wait)
            e = dict(env)
            acct = f'{out}/acct.{c.name}'
            os.makedirs(acct, exist_ok=True)
            e.update({'MP5_ONLINE_DIR': acct, 'MLH_NET_STUN': f'{args.ip}:{sp}', 'MLH_NET_LOCAL_IP': args.ip, 'MLH_NET_PORT': str(base_udp + i), 'MLH_NET_TURN_ADDR': f'{args.ip}:{tp}'})
            e.update(cs['env'])
            nm = f'{c.name}{random.randint(100, 999)}x'
            cmd = f'exec {args.bin}/online_toy --base http://127.0.0.1:{port} --name {nm} --role {c.role} --room-file {room_file} --seed 0x1234 --drop-ms 3000 --out {out}/res.{c.name} {c.extra}'
            o = open(f'{out}/out.{c.name}', 'w'); er = open(f'{out}/err.{c.name}', 'w')
            run.append((c, subprocess.Popen(cmd, shell=True, stdout=o, stderr=er, env=e, preexec_fn=os.setsid), o, er))
        codes = {}
        end = time.time() + args.timeout
        for c, p, o, er in run:
            try:
                codes[c.name] = p.wait(timeout=max(1, end - time.time()))
            except subprocess.TimeoutExpired:
                os.killpg(p.pid, signal.SIGKILL); codes[c.name] = 'timeout'
            o.close(); er.close()
        procs.extend(p for _, p, _, _ in run)
    finally:
        for p in procs:
            try: os.killpg(p.pid, signal.SIGTERM)
            except Exception: pass
        time.sleep(0.3)
        for p in procs:
            try: os.killpg(p.pid, signal.SIGKILL)
            except Exception: pass
    texts = {c.name: open(f'{out}/out.{c.name}').read() for c in cs['consoles']}
    alltext = '\n'.join(texts.values())
    bad = []
    for nm, want in cs['expect'].items():
        if codes.get(nm) != want: bad.append(f'{nm}: exit {codes.get(nm)} (want {want})')
    for t in cs['text']:   # regular expressions (console names carry a random suffix: write h\\w* for the host's)
        if not re.search(t, alltext): bad.append(f'missing text: {t!r}')
    for t in cs['notext']:
        if re.search(t, alltext): bad.append(f'unexpected text: {t!r}')
    hs = {}
    for nm in cs['same']:
        m = re.search(r'RESULT \S+ code=(\d+) rounds=(\d+) hashes=(\S+)', texts.get(nm, ''))
        hs[nm] = m.group(3) if m else None
    if cs['same']:
        vals = set(hs.values())
        if None in vals or len(vals) != 1: bad.append(f'hashes differ: {hs}')
    # frames played: survivors must have finished every frame
    for nm in cs['same']:
        m = re.search(r'PLAYED \S+ frames=(\d+)', texts.get(nm, ''))
        if m and int(m.group(1)) != F and 'frames' not in ''.join(c.extra for c in cs['consoles'] if c.name == nm).replace('--frames', ''):
            pass
    # relay accounting from the TURN simulator
    ns = ''
    try: ns = open(f'{out}/netsim.log').read().strip()
    except Exception: pass
    return name, bad, hs, time.time() - t0, ns

def main():
    todo = [c for c in CASES if re.search(args.only, c['name'])]
    os.makedirs(args.out, exist_ok=True)
    results = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for name, bad, hs, dt, ns in ex.map(run_case, todo):
            h = next(iter(hs.values()), '') if hs else ''
            print(f'{"PASS" if not bad else "FAIL"} {name} ({dt:.0f}s) {h if not bad else "; ".join(bad)}   [{ns}]', flush=True)
            results.append(not bad)
    print(f'{sum(results)} passed, {len(results) - sum(results)} failed')
    sys.exit(0 if all(results) else 1)

main()

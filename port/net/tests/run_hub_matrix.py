#!/usr/bin/env python3
"""Hub acceptance matrix (task M2-1): several mp5hub_toy processes (one console each) find each other through the LAN beacon, form a room,
play the toy game through the real engine and finish; plus refusals, sealed rooms, Leave in the lobby, rounds with a return to the lobby.

usage: run_hub_matrix.py [--bin /tmp/mp5hub_test] [--only REGEX] [--frames N] [--out DIR] [--jobs N]
Every case is a list of consoles (role, extra args, start delay) with expectations: exit codes, text that has to appear, and which consoles must
print identical hashes. Light job: tiny processes on loopback (a few MB each). Prints one PASS/FAIL line per case and a summary; exit 0 = all pass.
Plain UDP cases use the vendored UDP transport (MP5NET_BCAST lists the other processes' ports: the beacon reaches them like on one Wi-Fi);
"wifi" cases go through the vendored VLink stack on its desktop UDP backend (MLH_LINK_PORT / MLH_LINK_BCAST / MLH_LINK_VIP)."""
import argparse, os, random, re, subprocess, sys, time, shutil
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('--bin', default='/tmp/mp5hub_test')
ap.add_argument('--only', default='')
ap.add_argument('--frames', type=int, default=400)
ap.add_argument('--out', default='/tmp/mp5hub_cases')
ap.add_argument('--jobs', type=int, default=3)
ap.add_argument('--timeout', type=int, default=120)
ap.add_argument('--quick', action='store_true', help='a subset (udp+wifi 2/3 consoles, seats, sealed, one mismatch, Leave, 2 rounds, loss) with --frames 300')
args = ap.parse_args()
if args.quick:
    if not args.only: args.only = r'^(udp-2|udp-3$|wifi-2|wifi-3$|udp-4-seats2\+1\+1|udp-4-loss10|udp-join-by-ip|udp-sealed|wifi-sealed-ok|udp-version|udp-leave-in-lobby|udp-host-leaves|wifi-2rounds|udp-bad-rule|udp-list)'
F = args.frames

class C:  # one console
    def __init__(s, role, extra='', delay=0.0, name=None):
        s.role, s.extra, s.delay, s.name = role, extra, delay, name

def case(name, link, consoles, expect, same=None, text=None, notext=None, sim=''):
    return dict(name=name, link=link, consoles=consoles, expect=expect, same=same if same is not None else [], text=text or [], notext=notext or [], sim=sim)

def host(n=2, extra='', delay=0.0): return C('host', f'--consoles {n} {extra}', delay, 'host')
def join(i, extra='', delay=0.4): return C('join', f'--find host {extra}', delay, f'g{i}')

def basic(name, link, n, seats=None, sim='', extra=''):
    seats = seats or [1] * n
    cs = [host(n, f'--seats {seats[0]} --frames {F} {extra}')]
    for i in range(1, n): cs.append(join(i, f'--seats {seats[i]} --frames {F} {extra}', 0.4 + 0.15 * i))
    return case(name, link, cs, {c.name: 0 for c in cs}, same=[c.name for c in cs], text=['RESULT'], sim=sim)

CASES = []
for link in ('udp', 'wifi'):
    CASES += [basic(f'{link}-2', link, 2), basic(f'{link}-3', link, 3), basic(f'{link}-4', link, 4),
              basic(f'{link}-4-seats2+1+1', link, 3, [2, 1, 1]), basic(f'{link}-4-seats2+2', link, 2, [2, 2])]
CASES += [basic('udp-4-loss10', 'udp', 4, sim='loss=0.10,delay=15,jitter=10'), basic('udp-3-loss5-reorder', 'udp', 3, sim='loss=0.05,jitter=30,reorder=0.03,dup=0.01')]

for link in ('udp', 'wifi'):
    # direct IP join (udp only: on VLink the address is a virtual one)
    if link == 'udp':
        CASES.append(case('udp-join-by-ip', 'udp', [host(2, f'--frames {F}'), C('join', f'--join-ip 127.0.0.1:@HOSTPORT@ --frames {F}', 0.4, 'g1')],
                          {'host': 0, 'g1': 0}, same=['host', 'g1'], text=['RESULT']))
        # P12a: direct IP join of a sealed room: right passcode plays, none / wrong is refused with the sentence, and the right one still joins afterwards
        CASES.append(case('udp-join-by-ip-sealed', 'udp', [host(2, f'--passcode 4821 --frames {F}'), C('join', f'--join-ip 127.0.0.1:@HOSTPORT@ --join-code 4821 --frames {F}', 0.4, 'g1')],
                          {'host': 0, 'g1': 0}, same=['host', 'g1'], text=['RESULT']))
        CASES.append(case('udp-join-by-ip-wrong-code', 'udp', [host(2, f'--passcode 4821 --frames {F}'), C('join', '--join-ip 127.0.0.1:@HOSTPORT@ --join-code 9999 --expect-refused --lobby-wait-ms 8000', 0.4, 'g1'),
                                                               C('join', f'--join-ip 127.0.0.1:@HOSTPORT@ --join-code 4821 --frames {F}', 3.0, 'g2')],
                          {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: The host did not answer, or the passcode is wrong.']))
    # sealed room
    CASES.append(case(f'{link}-sealed-ok', link, [host(3, f'--passcode 4821 --frames {F}'), join(1, f'--join-code 4821 --frames {F}', 0.4), join(2, f'--join-code 4821 --frames {F}', 0.6)],
                      {'host': 0, 'g1': 0, 'g2': 0}, same=['host', 'g1', 'g2']))
    CASES.append(case(f'{link}-sealed-wrong-code', link, [host(2, f'--passcode 4821 --frames {F}'), join(1, f'--join-code 9999 --expect-refused --lobby-wait-ms 8000', 0.4),
                                                    C('join', f'--find host --join-code 4821 --frames {F}', 3.0, 'g2')],
                      {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: The host did not answer, or the passcode is wrong.']))
    CASES.append(case(f'{link}-sealed-no-code', link, [host(2, f'--passcode 4821 --frames {F}'), join(1, '--expect-refused --lobby-wait-ms 8000', 0.4),
                                                  C('join', f'--find host --join-code 4821 --frames {F}', 3.0, 'g2')],
                      {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: The host did not answer. Check that you are on the same Wi-Fi, or that this room needs a passcode.']))
    # version / build / disc mismatch refused with a plain sentence, the good guest plays on
    CASES.append(case(f'{link}-version-mismatch', link, [host(2, f'--version 1.0 --frames {F}'), join(1, '--version 1.1 --fp 4d503502 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
                      {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'],
                      text=['REFUSED g1: This console has Mario Party 5 port 1.1, the host has 1.0. Update both to the same version.']))
    CASES.append(case(f'{link}-build-mismatch', link, [host(2, f'--frames {F}'), join(1, '--fp 4d503502 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
                      {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: ', 'different builds of Mario Party 5']))
    CASES.append(case(f'{link}-disc-mismatch', link, [host(2, f'--frames {F}'), join(1, '--disc 55 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
                      {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: ', 'game disc is a different version or region']))
    # Leave in the lobby: guest A leaves, the host sees the count drop, guest B joins and plays
    CASES.append(case(f'{link}-leave-in-lobby', link, [host(2, f'--watch-leave --frames {F}'), C('join', '--find host --leave-in-lobby', 0.4, 'gA'), join(2, f'--frames {F}', 3.0)],
                      {'host': 0, 'gA': 0, 'g2': 0}, same=['host', 'g2'], text=['LEFT gA phase=2', 'LEAVE SEEN host']))
    # the host leaves the lobby: the guest sees "The host left the room.", is back in the list, and joins the host's new room
    CASES.append(case(f'{link}-host-leaves-in-lobby', link, [host(2, f'--host-leaves-in-lobby --frames {F}'), join(1, f'--host-leaves-in-lobby --frames {F}', 0.4)],
                      {'host': 0, 'g1': 0}, same=['host', 'g1'], text=['ROOM CLOSED g1: The host left the room.', 'HOST LEFT ROOM host phase=2']))
    # two parties in a row: finish, return to the same lobby, start again
    CASES.append(case(f'{link}-bad-rule-block', link, [host(2, '--bad-block'), join(1, '--lobby-wait-ms 8000', 0.4)],
                      {'host': 0, 'g1': 6}, text=["START NOT SEEN g1: The host's party settings could not be read."]))
    CASES.append(case(f'{link}-2rounds-3consoles', link, [host(3, f'--rounds 2 --frames {F}'), join(1, f'--rounds 2 --frames {F}', 0.4), join(2, f'--rounds 2 --frames {F}', 0.6)],
                      {'host': 0, 'g1': 0, 'g2': 0}, same=['host', 'g1', 'g2'], text=['ROUND 1 host']))
    CASES.append(case(f'{link}-list-shows-host', link, [host(2, f'--frames {F}'), C('join', '--find host --list-only', 0.8, 'lister'), join(1, f'--frames {F}', 1.8)],
                      {'host': 0, 'lister': 0, 'g1': 0}, same=['host', 'g1'], text=["FOUND lister: 'host'", 'consoles 1/4']))

def run_case(cs):
    name, link = cs['name'], cs['link']
    out = os.path.join(args.out, name)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    base = random.randint(20000, 28000) // 8 * 8
    n = len(cs['consoles'])
    ports = [base + i for i in range(n)]
    env0 = dict(os.environ)
    if link == 'udp':
        env0['MP5NET_BCAST'] = ','.join(f'127.0.0.1:{p}' for p in ports)
    else:
        env0['MLH_LINK_BCAST'] = ','.join(f'127.0.0.1:{p}' for p in ports)
    if cs['sim']: env0['HDNET_SIM'] = cs['sim']
    binary = os.path.join(args.bin, 'mp5hub_toy_udp' if link == 'udp' else 'mp5hub_toy_vlink')
    procs = []
    t0 = time.time()
    for i, c in enumerate(cs['consoles']):
        wait = c.delay - (time.time() - t0)
        if wait > 0: time.sleep(wait)
        env = dict(env0)
        if link != 'udp':
            env['MLH_LINK_PORT'] = str(ports[i])
            env['MLH_LINK_VIP'] = f'10.7.0.{i + 1}'
        extra = c.extra.replace('@HOSTPORT@', str(ports[0]))
        cmd = f'{binary} --role {c.role} --port {base + i if link == "udp" else 0} --link {"udp" if link == "udp" else "wifi"} --name {c.name} --seed 0x1234 --drop-ms 3000 {extra}'
        if link != 'udp': cmd = cmd.replace('--port 0', '--port 0')
        o = open(f'{out}/out.{c.name}', 'w'); e = open(f'{out}/err.{c.name}', 'w')
        procs.append((c, subprocess.Popen(f'timeout {args.timeout} {cmd}', shell=True, stdout=o, stderr=e, env=env), o, e))
    bad = []
    codes = {}
    for c, p, o, e in procs:
        codes[c.name] = p.wait()
        o.close(); e.close()
    texts = {c.name: open(f'{out}/out.{c.name}').read() for c, *_ in procs}
    alltext = '\n'.join(texts.values())
    for nm, want in cs['expect'].items():
        if codes.get(nm) != want: bad.append(f'{nm}: exit {codes.get(nm)} (want {want})')
    for t in cs['text']:
        if t not in alltext: bad.append(f'missing text: {t!r}')
    for t in cs['notext']:
        if t in alltext: bad.append(f'unexpected text: {t!r}')
    hs = {}
    for nm in cs['same']:
        m = re.search(r'RESULT \S+ code=(\d+) rounds=(\d+) hashes=(\S+)', texts.get(nm, ''))
        hs[nm] = m.group(3) if m else None
    if cs['same']:
        vals = set(hs.values())
        if None in vals or len(vals) != 1: bad.append(f'hashes differ: {hs}')
    return name, bad, hs, time.time() - t0

def main():
    todo = [c for c in CASES if re.search(args.only, c['name'])]
    os.makedirs(args.out, exist_ok=True)
    results = []
    # cases run in parallel (ports are random per case); each is a few tiny processes
    with ThreadPoolExecutor(args.jobs) as ex:
        for name, bad, hs, dt in ex.map(run_case, todo):
            h = next(iter(hs.values()), '') if hs else ''
            print(f'{"PASS" if not bad else "FAIL"} {name} ({dt:.0f}s) {h if not bad else "; ".join(bad)}', flush=True)
            results.append(not bad)
    print(f'{sum(results)} passed, {len(results) - sum(results)} failed')
    sys.exit(0 if all(results) else 1)

main()

#!/usr/bin/env python3
"""Nearby (ad hoc) acceptance matrix (task M4-1). Each console is one mp5hub_toy_nearby process: the hub + the real vlink_vita.cpp ad hoc code + a
SIMULATED radio (nearby/sim_radio.cpp). Rooms form over the simulated air, the toy game plays through the real engine, hashes must match; plus the
Melee audit B13 paths (dialog cancelled / refused / hung, Back during bring-up, the 30 s hint, wrong group) and B12 (join check, rule block).

usage: run_nearby.py [--bin /tmp/mp5nearby_test] [--only REGEX] [--frames N] [--out DIR] [--jobs N]
Light job: tiny loopback processes. Prints PASS/FAIL per case; exit 0 = all pass."""
import argparse, os, random, re, subprocess, sys, time, shutil
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('--bin', default='/tmp/mp5nearby_test')
ap.add_argument('--only', default='')
ap.add_argument('--frames', type=int, default=400)
ap.add_argument('--out', default='/tmp/mp5nearby_cases')
ap.add_argument('--jobs', type=int, default=3)
ap.add_argument('--timeout', type=int, default=120)
args = ap.parse_args()
F = args.frames

class C:
    def __init__(s, role, extra='', delay=0.0, name=None, env=None):
        s.role, s.extra, s.delay, s.name, s.env = role, extra, delay, name, env or {}

def case(name, consoles, expect, same=None, text=None, notext=None, env=None):
    return dict(name=name, consoles=consoles, expect=expect, same=same or [], text=text or [], notext=notext or [], env=env or {})

def host(n=2, extra='', delay=0.0, env=None): return C('host', f'--consoles {n} --nearby-checks {extra}', delay, 'host', env)
def join(i, extra='', delay=0.4, env=None): return C('join', f'--find host {extra}', delay, f'g{i}', env)

def basic(name, n, seats=None, env=None, extra=''):
    seats = seats or [1] * n
    cs = [host(n, f'--seats {seats[0]} --frames {F} {extra}')]
    for i in range(1, n): cs.append(join(i, f'--seats {seats[i]} --frames {F} {extra}', 0.4 + 0.15 * i))
    return case(name, cs, {c.name: 0 for c in cs}, same=[c.name for c in cs], text=['RESULT', 'LABEL host: Nearby (beta)'], env=env)

CASES = [basic('nearby-2', 2), basic('nearby-3', 3), basic('nearby-4', 4), basic('nearby-3-seats2+1+1', 3, [2, 1, 1]), basic('nearby-2-seats2+2', 2, [2, 2]),
         basic('nearby-4-radioloss5', 4, env={'MP5SIM_RADIO_LOSS': '0.05'}),
         basic('nearby-3-radioloss10-slowdialog', 3, env={'MP5SIM_RADIO_LOSS': '0.10', 'MP5SIM_DIALOG_MS': '1500'})]
CASES += [
    case('nearby-sealed-ok', [host(3, f'--passcode 4821 --frames {F}'), join(1, f'--join-code 4821 --frames {F}', 0.4), join(2, f'--join-code 4821 --frames {F}', 0.6)],
         {'host': 0, 'g1': 0, 'g2': 0}, same=['host', 'g1', 'g2']),
    case('nearby-sealed-wrong-code', [host(2, f'--passcode 4821 --frames {F}'), join(1, '--join-code 9999 --expect-refused --lobby-wait-ms 8000', 0.4),
                                      C('join', f'--find host --join-code 4821 --frames {F}', 3.0, 'g2')],
         {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: The host did not answer, or the passcode is wrong.']),
    # B12: the join check at join time (version / build / disc) and the host's rule block at START, over the radio
    case('nearby-version-mismatch', [host(2, f'--version 1.0 --frames {F}'), join(1, '--version 1.1 --fp 4d503502 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
         {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['REFUSED g1: This console has Mario Party 5 port 1.1, the host has 1.0. Update both to the same version.']),
    case('nearby-build-mismatch', [host(2, f'--frames {F}'), join(1, '--fp 4d503502 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
         {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['different builds of Mario Party 5']),
    case('nearby-disc-mismatch', [host(2, f'--frames {F}'), join(1, '--disc 55 --expect-refused', 0.4), join(2, f'--frames {F}', 1.0)],
         {'host': 0, 'g1': 3, 'g2': 0}, same=['host', 'g2'], text=['game disc is a different version or region']),
    case('nearby-bad-rule-block', [host(2, '--bad-block'), join(1, '--lobby-wait-ms 8000', 0.4)],
         {'host': 0, 'g1': 6}, text=["START NOT SEEN g1: The host's party settings could not be read."]),
    case('nearby-leave-in-lobby', [host(2, f'--watch-leave --frames {F}'), C('join', '--find host --leave-in-lobby', 0.4, 'gA'), join(2, f'--frames {F}', 3.0)],
         {'host': 0, 'gA': 0, 'g2': 0}, same=['host', 'g2'], text=['LEFT gA phase=2', 'LEAVE SEEN host']),
    case('nearby-host-leaves-in-lobby', [host(2, f'--host-leaves-in-lobby --frames {F}'), join(1, f'--host-leaves-in-lobby --frames {F}', 0.4)],
         {'host': 0, 'g1': 0}, same=['host', 'g1'], text=['ROOM CLOSED g1: The host left the room.']),
    case('nearby-2rounds-3consoles', [host(3, f'--rounds 2 --frames {F}'), join(1, f'--rounds 2 --frames {F}', 0.4), join(2, f'--rounds 2 --frames {F}', 0.6)],
         {'host': 0, 'g1': 0, 'g2': 0}, same=['host', 'g1', 'g2'], text=['ROUND 1 host']),
    case('nearby-list-shows-host', [host(2, f'--frames {F}'), C('join', '--find host --list-only', 0.8, 'lister'), join(1, f'--frames {F}', 1.8)],
         {'host': 0, 'lister': 0, 'g1': 0}, same=['host', 'g1'], text=["FOUND lister: 'host'", 'consoles 1/4']),
    # a guest in another ad hoc group never hears the host (like a console on the wrong group); the good guest still plays
    case('nearby-wrong-group', [host(2, f'--frames {F}'), C('join', '--find host --lobby-wait-ms 4000', 0.4, 'gX', {'MP5SIM_GROUP': 'WRONGGRP'}), join(1, f'--frames {F}', 0.8)],
         {'host': 0, 'gX': 6, 'g1': 0}, same=['host', 'g1'], text=['NO HOST FOUND gX']),
    # B13: the radio bring-up ends badly, the player gets a sentence + the hint, Back leaves cleanly
    case('nearby-dialog-cancelled', [C('host', '--expect-link-fail', 0, 'host', {'MP5SIM_DIALOG': 'cancel'})], {'host': 3},
         text=['LINK FAILED host: Ad-Hoc setup cancelled. | hint: Nearby needs two Vitas close together', 'BACK host phase=0']),
    case('nearby-dialog-refused', [C('host', '--expect-link-fail', 0, 'host', {'MP5SIM_DIALOG': 'fail'})], {'host': 3},
         text=['LINK FAILED host: Ad-Hoc link failed at adhocctl', '| hint: Nearby needs two Vitas', 'BACK host phase=0']),
    case('nearby-dialog-timeout', [C('host', '--expect-link-fail', 0, 'host', {'MP5SIM_DIALOG': 'hang', 'MP5HUB_LINK_TIMEOUT_MS': '1500'})], {'host': 3},
         text=['LINK FAILED host: The local link did not come up. | hint: Nearby needs two Vitas', 'BACK host phase=0']),
    case('nearby-back-during-dialog', [C('host', '--cancel-linking-ms 500', 0, 'host', {'MP5SIM_DIALOG': 'hang'})], {'host': 0},
         text=['BACK host from=1 closing=1 phase=0']),
    case('nearby-back-then-reopen', [C('host', '--cancel-linking-ms 500 --reopen-after-back', 0, 'host', {'MP5SIM_DIALOG_MS': '700', 'MP5SIM_CLOSE_MS': '600'})], {'host': 0},
         text=['REOPENED host']),
    case('nearby-hint-hosting-alone', [C('host', '--expect-hint', 0, 'host', {'MP5HUB_HINT_MS': '2000'})], {'host': 0},
         text=['HINT host after 2.', 'Nobody has joined yet', 'BACK host phase=0 hint=[]']),
    case('nearby-hint-browsing-alone', [C('join', '--expect-hint', 0, 'g1', {'MP5HUB_HINT_MS': '2000'})], {'g1': 0},
         text=['HINT g1 after 2.', 'No room found yet', 'BACK g1 phase=0 hint=[]']),
    # the hint's default delay is 30 s (B13): checked once, unshortened (takes about 31 s)
    case('nearby-hint-30s-default', [C('host', '--expect-hint', 0, 'host')], {'host': 0}, text=['HINT host after 30.', 'BACK host phase=0 hint=[]']),
    # the cell goes away while a party runs (a Vita walked out of range): that console ends with "connection lost", the others play on
    case('nearby-cell-gone-guest', [host(3, f'--frames 40000'), join(1, '--frames 40000', 0.4), join(2, '--frames 40000', 0.6, {'MP5SIM_DROP_AFTER_MS': '1500'})],
         {'host': 0, 'g1': 0, 'g2': 4}, same=['host', 'g1']),
]

def run_case(cs):
    name = cs['name']
    out = os.path.join(args.out, name)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    base = 12000 + 256 * cs['idx']   # every case has its own block of simulated air (16 groups x 16 slots), so parallel cases never hear each other
    env0 = dict(os.environ)
    env0['MP5SIM_RADIO_BASE'] = str(base)
    env0.update(cs['env'])
    binary = os.path.join(args.bin, 'mp5hub_toy_nearby')
    procs = []
    t0 = time.time()
    for i, c in enumerate(cs['consoles']):
        wait = c.delay - (time.time() - t0)
        if wait > 0: time.sleep(wait)
        env = dict(env0); env.update(c.env)
        cmd = f'{binary} --role {c.role} --port 0 --link adhoc --name {c.name} --seed 0x1234 --drop-ms 3000 {c.extra}'
        o = open(f'{out}/out.{c.name}', 'w'); e = open(f'{out}/err.{c.name}', 'w')
        procs.append((c, subprocess.Popen(f'timeout {args.timeout} {cmd}', shell=True, stdout=o, stderr=e, env=env), o, e))
    bad, codes = [], {}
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
    for i, c in enumerate(CASES): c['idx'] = i
    todo = [c for c in CASES if re.search(args.only, c['name'])]
    os.makedirs(args.out, exist_ok=True)
    results = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for name, bad, hs, dt in ex.map(run_case, todo):
            h = next(iter(hs.values()), '') if hs else ''
            print(f'{"PASS" if not bad else "FAIL"} {name} ({dt:.0f}s) {h if not bad else "; ".join(bad)}', flush=True)
            results.append(not bad)
    print(f'{sum(results)} passed, {len(results) - sum(results)} failed')
    sys.exit(0 if all(results) else 1)
main()

#!/usr/bin/env python3
"""M3-4 scenarios: one real game process (host build, private exe from online_test.sh) per console, each driven by online_game_test.c through the Online pages,
against the mp5-online local fake.  Scenarios: quick, code, invite, relay, mini, errors, pages.
usage: online_scen.py --exe EXE --out DIR --repo /build/mp5-online --scen quick[,code,...] [--frames N]
Own processes only (killed by PID group at the end).  Run the whole thing under /build/mptools/heavy.sh (one slot for all consoles of a scenario): online_test.sh run does not do it by itself."""
import argparse, os, random, re, shutil, signal, socket, subprocess, sys, time, urllib.request, json

HERE = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
ap.add_argument('--exe', required=True)
ap.add_argument('--out', default='/tmp/mp_online/scen')
ap.add_argument('--repo', default='/build/mp5-online')
ap.add_argument('--scen', default='quick')
ap.add_argument('--frames', type=int, default=0)
ap.add_argument('--ip', default='192.0.2.2')
ap.add_argument('--timeout', type=int, default=900)
ap.add_argument('--shots', default='')
ap.add_argument('--gl', action='store_true', help='the exe is the gl build: --render 960x544 and MP5_HOST_PRESENT=1 (screenshots)')
args = ap.parse_args()
PAD_PARTY = os.path.join(HERE, 'mp5game', 'session_party.pad')
PAD_MINI = os.path.join(HERE, 'online_mini.pad')

# ---- script building blocks (driver language, see online_game_test.c) ----
class M:
    """the cursor of the Online menu: it stays where it was left, so every move is relative"""
    def __init__(s): s.cur = 0
    def go(s, i):
        d = i - s.cur; s.cur = i
        return ('press DOWN\n' * d) if d > 0 else ('press UP\n' * -d)

def register(conn_file=None):
    s = """wait privacy 3000
shot p_privacy_first
press A
wait register 3000
shot p_register
press DOWN
press A
sleep 40
wait register
press UP
press A
wait welcome 3000
shot p_welcome
press A
wait main 600
shot p_main
"""
    if conn_file: s += f'saveconn {conn_file}\n'
    return s

def create_room(m, public=True, players=None, keep_code=None):
    s = m.go(2) + "press A\nwait create 600\nshot p_create\n"
    if public: s += "press DOWN\npress RIGHT\npress RIGHT\n"
    else: s += "press DOWN\n"
    if players is not None: s += "press DOWN\npress DOWN\n" + "press RIGHT\n" * players + "press UP\npress UP\n"   # players: RIGHT wraps 4 -> 2 -> 3 -> 4
    s += "press DOWN\npress DOWN\npress DOWN\n"
    s += "press A\nwait room_host 1800\nshot p_room_host\n"
    if keep_code: s += f'savecode {keep_code}\n'
    return s

def lobby_host(ready_wait=400):
    return f"""press A
wait lobby 3600
shot p_lobby_host
sleep {ready_wait}
press A
sleep 300
press A
sleep 300
"""

def lobby_guest():
    return """wait lobby 3600
shot p_lobby_guest
sleep 150
press A
sleep 1500
"""

def con(name, script, kind=0, pad=PAD_PARTY, env=None, delay=0.0):
    return dict(name=name, script=script, kind=kind, pad=pad, env=env or {}, delay=delay)

def shared(out, f): return os.path.join(out, f)

def build_scenarios(out):
    room, conn_a, conn_b, added, invited = [shared(out, x) for x in ('room.txt', 'A.conn', 'B.conn', 'B.added', 'A.invited')]
    S = {}
    pad = lambda kind: PAD_PARTY if kind == 0 else PAD_MINI
    for kind, nm in ((0, 'quick'), (1, 'mini')):
        ma, mb = M(), M()
        a = register() + create_room(ma, True, keep_code=room) + lobby_host()
        b = register() + f'waitfile {room}\n' + "press A\nsleep 10\n" + lobby_guest()
        S[nm] = dict(consoles=[con('A', a, kind, pad(kind), dict(MLH_KEYBOARD_NAME='KIRA')), con('B', b, kind, pad(kind), dict(MLH_KEYBOARD_NAME='RIO'), 4.0)], digest=True)
    # join by code: B types the code of A's code-only room
    ma, mb = M(), M()
    a = register() + create_room(ma, False, keep_code=room) + lobby_host()
    b = register() + f'waitfile {room}\n' + mb.go(3) + "press A\nsleep 40\n" + lobby_guest()
    S['code'] = dict(consoles=[con('A', a, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA')), con('B', b, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='RIO', MLH_KEYBOARD_CODE_FILE=room), 4.0)], digest=True)
    # friends: B adds A by connect code, A accepts, A creates a room and invites B, B accepts the invite toast
    ma, mb = M(), M()
    a = (register(conn_a) + f'waitfile {added} 3600\n' + ma.go(5) + "press A\nwait friends 600\nsleep 200\nshot p_friends_request\npress DOWN\npress A\nsleep 150\nshot p_friends_list\npress B\nwait main 600\n"
         + create_room(ma, False, keep_code=room) + "press DOWN\npress A\nwait invite_friend 600\nsleep 300\nshot p_invite_friend\npress A\nsleep 90\nshot p_invite_sent\npress A\nsleep 30\npress B\nwait room_host 600\n"
         + f'write {invited} 1\npress UP\n' + lobby_host(300))
    b = (register(conn_b) + f'waitfile {conn_a}\n' + mb.go(5) + "press A\nwait friends 600\nsleep 60\npress A\nsleep 100\nshot p_add_friend\npress A\nsleep 120\n"
         + f'write {added} 1\npress B\nwait main 600\nwaitfile {invited} 3600\n' + mb.go(5) + "press A\nwait invite 1800\nshot p_invite_toast\npress A\n" + lobby_guest())
    S['invite'] = dict(consoles=[con('A', a, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA')), con('B', b, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='RIO', MLH_KEYBOARD_TEXT_FILE=conn_a), 4.0)], digest=True)
    # relay-only: both accounts relay-only (the driver's `relay` calls mp5svc_set_relay_only)
    ma = M()
    a = register() + "relay\n" + create_room(ma, True, keep_code=room) + lobby_host(600)
    b = register() + "relay\n" + f'waitfile {room}\n' + "press A\nsleep 10\n" + lobby_guest()
    S['relay'] = dict(consoles=[con('A', a, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA')), con('B', b, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='RIO'), 4.0)], digest=True, relay=True)
    # every error screen and the pages that need no second console
    m = M()
    c = (register() + "press A\nwait no_room 1200\nshot p_no_room\npress B\nwait main 600\n"          # Quick Join with nothing open
         + m.go(1) + "press A\nwait rooms 600\nsleep 180\nshot p_rooms_empty\npress B\nwait main 600\n"
         + m.go(3) + "press A\nwait error_closed 600\nshot p_error_closed\npress B\nwait main 600\n"      # unknown code (the keyboard answers ZZZZZZ)
         + m.go(4) + "press A\nwait error 600\nshot p_error_call\npress B\nwait main 600\n"
         + m.go(5) + "press A\nwait friends 600\nsleep 200\nshot p_friends_empty\npress B\nwait main 600\n"
         + m.go(6) + "press A\nwait report 600\nsleep 30\nshot p_report\npress A\nsleep 150\nshot p_report_done\npress A\nwait main 600\n"
         + m.go(7) + "press A\nwait privacy 300\nshot p_privacy\npress B\nwait main 600\n"
         + m.go(2) + "press A\nwait create 600\nshot p_create_form\npress B\nwait main 600\n"
         + "press B\n")
    S['errors'] = dict(consoles=[con('C', c, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA', MLH_KEYBOARD_CODE='ZZZZZZ', MLH_KEYBOARD_TEXT='NOBODY#999'))], digest=False, party=False)
    # a full room: A creates a 2 player room, B joins by code, C is refused: "That room is full."
    ma, mb, mc = M(), M(), M()
    a = register() + create_room(ma, False, players=1, keep_code=room) + "press A\nwait lobby 3600\nsleep 1800\npress B\nsleep 40\npress A\nsleep 100\n"
    b = register() + f'waitfile {room}\n' + mb.go(3) + "press A\nwait lobby 1200\nsleep 1500\npress B\nwait main 600\npress B\nsleep 30\n"
    c = register() + f'waitfile {room}\nsleep 900\n' + mc.go(3) + "press A\nwait error_full 900\nshot p_error_full\npress B\nwait main 600\npress B\n"
    S['full'] = dict(consoles=[con('A', a, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA')), con('B', b, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='RIO', MLH_KEYBOARD_CODE_FILE=room), 3.0),
                                con('C', c, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='MARIO', MLH_KEYBOARD_CODE_FILE=room), 6.0)], digest=False, party=False)
    # service down / failing: no server at all, then a server that answers 503
    d = "wait error_no_network 1800\nshot p_error_no_network\npress A\nwait error_no_network 1800\npress B\nsleep 30\n"
    S['down'] = dict(consoles=[con('D', d, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA'))], digest=False, party=False, server='down')
    e = "wait error_server 1800\nshot p_error_server\npress B\nsleep 30\n"
    S['fault'] = dict(consoles=[con('E', e, 0, PAD_PARTY, dict(MLH_KEYBOARD_NAME='KIRA'))], digest=False, party=False, server='fault')
    return S

def free_port_block():
    for _ in range(200):
        base = random.randint(20000, 36000) // 16 * 16
        socks = []
        try:
            for i in (0, 1):
                t = socket.socket(); t.bind(('127.0.0.1', base + i)); socks.append(t)
            for i in range(2, 14):
                u = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); u.bind((args.ip, base + i)); socks.append(u)
            for x in socks: x.close()
            return base
        except OSError:
            for x in socks: x.close()
    raise RuntimeError('no free port block')

def run(name, spec):
    out = os.path.join(args.out, name)
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    # rebuild with the scenario's own file names
    spec = build_scenarios(out)[name]
    base = free_port_block(); sp, tp, udp = base + 2, base + 3, base + 10
    procs, runs = [], []
    env0 = dict(os.environ)
    env0.update({'NO_PROXY': '*', 'no_proxy': '*', 'MP5_GX': 'slim', 'MP5_ONLINE_TRACE': '1', 'TURN_STUB_URLS': f'turn:{args.ip}:{tp}?transport=udp', 'TURN_STUB_SECRET': 'mp5secret'})
    t0 = time.time()
    def spawn(cmd, env, o, e, **kw):
        p = subprocess.Popen(cmd, stdout=o, stderr=e, env=env, preexec_fn=os.setsid, **kw); procs.append(p); return p
    try:
        server = spec.get('server', 'up')
        if server != 'down':
            spawn(['node', 'fake/server.mjs', '--http-port', str(base), '--https-port', str(base + 1)], env0, open(f'{out}/fake.out', 'w'), open(f'{out}/fake.err', 'w'), cwd=args.repo)
            for _ in range(100):
                try: urllib.request.urlopen(f'http://127.0.0.1:{base}/v1/time', timeout=1).read(); break
                except Exception: time.sleep(0.2)
            if server == 'fault':
                rq = urllib.request.Request(f'http://127.0.0.1:{base}/__fake/fault', data=json.dumps({'failRate': 1}).encode(), headers={'content-type': 'application/json'}, method='POST')
                urllib.request.urlopen(rq, timeout=3).read()
        if spec.get('relay') or True:
            spawn([sys.executable, os.path.join(HERE, 'online_netsim.py'), '--ip', args.ip, '--stun-port', str(sp), '--turn-port', str(tp), '--secret', 'mp5secret', '--log', f'{out}/netsim.log'], env0, open(f'{out}/netsim.out', 'w'), open(f'{out}/netsim.err', 'w'))
        for i, c in enumerate(spec['consoles']):
            wait = c['delay'] - (time.time() - t0)
            if wait > 0: time.sleep(wait)
            e = dict(env0)
            d = f'{out}/save{c["name"]}'; os.makedirs(d + '/acct', exist_ok=True)
            sc = f'{out}/script.{c["name"]}'
            open(sc, 'w').write(c['script'])
            frames = args.frames or (16000 if spec.get('party', True) else 9000)
            e.update({'MP5SVC_URL': f'http://127.0.0.1:{base}', 'MP5_ONLINE_DIR': d + '/acct', 'MP5_ONLINE_TEST': sc, 'MP5_ONLINE_KIND': str(c['kind']),
                      'MLH_NET_STUN': f'{args.ip}:{sp}', 'MLH_NET_LOCAL_IP': args.ip, 'MLH_NET_PORT': str(udp + i), 'MLH_NET_TURN_ADDR': f'{args.ip}:{tp}',
                      'MP5_NET_NAME': c['name'], 'MP5_NET_DROP_MS': '3000', 'MP5_NET_SESSION_SAVE': f'{out}/session{c["name"]}.sav',
                      'MP5NET_CK_LOG': f'{out}/{c["name"]}.ck', 'MP5_NET_DIGEST_LOG': f'{out}/{c["name"]}.dig', 'MP5_TEST_TURNS': '2', 'MP5_DISC': os.environ.get('MP5_DISC', '/build/mp5-disc'), 'MP5_PADS': '1'})
            if args.gl: e['MP5_HOST_PRESENT'] = '1'
            e.update(c['env'])
            cmd = [args.exe, '--frames', str(frames), '--pad-script', c['pad'], '--save-dir', d, '--shots', f'{out}/shots'] + (['--render', '960x544'] if args.gl else [])
            o = open(f'{out}/{c["name"]}.log', 'w')
            runs.append((c, spawn(cmd, e, o, subprocess.STDOUT, cwd=out), o))
        codes = {}
        end = time.time() + args.timeout
        for c, p, o in runs:
            try: codes[c['name']] = p.wait(timeout=max(1, end - time.time()))
            except subprocess.TimeoutExpired: os.killpg(p.pid, signal.SIGKILL); codes[c['name']] = 'timeout'
            o.close()
    finally:
        for p in procs:
            try: os.killpg(p.pid, signal.SIGTERM)
            except Exception: pass
        time.sleep(0.3)
        for p in procs:
            try: os.killpg(p.pid, signal.SIGKILL)
            except Exception: pass
    bad = []
    texts = {}
    for c in spec['consoles']:
        t = open(f'{out}/{c["name"]}.log', errors='replace').read(); texts[c['name']] = t
        if '[onlinetest] FAIL' in t: bad.append(f'{c["name"]}: ' + re.search(r'\[onlinetest\] FAIL: (.*)', t).group(1))
        if 'page returned' not in t: bad.append(f'{c["name"]}: page never returned')
        elif spec.get('party', True) and 'page returned 1' not in t: bad.append(f'{c["name"]}: no party was launched')
        if codes.get(c['name']) not in (0, None) : bad.append(f'{c["name"]}: exit {codes.get(c["name"])}')
    if spec.get('digest'):
        ck = {c['name']: open(f'{out}/{c["name"]}.ck').read().splitlines() if os.path.exists(f'{out}/{c["name"]}.ck') else [] for c in spec['consoles']}
        n = min(len(v) for v in ck.values())
        if n < 600: bad.append(f'only {n} lockstep frames with a digest')
        else:
            first = list(ck.values())[0]
            for k, v in ck.items():
                if v[:n] != first[:n]: bad.append(f'digest differs on {k}'); break
        texts['_ck'] = f'lockstep frames compared: {n}'
        ovls = set()
        for c in spec['consoles']:
            for m in re.findall(r'overlay (\w+)', texts[c['name']]): ovls.add(m)
    ok = not bad
    print(('PASS ' if ok else 'FAIL ') + name + f' ({time.time()-t0:.0f}s) ' + ('; '.join(bad) if bad else texts.get('_ck', '')), flush=True)
    return ok

res = [run(n, None) for n in args.scen.split(',')]
sys.exit(0 if all(res) else 1)

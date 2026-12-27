#!/usr/bin/env python3
"""M2-2 lobby scenarios: the real game (host build, lobby page opened by lobby_host_test.c) against scripted consoles (lobby_toy) on loopback.
usage: lobby_scen.py --exe EXE --toy lobby_toy [--scen host,guest,closed,leave] [--out DIR] [--realtime]
Each scenario writes a pad script (what the player presses) and a driver script (shots, cues to the toys), starts the toys, runs the game through
/build/mptools/heavy.sh (ONE game host at a time: ~2.6 GB), and checks the '[lobbytest]' / toy output lines. Exit status = number of failures."""
import argparse, os, subprocess, sys, time, re, shutil

ap = argparse.ArgumentParser()
ap.add_argument('--exe', required=True); ap.add_argument('--toy', required=True)
ap.add_argument('--scen', default='host,guest,closed,leave'); ap.add_argument('--out', default='/tmp/m22/scen')
ap.add_argument('--disc', default=os.environ.get('MP5_DISC', '/build/mp5-disc'))
ap.add_argument('--gl', action='store_true'); ap.add_argument('--base-port', type=int, default=24620)
args = ap.parse_args()

PRE = """# lobby scenario: boot -> file select -> mode select (as mp_hub.pad), then the driver opens the lobby 60 frames after mode select starts
log boot: skip logos, title
wait 150
mash_until fileseldll START+A every 40 timeout 3000
wait 200
mash_until mdseldll A every 40 timeout 2000
"""

# timeline entries: (L, 'pad', 'press X') | (L, 'shot', name) | (L, 'cue', who, text) | (L, 'end') ; L = frames from the lobby process start
# (the pad script starts counting at mode select + 62: the process is created at +60, runs from the next frame)
S = {}
S['host'] = dict(role='host', name='KIRA', seats=1, toys=[('g1', 'guest', 1, ''), ('g2', 'guest', 2, '')], tl=[
    (30, 'shot', 'h01_host_alone'),
    (40, 'cue', 'g1', 'join'),
    (150, 'shot', 'h02_guest_joined'),
    (160, 'pad', 'press A'),
    (185, 'shot', 'h03_start_refused'),
    (200, 'pad', 'press RIGHT'),
    (215, 'cue', 'g1', 'ready'),
    (320, 'shot', 'h04_all_ready_minigame'),
    (330, 'pad', 'press LEFT'),
    (350, 'pad', 'press DOWN'),
    (370, 'pad', 'press X'),
    (400, 'shot', 'h05_kick_box'),
    (410, 'pad', 'press B'),
    (440, 'shot', 'h06_kick_cancelled'),
    (450, 'pad', 'press X'),
    (480, 'pad', 'press A'),
    (600, 'shot', 'h07_after_kick'),
    (610, 'cue', 'g1', 'join'),
    (620, 'cue', 'g2', 'join'),
    (760, 'shot', 'h08_four_seats'),
    (770, 'cue', 'g1', 'ready'),
    (780, 'cue', 'g2', 'ready'),
    (900, 'shot', 'h09_full_ready'),
    (910, 'pad', 'press B'),
    (940, 'shot', 'h10_close_box'),
    (950, 'pad', 'press B'),
    (990, 'pad', 'press A'),       # Start
    (1300, 'end')],
    expect=['lobby opens (host)', 'lobby returned START mode=0', 'begin rc=0'],
    toy_expect={'g1': ['JOINED', 'START mode=0', 'BEGIN rc=0', 'BROWSE why=The host removed you from the room.'], 'g2': ['JOINED', 'START mode=0', 'BEGIN rc=0']})
S['guest'] = dict(role='guest', name='YUKI', seats=1, toys=[('host', 'host', 1, ''), ('g2', 'guest', 2, '--auto-join')], tl=[
    (60, 'shot', 'g01_joined_not_ready'),
    (70, 'pad', 'press A'),
    (130, 'shot', 'g02_ready'),
    (140, 'cue', 'g2', 'ready'),
    (200, 'shot', 'g03_all_ready'),
    (210, 'cue', 'host', 'mode 1'),
    (280, 'shot', 'g04_host_picked_minigames'),
    (290, 'pad', 'press A'),
    (340, 'shot', 'g05_not_ready_again'),
    (350, 'pad', 'press A'),
    (400, 'cue', 'host', 'start'),
    (700, 'end')],
    expect=['lobby opens (guest)', 'lobby returned START mode=1', 'begin rc=0'],
    toy_expect={'host': ['START mode=1', 'BEGIN rc=0'], 'g2': ['START', 'BEGIN rc=0']})
S['closed'] = dict(role='guest', name='YUKI', seats=1, toys=[('host', 'host', 1, '')], tl=[
    (60, 'shot', 'c01_joined'),
    (80, 'cue', 'host', 'leave'),
    (180, 'shot', 'c02_room_closed_notice'),
    (190, 'pad', 'press A'),
    (400, 'end')],
    expect=['lobby opens (guest)', "lobby returned ENDED mode=0 why='The host left the room.'"],
    toy_expect={'host': ['PLAYERS 2']})
S['leave'] = dict(role='guest', name='YUKI', seats=1, toys=[('host', 'host', 1, '')], tl=[
    (60, 'shot', 'e01_joined'),
    (80, 'pad', 'press B'),
    (400, 'end')],
    expect=['lobby opens (guest)', "lobby returned LEFT mode=0 why=''"],
    toy_expect={'host': ['PLAYERS 2', 'PLAYERS 1']})

def run(name):
    sc = S[name]
    out = os.path.join(args.out, name); shutil.rmtree(out, ignore_errors=True); os.makedirs(out + '/shots'); os.makedirs(out + '/save'); os.makedirs(out + '/cue')
    base = args.base_port; ports = [base] + [base + 1 + i for i in range(len(sc['toys']))]
    tl = sorted(sc['tl'], key=lambda e: e[0])
    # pad script: waits between pad events, counted from mode select + 62
    pad = PRE + 'wait 62\n'; t = 0
    for e in tl:
        if e[1] == 'pad':
            pad += f'wait {max(0, e[0] - t)}\n{e[2]} gap 1\n'; t = e[0] + 6
    endL = [e[0] for e in tl if e[1] == 'end'][0]
    pad += f'wait {max(0, endL - t)}\nquit\n'
    open(f'{out}/pad.pad', 'w').write(pad)
    drv = ''.join(f'{e[0]} shot {e[2]}\n' if e[1] == 'shot' else f'{e[0]} cue {e[2]} {e[3]}\n' for e in tl if e[1] in ('shot', 'cue'))
    open(f'{out}/driver.txt', 'w').write(drv)
    env = dict(os.environ, MP5NET_BCAST=','.join(f'127.0.0.1:{p}' for p in ports), MP5_DISC=args.disc, GXV_LA88='0', MP5_PAD_STRICT='0',
               MP5_LOBBY_TEST=sc['role'], MP5_LOBBY_PORT=str(ports[0]), MP5_LOBBY_NAME=sc['name'], MP5_LOBBY_SEATS=str(sc['seats']),
               MP5_LOBBY_SCRIPT=f'{out}/driver.txt', MP5_LOBBY_CUEDIR=f'{out}/cue', MP5_LOBBY_AT='60', MP5_NET_DET='')
    del env['MP5_NET_DET']
    toys = []
    for i, (who, role, seats, extra) in enumerate(sc['toys']):
        open(f'{out}/cue/{who}.txt', 'w').close()
        cmd = [args.toy, '--role', role, '--port', str(ports[1 + i]), '--name', who, '--seats', str(seats), '--cue', f'{out}/cue/{who}.txt', '--find', 'KIRA' if sc['role'] == 'host' else 'host'] + extra.split()
        if role == 'host': cmd[cmd.index('--name') + 1] = 'host'
        toys.append((who, subprocess.Popen(cmd, stdout=open(f'{out}/toy_{who}.log', 'w'), stderr=subprocess.STDOUT, env=env)))
    gamecmd = ['/build/mptools/heavy.sh', args.exe, '--frames', '9000', '--pad-script', f'{out}/pad.pad', '--shots', f'{out}/shots', '--save-dir', f'{out}/save']
    try:
        with open(f'{out}/run.log', 'w') as lg: rc = subprocess.run(gamecmd, env=env, stdout=lg, stderr=subprocess.STDOUT, timeout=900).returncode
    finally:
        time.sleep(1)
        for who, p in toys:
            if p.poll() is None: p.terminate()
        for who, p in toys:
            try: p.wait(5)
            except Exception: p.kill()
    log = open(f'{out}/run.log', errors='replace').read()
    fails = []
    if re.search(r'fatal signal|PANIC|Assertion', log): fails.append('game crashed')
    for x in sc['expect']:
        if x not in log: fails.append(f'game log lacks: {x}')
    for who, exp in sc['toy_expect'].items():
        tl_ = open(f'{out}/toy_{who}.log', errors='replace').read()
        for x in exp:
            if x not in tl_: fails.append(f'toy {who} lacks: {x}')
    print(('FAIL ' if fails else 'PASS ') + name + (' : ' + '; '.join(fails) if fails else '') + f'  (game exit {rc}, logs in {out})')
    return len(fails) > 0

bad = sum(run(n) for n in args.scen.split(','))
sys.exit(bad)

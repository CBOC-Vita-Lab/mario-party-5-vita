#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Settings > Computer Turns: no board event that can take in a person may run fast.  fast_events_test.sh EXE DISC OUT [BOARD]
# One person and three computers with Computer Turns = Fast.  Run 1: the computers use every kind of capsule in turn (thirteen turns); run 2:
# only the Chain Chomp (its victim mashes a button); run 3: Bowser, Donkey Kong, VS and ? spaces.  Every event must show 0 fast steps, every kind must have
# come up, a person must have been a victim who pressed buttons, and the rest of the computers' turns must still have been fast.
X=$(realpath "$1") DISC=$(realpath "$2") O=$3 B=${4:-0}; P=$(cd "$(dirname "$0")" && pwd); mkdir -p "$O"; O=$(realpath "$O")
run() { local d=$O/$1; shift; rm -rf "$d"; mkdir -p "$d"; echo "computer_turns=fast" > "$d/c.ini"
  ( cd "$d"; env MP5_DISC="$DISC" MP5_CONFIG="$d/c.ini" MP5_PAD_STRICT=1 MP5_PAD_QUIT_AT_END=1 MP5_TEST_SAVE_DIR="$d" MP5_TEST_SAVE_FRESH=1 MP5_TEST_BOARD=$B MP5_TEST_CHARS=5,4,6,7 \
    MP5_TEST_FAST_CHECK=1 MP5_FAST_LOG=1 "$@" timeout 900 "$X" --frames 400000 --pad-script "$P/routes/n_party.pad" --save-dir "$d" > log 2>&1 ); echo "$d: exit $?"; }
run all MP5_TEST_CAPSULES=1 MP5_TEST_CAPSULE_USE=1 MP5_TEST_TURNS=13
run chomp MP5_TEST_CAPSULES=32,32 MP5_TEST_CAPSULE_USE=1 MP5_TEST_TURNS=5
run spaces MP5_TEST_MASU=3,8,7,4 MP5_TEST_TURNS=8
python3 -I - "$O" <<'P'
import re, sys, collections
o = sys.argv[1]; bad = []; kinds = collections.defaultdict(lambda: [0, 0, 0, 0]); acts = []; fast = 0
for r in ('all', 'chomp', 'spaces'):
    t = open('%s/%s/log' % (o, r), errors='replace').read()
    if 'PARTY DONE' not in t: bad.append(r + ': the party did not come to its end')
    for no, st, f, who in re.findall(r'\[fastcheck\] event (-?\d+) player \d: steps (\d+) fast (\d+) person changed (\S+)', t):
        k = kinds[int(no)]; k[0] += 1; k[1] += int(st); k[2] += int(f); k[3] += who != '-'
    acts += [(int(a), int(b)) for a, b in re.findall(r'\[fastcheck\] person \d acts: steps (\d+) fast (\d+)', t)]
    fast += len(re.findall(r'\[fast\] computer turns', t))
for no in sorted(kinds): print('capsule %3d%s: %3d events, %6d steps, %d fast, a person was changed in %d' % (no, ' (? space)' if no < 0 else '', *kinds[no]))
print('a person pressed buttons in a computer\'s event: %d times, %d steps, %d fast' % (len(acts), sum(a for a, _ in acts), sum(b for _, b in acts)))
want = [-1] + [i for i in range(39) if i not in (7, 8, 9, 18, 19, 26, 27, 28, 29)]
bad += ['capsule %d never came up' % k for k in want if k not in kinds]
bad += ['capsule %d ran fast' % k for k in kinds if kinds[k][2]]
if not acts: bad.append('no person had to press buttons')
if any(b for _, b in acts): bad.append('a person pressed buttons in a fast turn')
if not fast: bad.append('no turn ran fast at all')
print('\n'.join(bad) if bad else 'fast events ok'); sys.exit(bool(bad))
P

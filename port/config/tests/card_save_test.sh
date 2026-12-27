#!/bin/bash
# P3: host test of the crash-safe card save.  Run through /build/mptools/heavy.sh.   usage: card_save_test.sh [outdir]
set -u
R=$(cd "$(dirname "$0")/../../.." && pwd); T=${1:-$(mktemp -d)}; mkdir -p $T; fail=0
export MP5_TEST_CARD_WAIT_MS=600   # (12 s on the console)
P=$R/port; INC="-DMP5_NO_HITCH -DTARGET_HOST=1 -DTARGET_PC=1 -DBYTESWAPPING=1 -I$P/include -I$P/config -I$P/runtime -I$P/gx/sdk-gx/include -I/build/mp5/build/GP5E01_00/include -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -include $P/include/port/pc_compat.h -idirafter $R/include"
gcc -m32 -w $INC $R/port/config/tests/test_card_save.c $R/port/runtime/card_host.c -o $T/cardtest || { echo BUILD FAILED; exit 1; }
gcc -m32 -shared -fPIC -w $R/port/config/tests/card_fault.c -o $T/card_fault.so -ldl || { echo BUILD FAILED; exit 1; }
chk() { if [ "$2" == "$3" ]; then echo "PASS $1: $3"; else echo "FAIL $1: got '$3' want '$2'"; fail=1; fi; }
ld() { $T/cardtest $S load | grep -a "LOADED\|recovered\|damaged" | tr '\n' ' ' | sed 's/ *$//'; }
G=slotA/TESTSAVE.gci
echo "== normal cycle"
S=$T/n; rm -rf $S; for v in 1 2 3; do $T/cardtest $S save $v >/dev/null; chk "save $v then load" "LOADED $v" "$(ld)"; done
ls $S/slotA | tr '\n' ' '; echo
chk "bak holds previous save" "2" "$(tail -c 1 $S/$G.bak | od -An -tu1 | tr -d ' ')"
chk "no .tmp left" "0" "$(ls $S/slotA | grep -c '\.tmp')"
echo "== kill during save (new value 9 over old 5), cut points"
for cut in 1 2 3 4; do
  S=$T/c$cut; rm -rf $S; $T/cardtest $S save 5 >/dev/null
  MP5_TEST_CARD_CUT=$cut MP5_TEST_CARD_CUT_SAVE=1 $T/cardtest $S save 9 >/dev/null 2>&1; rc=$?
  chk "cut $cut killed (abort)" 134 $rc
  case $cut in 1|2) want="LOADED 5";; 3) want="recovered";; 4) want="LOADED 9";; esac
  got=$(ld); if [ $cut == 3 ]; then case "$got" in *recovered*"LOADED 9") ;; *) want="x";; esac; fi
  case "$got" in *"$want"*) echo "PASS cut $cut next boot: $got";; *) echo "FAIL cut $cut next boot: got '$got' want '$want'"; fail=1;; esac
  # and it can save again afterwards
  $T/cardtest $S save 7 >/dev/null; chk "cut $cut save after recovery" "LOADED 7" "$(ld | grep -o 'LOADED [0-9]*')"
done
echo "== corrupt main -> .bak"
S=$T/k; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null
head -c 5000 $S/$G > $S/x && mv $S/x $S/$G      # truncated main
got=$(ld); case "$got" in *"LOADED 4"*recovered*|*recovered*"LOADED 4"*) echo "PASS truncated main -> .bak (prev save 4): $got";; *) echo "FAIL truncated: $got"; fail=1;; esac
S=$T/k2; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null
printf 'garbage' | dd of=$S/$G bs=1 seek=56 conv=notrunc 2>/dev/null   # bad header block count
got=$(ld); case "$got" in *"LOADED 4"*) echo "PASS bad header -> .bak: $got";; *) echo "FAIL bad header: $got"; fail=1;; esac
S=$T/k3; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null; rm $S/$G
got=$(ld); case "$got" in *"LOADED 4"*) echo "PASS missing main -> .bak: $got";; *) echo "FAIL missing main: $got"; fail=1;; esac
echo "== both bad: no crash"
S=$T/k4; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null; : > $S/$G; : > $S/$G.bak
chk "both empty" "LOADED NONE" "$(ld | grep -o 'LOADED [A-Z0-9]*')"
echo "== write failure (read-only slot dir; skipped as root)"
if [ "$(id -u)" != 0 ]; then S=$T/ro; rm -rf $S; $T/cardtest $S save 4 >/dev/null; chmod a-w $S/slotA; $T/cardtest $S save 8 | tail -2; chmod u+w $S/slotA; chk "old save kept" "LOADED 4" "$(ld)"; fi
echo "== disk full (/dev/full is not a directory; use a 64 KiB tmpfs-like limit via ulimit -f)"
S=$T/f; rm -rf $S; $T/cardtest $S save 4 >/dev/null
out=$(bash -c "ulimit -f 6; $T/cardtest $S save 8" 2>&1 | grep -a 'failed\|SAVE FAILED' | tr '\n' ' '); echo "$out"
case "$out" in *"write failed -5"*) echo "PASS full -> IOERROR + message";; *) echo "FAIL full: $out"; fail=1;; esac
chk "old save kept after full" "LOADED 4" "$(ld | grep -o 'LOADED [0-9]*')"
chk "no stray .tmp after full" "0" "$(ls $S/slotA | grep -c '\.tmp')"
echo "== the card does not answer (a folder in the file's place: it is there, and every read fails): nothing is moved, replaced or created"
S=$T/r; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null; rm $S/$G; mkdir $S/$G
chk "mount is refused" "mount failed" "$($T/cardtest $S save 9 2>/dev/null | grep -a 'mount failed')"
chk "the file is left alone" "TESTSAVE.gci TESTSAVE.gci.bak" "$(ls $S/slotA | tr '\n' ' ' | sed 's/ $//')"
rmdir $S/$G; got=$(ld); case "$got" in *"LOADED 4"*) echo "PASS and the backup is still good: $got";; *) echo "FAIL backup: $got"; fail=1;; esac
S=$T/r2; rm -rf $S; mkdir -p $S; : > $S/slotA
chk "folder cannot be opened: refused" "mount failed" "$($T/cardtest $S save 9 2>/dev/null | grep -a 'mount failed')"
echo "== forced read failures: the newest save comes back, never the older one in silence"
S=$T/u; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null
chk "3 failed reads, then the card answers" "LOADED 6" "$(MP5_TEST_CARD_READ_FAIL=3 $T/cardtest $S load | grep -a -o 'LOADED.*\|ASKED.*')"
chk "no answer in the whole time, Try again" "ASKED read LOADED 6" "$(ASK=1 MP5_TEST_CARD_READ_FAIL=5 $T/cardtest $S load | grep -a -o 'LOADED.*\|ASKED read' | tr '\n' ' ' | sed 's/ $//')"
chk "go on without saving: the game gets an error, not an empty card" "ASKED read mount failed" "$(ASK=0 MP5_TEST_CARD_READ_FAIL=99 $T/cardtest $S save 9 | grep -a -o 'mount failed\|ASKED read' | tr '\n' ' ' | sed 's/ $//')"
chk "nothing was moved" "TESTSAVE.gci TESTSAVE.gci.bak" "$(ls $S/slotA | tr '\n' ' ' | sed 's/ $//')"
chk "still the newest" "LOADED 6" "$(ld)"
echo "== a damaged save: the player is asked before the older one is used"
head -c 5000 $S/$G > $S/x && mv $S/x $S/$G
chk "Exit changes nothing" "TESTSAVE.gci TESTSAVE.gci.bak" "$(ASK=0 $T/cardtest $S load | grep -a LOADED; ls $S/slotA | tr '\n' ' ' | sed 's/ $//')"
chk "Continue uses the older one" "ASKED damaged: TESTSAVE.gci: the save before it is used LOADED 4" "$(ASK=1 $T/cardtest $S load | grep -a -o 'LOADED.*\|ASKED.*' | tr '\n' ' ' | sed 's/ $//')"
echo "== a card that goes silent at any one look (open, stat and folder all fail): never no save, never the older one, never a new one over it"
ask() { ASK=$1 LD_PRELOAD=$T/card_fault.so "${@:2}" 2>/dev/null | grep -a -o 'LOADED.*\|ASKED [a-z]*\|mount failed\|saved.*' | tr '\n' ' ' | sed 's/ $//'; }
S=$T/v; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null
for n in 1 2 3 4 5 6; do chk "silent from look $n for 2 looks" "LOADED 6" "$(FAULT_FROM=$n FAULT_LOOKS=2 ask 1 $T/cardtest $S load)"; done
chk "silent for good from look 1: an error" "ASKED read mount failed" "$(FAULT_FROM=1 FAULT_LOOKS=999 ask 0 $T/cardtest $S save 9)"
chk "silent for good after the mount: the save fails" "write failed -5" "$(FAULT_FROM=2 FAULT_LOOKS=999 LD_PRELOAD=$T/card_fault.so $T/cardtest $S save 9 2>/dev/null | grep -a -o 'write failed -5')"
chk "the folder's list breaks off, then works" "LOADED 6" "$(FAULT_DIR=2 ask 1 $T/cardtest $S load)"
chk "the folder's list never ends well: an error" "ASKED read mount failed" "$(FAULT_DIR=999 ask 0 $T/cardtest $S save 9)"
chk "both files are as they were" "TESTSAVE.gci TESTSAVE.gci.bak 6 4" "$(ls $S/slotA | tr '\n' ' ')$(tail -c 1 $S/$G | od -An -tu1 | tr -d ' ') $(tail -c 1 $S/$G.bak | od -An -tu1 | tr -d ' ')"
echo "== the first mount of a run found the save; later the folder looks empty: a card that does not answer"
chk "second mount" "LOADED 6 ASKED read second mount failed" "$(ASK=0 LD_PRELOAD=$T/card_fault.so FAULT_EMPTY=2 $T/cardtest $S twice 2>/dev/null | grep -a -o 'LOADED.*\|ASKED [a-z]*\|second.*' | tr '\n' ' ' | sed 's/ $//')"
echo "== the write itself: the card does not say whether the old file is there"
S=$T/w; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null
LD_PRELOAD=$T/card_fault.so FAULT_STAT=1 $T/cardtest $S save 9 >/dev/null 2>&1
chk "old save and its backup kept" "6 4" "$(tail -c 1 $S/$G | od -An -tu1 | tr -d ' ') $(tail -c 1 $S/$G.bak | od -An -tu1 | tr -d ' ')"
echo "== a file under our name that holds something else: kept as .bad, the .bak stays"
S=$T/x; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null; printf 'OTHERGAM' | dd of=$S/$G bs=1 seek=8 conv=notrunc 2>/dev/null
chk "a new save is made" "saved 9" "$($T/cardtest $S save 9 2>/dev/null | grep -a saved)"
chk "nothing is lost" "9 4 6" "$(for e in '' .bak .bad; do tail -c 1 $S/$G$e | od -An -tu1 | tr -d ' '; done | tr '\n' ' ' | sed 's/ $//')"
echo "== the file itself is gone, only the older copy is there: said, then used"
S=$T/y; rm -rf $S; $T/cardtest $S save 4 >/dev/null; $T/cardtest $S save 6 >/dev/null; rm $S/$G
chk "asked first" "ASKED damaged LOADED 4" "$(ASK=1 $T/cardtest $S load | grep -a -o 'LOADED.*\|ASKED [a-z]*' | tr '\n' ' ' | sed 's/ $//')"
[ $fail == 0 ] && echo "ALL PASS" || echo "SOME FAILED"; exit $fail

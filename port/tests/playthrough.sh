#!/bin/bash
# P5-A/P5-B: scripted host playthrough with PASS/FAIL per stage and a PNG of each key screen (regression baseline for GXM).
#   usage: playthrough.sh [-n] [-p PAD] [-o OUTDIR] [-f FRAMES] [-t TURNS] [-e EXE]
#     default: gl back end (build/host32gl/mp5_host32: x86-32 EGL/GLES2 on llvmpipe, needs libegl1:i386 libgles2:i386 libgl1-mesa-dri:i386),
#              pad party_toydream.pad, 2 party turns (MP5_TEST_TURNS), 60000 frames max, output /tmp/mp5pt
#     -n  null back end (build/host32/mp5_host32): stages only, no pictures (several times faster)
#     -p minigame_freeplay.pad  checks the Mini-Game mode stages instead
#   Build the gl exe:  cmake -S port -B build/host32gl -G Ninja -DMP5_GX_BACKEND=gl && /build/mptools/heavy.sh ninja -C build/host32gl -j2 mp5_host32
#   GXV_LA88=0 is set for the gl host: its GLES2 LUMINANCE textures have alpha 1, so I4 text (the message font) comes out as white boxes; the Vita default (2) is right.
#   Exit status: number of FAILed stages. Pictures: OUTDIR/shots/*.png (one per "shot" line of the pad), OUTDIR/contact.png (sheet of all).
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
exe=$root/build/host32gl/mp5_host32; pad=party_toydream.pad; out=/tmp/mp5pt; frames=60000; turns=2; null=0
while getopts "np:o:f:t:e:" o; do case $o in n) null=1; exe=$root/build/host32/mp5_host32;; p) pad=$OPTARG;; o) out=$OPTARG;; f) frames=$OPTARG;; t) turns=$OPTARG;; e) exe=$OPTARG;; *) exit 64;; esac; done
[ -f "$pad" ] || pad=$here/$pad
DISC=${MP5_DISC:-/build/mp5-disc}
rm -rf "$out"; mkdir -p "$out/shots" "$out/save"
log=$out/run.log
echo "playthrough: exe=$exe pad=$(basename $pad) turns=$turns frames<=$frames out=$out"
/build/mptools/heavy.sh env MP5_DISC=$DISC GXV_LA88=${GXV_LA88:-0} MP5_PAD_STRICT=1 MP5_PAD_QUIT_AT_END=1 MP5_TEST_TURNS=$turns "$exe" --frames $frames --pad-script "$pad" --verbose \
    --shots "$out/shots" --save-dir "$out/save" > "$log" 2>&1
rc=$?
fails=0
pass() { printf "PASS  %-24s %s\n" "$1" "$2"; }
fail() { printf "FAIL  %-24s %s\n" "$1" "$2"; fails=$((fails+1)); }
ovl() { grep -m1 "^\[ovl\] frame [0-9]*: enter $1\b" "$log" | grep -v STUB | sed 's/.*frame \([0-9]*\):.*/\1/'; }
stage() { # name overlay-regex
    local f; f=$(grep -i -m1 "^\[ovl\] frame [0-9]*: enter $2" "$log" | grep -v STUB | sed 's/.*frame \([0-9]*\):.*/\1/')
    if [ -n "$f" ]; then pass "$1" "($2 entered at frame $f)"; else fail "$1" "($2 never entered)"; fi
}
if grep -q "fatal signal\|abort\|PANIC\|Assertion" "$log"; then fail "no crash" "$(grep -m1 'fatal signal\|PANIC\|Assertion' "$log")"; else pass "no crash" "(exit $rc)"; fi
if grep -q "TIMEOUT waiting" "$log"; then fail "no script timeout" "$(grep -m1 'TIMEOUT waiting' "$log")"; else pass "no script timeout" ""; fi
if [ "$(basename $pad)" = minigame_freeplay.pad ]; then
    stage "boot" bootdll; stage "file select" fileseldll; stage "mode select" mdseldll; stage "mini-game menu" mdminidll
    mg=$(grep -i "^\[ovl\] frame [0-9]*: enter m5[0-9][0-9]dll" "$log" | grep -v STUB | head -1)
    if [ -n "$mg" ]; then pass "minigame module" "($mg)"; else fail "minigame module" "(no m5xx module entered; stubs: $(grep -c 'STUB' "$log"))"; fi
else
    stage "boot" bootdll; stage "file select" fileseldll; stage "mode select" mdseldll; stage "party setup" mdpartydll; stage "board" 'w01dll'
    t=$(grep "^\[state\]" "$log" | sed -n 's/.*ovl=w01dll .*turn=\([0-9]*\)\/\([0-9]*\).*/\1/p' | sort -n | tail -1)
    if [ -n "$t" ] && [ "$t" -ge 2 ]; then pass "board turns" "(reached turn $t)"; else fail "board turns" "(max turn seen: ${t:-none})"; fi
    c=$(grep "^\[state\]" "$log" | sed -n 's/.*ovl=w01dll .*p0 coin=\([0-9]*\).*/\1/p' | sort -u | wc -l)
    if [ "$c" -ge 2 ]; then pass "board coins change" "($c distinct p0 coin values: dice/spaces work)"; else fail "board coins change" "(p0 coin never changed)"; fi
    stage "minigame instructions" instdll
    mg=$(grep -i "^\[ovl\] frame [0-9]*: enter m5[0-9][0-9]dll" "$log" | grep -v STUB | head -1)
    if [ -n "$mg" ]; then pass "minigame module" "($mg)"; else fail "minigame module" "(no m5xx module entered; stub minigames: $(grep -c 'STUB' "$log"))"; fi
    stage "party results" partyresult
fi
n=$(grep -c "vertex array read out of range\|CALL_DL .*not mapped\|not registered" "$log")
if [ "$n" -eq 0 ]; then pass "no vgx errors" ""; else fail "no vgx errors" "($n lines, e.g. $(grep -m1 'out of range\|not mapped' "$log"))"; fi
echo "stub modules hit: $(grep 'STUB' "$log" | grep -o 'enter [a-z0-9]*' | sort -u | tr '\n' ' ')"
if [ $null -eq 0 ]; then
    want=$(grep -c "^shot " "$pad"); got=$(ls "$out/shots"/*.png 2>/dev/null | grep -v '/f[0-9]*\.png' | wc -l)
    if [ "$got" -ge "$want" ] && [ "$want" -gt 0 ]; then pass "screenshots" "($got of $want)"; else fail "screenshots" "($got of $want)"; fi
    python3 -I - "$out/shots" "$out/contact.png" <<'PY'
import sys,glob,os
from PIL import Image
fs=sorted(glob.glob(sys.argv[1]+'/*.png'))
if not fs: sys.exit()
W,H=320,240; cols=4; rows=(len(fs)+cols-1)//cols
im=Image.new('RGB',(W*cols,H*rows))
blank=[]
for i,f in enumerate(fs):
    p=Image.open(f).convert('RGB'); 
    if p.getextrema()==((0,0),(0,0),(0,0)): blank.append(os.path.basename(f))
    im.paste(p.resize((W,H)),((i%cols)*W,(i//cols)*H))
im.save(sys.argv[2])
print("contact sheet:",sys.argv[2],"| all-black pictures:",blank or "none")
PY
fi
echo "[$fails stage(s) FAILED]  log: $log"
exit $fails

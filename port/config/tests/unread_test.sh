#!/bin/bash
# "The card does not answer" is not "there is no such file": settings, the files of an extracted disc, the online account.   usage: unread_test.sh [outdir]
set -u
R=$(cd "$(dirname "$0")/../../.." && pwd); T=${1:-$(mktemp -d)}; P=$R/port; H=$P/config/tests; N=$P/net; mkdir -p $T; fail=0
INC="-DMP5_NO_HITCH -DTARGET_HOST=1 -DTARGET_PC=1 -DBYTESWAPPING=1 -I$P/include -I$P/config -I$P/runtime -I$P/gx/sdk-gx/include -I/build/mp5/build/GP5E01_00/include -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -fpermissive -include $P/include/port/pc_compat.h -idirafter $R/include"
gcc -m32 -shared -fPIC -w $H/card_fault.c -o $T/fault.so -ldl &&
gcc -m32 -w -DT_SETTINGS -I$P/config $H/unread_test.c $P/config/mp5_settings.c $P/vita/src/ui/controls_layout.c -o $T/settings &&
gcc -m32 -w -DT_DISC $INC $H/unread_test.c $P/runtime/dvd_host.c -o $T/disc &&
g++ -m32 -w -std=c++17 -I$N -I$N/vendor -I$N/vendor/vlink -I$N/vendor/vlink/online $H/unread_test_account.cpp $N/mp5svc.cpp -o $T/account -lpthread || { echo BUILD FAILED; exit 1; }
chk() { if [ "$2" == "$3" ]; then echo "PASS $1: $3"; else echo "FAIL $1: got '$3' want '$2'"; fail=1; fi; }
flt() { env LD_PRELOAD=$T/fault.so "$@" 2>/dev/null; }
echo "== settings"
export MP5_CONFIG=$T/config.ini FAULT_NAME=config.ini
rm -f $T/config.ini*; $T/settings >/dev/null; chk "a new file" "1" "$(grep -c = $T/config.ini)"
printf 'player_name=ABC\nuntouched=1\n' >> $T/config.ini; cp $T/config.ini $T/good.ini
chk "no answer at the start, none at the save" "saved 0" "$(FAULT_FROM=1 FAULT_LOOKS=9999 flt $T/settings | grep -o 'saved.*')"
chk "the file is as it was" "same" "$(cmp -s $T/config.ini $T/good.ini && echo same)"
chk "no answer for a moment" "saved 1" "$(FAULT_FROM=1 FAULT_LOOKS=6 flt $T/settings | grep -o 'saved.*')"
chk "the other settings are still there" "player_name=ABC" "$(grep player_name $T/config.ini)"
cp $T/good.ini $T/config.ini; rm -f $T/config.ini.*
chk "no answer at the start, but at the save" "saved 1" "$(FAULT_FROM=1 FAULT_LOOKS=${LOOKS:-24} flt $T/settings | grep -o 'saved.*')"
chk "the other settings are still there" "player_name=ABC" "$(grep player_name $T/config.ini)"
echo "== a file of an extracted disc"
mkdir -p $T/d/files/data $T/d/sys; printf 12345678 > $T/d/files/data/Board.bin; export FAULT_NAME=oard.bin
chk "plain" "found 8 4" "$($T/disc $T/d data/Board.bin)"
chk "other case" "found 8 4" "$($T/disc $T/d DATA/board.BIN)"
chk "missing" "not found" "$($T/disc $T/d data/none.bin)"
chk "the look fails five times" "found 8 4" "$(FAULT_FROM=1 FAULT_LOOKS=5 flt $T/disc $T/d data/Board.bin)"
chk "the folder's list breaks off twice" "found 8 4" "$(FAULT_DIR=2 flt $T/disc $T/d DATA/BOARD.BIN)"
echo "== the online account"
export FAULT_NAME=online.dat; TOK=$(printf 'A%.0s' $(seq 43)); mkdir -p $T/o; rm -f $T/o/*
printf '{"token":"%s","name":"First","code":"X","base":"http://test.invalid","region":2,"relay":false,"delay":0}' $TOK > $T/o/online.dat; cp $T/o/online.dat $T/acct.good
chk "no answer: no new account is asked for" "start 0 then 0 requests 0" "$(FAULT_FROM=1 FAULT_LOOKS=9999 flt $T/account $T/o)"
chk "the file is as it was, alone" "same online.dat" "$(cmp -s $T/o/online.dat $T/acct.good && echo same) $(ls $T/o)"
chk "no answer for a moment" "start 1 then 1 requests 0" "$(FAULT_FROM=1 FAULT_LOOKS=4 flt $T/account $T/o)"
chk "still the first account" "First" "$(grep -o First $T/o/online.dat)"
rm -f $T/o/*; chk "really none: one is asked for" "start 0 then 0 requests 1" "$($T/account $T/o)"
[ $fail == 0 ] && echo "ALL PASS" || echo "SOME FAILED"; exit $fail

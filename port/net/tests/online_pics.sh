#!/bin/bash
# Pictures of the Online pages with made-up data, without a service: online_pics.sh BUILDDIR OUT   (BUILDDIR: a linked OpenGL build; first run online_test.sh build <its name>)
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; B="$(cd "$1" && pwd)"; O="$2"; N="${ONLINE_OUT:-/tmp/mp_online}"; mkdir -p "$O"; O="$(cd "$O" && pwd)"
gcc -m32 -O1 -c "$HERE/mp5svc_stub.c" -o "$N/net/mp5svc_stub.o" || exit 1
( cp "$HERE/online_test.sh" "$N/link_stub.sh"; sed -i "s#mp5svc.o#mp5svc_stub.o#; s#-o \$OUT/mp5_online_\$B#-o \$OUT/mp5_online_stub#; s#^HERE=\"[^;]*;#HERE=$HERE;#" "$N/link_stub.sh"; OUT="$N" bash "$N/link_stub.sh" link "$(basename "$B")" ) || exit 1
REG="wait privacy 3000|shot 01_privacy_first|sleep 34|press A|wait register 3000|shot 02_register|sleep 34|press A|wait creating 600|shot 03_creating|sleep 34|wait welcome 3000|shot 04_welcome|sleep 34|press A"
MAIN="|wait main 600|shot 05_main|sleep 34"
go() { # name stub-mode script
  mkdir -p "$O/$1"; printf "%s\n" "$REG$( [ $2 = toast ] || echo "$MAIN" )|$3" | tr '|' '\n' > "$O/$1/s.txt"
  printf 'wait 150\nmash_until fileseldll START+A every 40 timeout 4000\nwait 200\nmash_until mdseldll A every 40 timeout 3600\nwait 4000\nquit\n' > "$O/$1/p.pad"
  env MP5_SKIP_FORCE=4 MP5_SVC_STUB=$2 MP5_ONLINE_TEST="$O/$1/s.txt" MLH_KEYBOARD_NAME=WWWWWWWWWW MLH_KEYBOARD_CODE=ABC234 "MLH_KEYBOARD_TEXT=RIO#123" timeout 600 "$N/mp5_online_stub" --frames 9000 --pad-script "$O/$1/p.pad" --save-dir "$O/$1" --render 960x544 --shots "$O/$1" > "$O/$1/log" 2>&1
  echo "$1 rc=$? $(ls "$O/$1"/*.png | wc -l) pictures; $(grep -a "onlinetest.*\(FAIL\|timeout\)" "$O/$1/log" | head -2)"
}
D="press DOWN"
go full rooms "press DOWN|press A|wait rooms 600|sleep 60|shot 10_rooms|sleep 34|press DOWN 7|sleep 20|shot 11_rooms_down|sleep 34|press B|wait main|press DOWN|press A|wait create 600|sleep 10|shot 12_create|sleep 34|press DOWN 4|press A|sleep 20|shot 13_creating_room|sleep 34|wait room_host 900|sleep 20|shot 14_room_host|sleep 34|press DOWN|press A|wait invite_friend 600|sleep 40|shot 15_invite_friend|sleep 34|press B|wait room_host 600|press B|sleep 20|shot 16_leave_room|sleep 34|press A|wait main 900|press DOWN 3|press A|wait friends 600|sleep 60|shot 17_friends|sleep 34|press DOWN|press X|sleep 30|shot 18_friend_decline|sleep 34|wait friends 600|sleep 100|press DOWN|press X|sleep 30|shot 19_friend_remove|sleep 34|press B|sleep 20|press B|wait main 600|press DOWN|press A|wait report 600|sleep 20|shot 20_report|sleep 34|press A|sleep 10|shot 21_report_sending|sleep 34|sleep 200|shot 22_report_sent|sleep 34|press A|wait main 900|press DOWN|press A|wait privacy 600|sleep 20|shot 23_privacy|sleep 34|press B|wait main 600|press B"
go empty empty "press A|sleep 20|shot 30_quick|sleep 34|wait no_room 900|sleep 20|shot 31_no_room|sleep 34|press B|wait main 600|press DOWN|press A|wait rooms 600|sleep 40|shot 32_rooms_empty|sleep 34|press B|wait main 600|press DOWN 4|press A|wait friends 600|sleep 40|shot 33_friends_empty|sleep 34|press B|wait main 600|press UP|press A|wait error 900|sleep 20|shot 34_call_refused|sleep 34|press B|wait main 600|press B"
go refused full "press DOWN 3|press A|wait error 900|sleep 20|shot 40_full|sleep 34|press B|wait main 600|press B"
go toast toast "sleep 30|shot 50_toast|sleep 34|press B|sleep 30|press A|sleep 60|shot 51_joining|sleep 34|sleep 500|shot 52_linking|sleep 34"

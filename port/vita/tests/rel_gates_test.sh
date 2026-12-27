#!/bin/sh
# Host test for port/vita release gates (P1). Needs gcc and python3. Run from anywhere: sh port/vita/tests/rel_gates_test.sh
set -e
H=$(cd "$(dirname "$0")" && pwd); R=$H/../tools/release; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
fail=0
# 1. config allowlist
cat > $T/config.txt <<EOF
disc_root=ux0:data/x
core3=0
MP5_ARM_MHZ=444
MP5_SAFE_START=1
MP5_REQUIRE_OC=0
MP5_AUTOEXIT_FRAMES=5
MP5_TEST_TURNS=2
GXV_DEBUG=1
EOF
for m in release test; do
  d=; [ $m = release ] && d=-DMELEE_VITA_RELEASE=1
  gcc -I$H/../src -DMP5_CONFIG_PATH="\"$T/config.txt\"" $d -o $T/t_$m $H/rel_gates_test.c $H/../src/vita_config.c
  $T/t_$m $T/config.txt $m || fail=1
done
# 2. ELF checker on fake symbol lists
printf 'main\nmp5_boot\nsceKernelExitProcess\n' > $T/clean.txt
python3 -I $R/check_release_elf.py --symbols $T/clean.txt >/dev/null && echo "elf clean: PASS" || { echo "elf clean: FAIL"; fail=1; }
for bad in exit_trace __wrap_abort MP5_TEST_TURNS shot_at_s ux0:data/mp5/input.txt /home/x/y.c; do
  printf 'main\n%s\n' "$bad" > $T/bad.txt
  if python3 -I $R/check_release_elf.py --symbols $T/bad.txt >/dev/null; then echo "elf $bad: FAIL (not caught)"; fail=1; else echo "elf $bad: PASS (caught)"; fi
done
python3 -I $R/check_release_elf.py --symbols $T/bad.txt --allow /home/ >/dev/null && echo "allow: PASS" || { echo "allow: FAIL"; fail=1; }
# 3. sums round trip + one changed byte
mkdir -p $T/pkg/sub; echo hello > $T/pkg/a.txt; echo world > $T/pkg/sub/b.txt
python3 -I $R/make_sums.py $T/pkg >/dev/null
python3 -I $R/check-files.py --directory $T/pkg | grep -q PASS && echo "sums round trip: PASS" || { echo "sums round trip: FAIL"; fail=1; }
printf 'hellp\n' > $T/pkg/a.txt
if python3 -I $R/check-files.py --directory $T/pkg >/dev/null; then echo "sums changed byte: FAIL"; fail=1; else echo "sums changed byte: PASS (detected)"; fi
# 4. vpk check
mkdir -p $T/v/sce_sys/livearea/contents $T/v/docs/licenses; for d in README INSTALL CONTROLS KNOWN-ISSUES THIRD_PARTY_NOTICES; do echo x > $T/v/docs/$d.md; done; for d in GPL-3.0 LGPL-3.0 taiHEN-MIT; do echo x > $T/v/docs/licenses/$d.txt; done; echo x > $T/v/eboot.bin; echo x > $T/v/sce_sys/param.sfo; cp "$H/../livearea/sce_sys/icon0.png" $T/v/sce_sys/; cp "$H/../livearea/sce_sys/livearea/contents/"* $T/v/sce_sys/livearea/contents/
VPK_FILES="['eboot.bin','sce_sys/param.sfo','sce_sys/icon0.png','sce_sys/livearea/contents/bg0.png','sce_sys/livearea/contents/startup.png','sce_sys/livearea/contents/template.xml','docs/README.md','docs/INSTALL.md','docs/CONTROLS.md','docs/KNOWN-ISSUES.md','docs/THIRD_PARTY_NOTICES.md','docs/licenses/GPL-3.0.txt','docs/licenses/LGPL-3.0.txt','docs/licenses/taiHEN-MIT.txt']"
(cd $T/v && python3 -I -c "import zipfile;z=zipfile.ZipFile('$T/ok.vpk','w');[z.write(f) for f in $VPK_FILES]")
python3 -I $R/check_vpk.py $T/ok.vpk --generic-art $H/../livearea/GENERIC_ART.sha256 >/dev/null && echo "vpk ok: PASS" || { echo "vpk ok: FAIL"; fail=1; }
echo y >> $T/v/sce_sys/icon0.png
(cd $T/v && python3 -I -c "import zipfile;z=zipfile.ZipFile('$T/art.vpk','w');[z.write(f) for f in $VPK_FILES]")
if python3 -I $R/check_vpk.py $T/art.vpk --generic-art $H/../livearea/GENERIC_ART.sha256 >/dev/null; then echo "vpk art: FAIL"; fail=1; else echo "vpk non-generic art: PASS (refused)"; fi
printf 'SCE\0fake' > $T/fake_self.bin
if python3 -I $R/check_release_elf.py $T/fake_self.bin >/dev/null || python3 -I $R/check_release_elf.py --symbols $T/fake_self.bin >/dev/null; then echo "self reject: FAIL"; fail=1; else echo "self reject: PASS"; fi
printf '\177ELFclean' > $T/fake_elf
python3 -I $R/check_vpk.py $T/ok.vpk --generic-art $H/../livearea/GENERIC_ART.sha256 --elf $T/fake_elf >/dev/null && echo "vpk --elf: PASS" || { echo "vpk --elf: FAIL"; fail=1; }
cp $T/v/eboot.bin $T/v/bad.gcz
(cd $T/v && python3 -I -c "import zipfile;z=zipfile.ZipFile('$T/bad.vpk','w');[z.write(f) for f in $VPK_FILES+['bad.gcz']]")
if python3 -I $R/check_vpk.py $T/bad.vpk >/dev/null; then echo "vpk .gcz: FAIL"; fail=1; else echo "vpk .gcz: PASS (refused)"; fi
# 5. printf lint
python3 -I $R/check_printf_args.py >/dev/null && echo "printf lint: PASS" || { echo "printf lint: FAIL"; fail=1; }
printf 'x(){printf("%%zu",1);}\n' > $T/p.c
if python3 -I $R/check_printf_args.py $T/p.c >/dev/null; then echo "printf lint catches %%zu: FAIL"; fail=1; else echo "printf lint catches %zu: PASS"; fi
# 6. links in the documents, and the release files made from a made-up tree and VPK
python3 -I $R/check_links.py >/dev/null && echo "document links: PASS" || { echo "document links: FAIL"; fail=1; }
sh $H/release_assets_test.sh || fail=1
[ $fail = 0 ] && echo "ALL PASS" || { echo "SOME FAILED"; exit 1; }

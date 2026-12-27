#!/bin/sh
# usage: run.sh [unfixed]   (host, -m32). Builds two C++ modules sharing template/inline statics and checks that an overlay reload resets them.
set -e
D=$(cd "$(dirname "$0")" && pwd); P=$D/../..; W=${TMPDIR:-/tmp}/modreset.$$; mkdir -p $W; trap 'rm -rf $W' EXIT
for m in A B; do
  g++ -m32 -O2 -fno-threadsafe-statics -fno-gnu-unique -c $D/mod$m.cpp -I$D -o $W/$m.o
  if [ "$1" = unfixed ]; then ld -m elf_i386 -r --force-group-allocation -o $W/$m.pre.o $W/$m.o
  else ld -m elf_i386 -r -d --force-group-allocation -T $P/cmake/modfold.ld -o $W/$m.pre.o $W/$m.o; fi
  objcopy --keep-global-symbol=pm_${m}_entry --rename-section .init_array=pm_${m}_ctors --rename-section .data=pm_${m}_data --rename-section .bss=pm_${m}_bss $W/$m.pre.o $W/$m.fin.o
  python3 -I $P/tools/check_module_sections.py $m $W/$m.fin.o || echo "(build check flags module $m)"
done
g++ -m32 -O2 -c $D/main.cpp -o $W/main.o
g++ -m32 -o $W/t $W/main.o $W/A.fin.o $W/B.fin.o
$W/t

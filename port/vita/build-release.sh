#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Player (release) VPK: build with MP5_PLAYER=ON and run every check on the result.  Publishes nothing.
#   usage: port/vita/build-release.sh -DMP5_VITA_MBEDTLS_DIR=<prefix> [more cmake -D args]      (see docs/BUILDING.md)
#   env:   MP5_NO_ONLINE=1   allow a build without Mbed TLS (not for publishing: every online request fails)
#          MP5_BUILD_DIR     build folder under the tree (default build/vita-player)
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
export VITASDK=${VITASDK:-/usr/local/vitasdk}
export MP5_BUILD_DIR=${MP5_BUILD_DIR:-build/vita-player}
bd=$root/$MP5_BUILD_DIR
case " $* " in
  *MP5_VITA_MBEDTLS_DIR=?*) ;;
  *) [ "${MP5_NO_ONLINE:-0}" = 1 ] || { echo "build-release.sh: pass -DMP5_VITA_MBEDTLS_DIR=<prefix> (online play needs it), or set MP5_NO_ONLINE=1" >&2; exit 2; } ;;
esac
"$here/build-vita.sh" -DMP5_PLAYER=ON "$@"
t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
"$VITASDK/bin/arm-vita-eabi-strip" -o "$t/mp5_vita" "$bd/mp5_vita"
python3 "$here/shaderpack/packstamp.py" check                 # the pack belongs to this shader generator and these switches
python3 "$root/port/tools/release/check_gxp_pack.py"        # compiled shaders against the GXM back end (seconds; before the long checks)
python3 "$here/tools/release/check_printf_args.py"
python3 "$here/tools/release/check_release_elf.py" "$t/mp5_vita"
python3 "$here/tools/release/check_vpk.py" "$bd/mp5.vpk" --generic-art "$here/livearea/GENERIC_ART.sha256" --elf "$t/mp5_vita"
echo "build-release.sh: all checks passed: $bd/mp5.vpk"
python3 -c 'import hashlib,sys;print(hashlib.sha256(open(sys.argv[1],"rb").read()).hexdigest()+"  mp5.vpk")' "$bd/mp5.vpk"

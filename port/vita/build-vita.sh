#!/usr/bin/env bash
# Configure + build the Vita VPK.  Usage: port/vita/build-vita.sh [extra cmake -D args...]   (env: MP5_SKIP_SOURCES, MP5_LINK_MODULES)
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
# PGO needs the same source paths in every build: GCC's identifier of a static function includes the source file's path, so a profile captured from
# /a/tree loses every static function (all of the renderer's inner loops) when built from /b/tree. Every build therefore goes through one fixed
# path, a symlink to this tree (MP5_CANON; "-" = build in place). One build at a time may hold it.
canon=${MP5_CANON:-/tmp/mp5-port}
if [ "$canon" != - ] && [ "$canon" != "$root" ]; then
  if command -v flock >/dev/null; then exec 8>"$canon.lock"; flock 8   # (macOS has no flock: one build at a time there)
  fi
  if [ -e "$canon" ] && [ ! -L "$canon" ]; then
    [ "$canon" -ef "$root" ] || { echo "build-vita.sh: $canon is a folder that is not this tree; set MP5_CANON" >&2; exit 2; }
  else
    ln -sfn "$root" "$canon"
  fi
  root=$canon; here=$canon/port/vita; cd "$root"
fi
bd=$root/${MP5_BUILD_DIR:-build/vita}   # MP5_BUILD_DIR=build/vita-player for the player release
export VITASDK=${VITASDK:-/usr/local/vitasdk}; export PATH=$VITASDK/bin:$PATH
[ -x "$VITASDK/bin/arm-vita-eabi-gcc" ] || { echo "build-vita.sh: vitasdk not found at $VITASDK (install it: https://github.com/vitasdk/autobuilds/releases, latest linux release, unpack to /usr/local/vitasdk; then vdpm packages, see README)" >&2; exit 2; }
heavy=${MP5_HEAVY:-/build/mptools/heavy.sh}   # optional wrapper for heavy commands (a shared build machine's lock)
[ -x "$heavy" ] || heavy=env                        # anywhere else: run the command directly
# libvitaGL.a is only linked by the fallback build (-DMP5_VITA_BACKEND=vitagl); the default GXM renderer does not need it
case " $* " in *MP5_VITA_BACKEND=vitagl*)
  [ -f "$here/../third_party/vitagl/out/lib/libvitaGL.a" ] || "$heavy" "$here/../third_party/vitagl/build-vitagl-mp5.sh" ;;
esac
args=(-DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake -DCMAKE_BUILD_TYPE=${BUILD_TYPE:-RelWithDebInfo})
[ -n "${MP5_SKIP_SOURCES:-}" ] && args+=("-DMP5_SKIP_SOURCES=$MP5_SKIP_SOURCES")
[ -n "${MP5_LINK_MODULES+x}" ] && args+=("-DMP5_LINK_MODULES=$MP5_LINK_MODULES")
if [ -f "$bd/CMakeCache.txt" ] && ! grep -qF "CMAKE_HOME_DIRECTORY:INTERNAL=$here" "$bd/CMakeCache.txt"; then
  echo "build-vita.sh: $bd was configured through another path: removing it" >&2; rm -rf "$bd"
fi
"$heavy" cmake -S "$here" -B "$bd" -G Ninja "${args[@]}" "$@"
"$heavy" ninja -C "$bd" -j${NINJA_JOBS:-2} ${NINJA_TARGET:-mp5.vpk}
# a weak stub must never hide a real feature (see tools/release/check_weak_shadow.sh)
[ -f "$bd/mp5_vita" ] && "$here/tools/release/check_weak_shadow.sh" "$bd"

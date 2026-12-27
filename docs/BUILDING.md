# Building the Vita VPK

Linux or macOS with [VitaSDK](https://vitasdk.org/) in `/usr/local/vitasdk` (or `VITASDK=`), CMake 3.20 or newer, Ninja, Python 3 and git.
The vitaShaRK, SceShaccCgExt and taiHEN libraries the build links are included in `port/third_party/vitagl/libs/`. No game data is needed to build.

## 1. Mbed TLS (needed for online play)

Without it the game builds, but every online request fails. Use the version pinned in `port/net/vendor/vlink/deps/lock.json`:

    git clone https://github.com/Mbed-TLS/mbedtls.git /tmp/mbedtls
    git -C /tmp/mbedtls checkout 82e69999f91126589a28b70dd75b69fbcabe2711
    git -C /tmp/mbedtls submodule update --init
    make -f port/net/vendor/vlink/deps/Makefile.mbedtls -j2 TARGET=vita VITASDK=/usr/local/vitasdk SRC=/tmp/mbedtls OUT=$PWD/build/mbedtls-vita

## 2. Release build

    port/vita/build-release.sh -DMP5_VITA_MBEDTLS_DIR=$PWD/build/mbedtls-vita

This builds `build/vita-player/mp5.vpk` with `-DMP5_PLAYER=ON` (no test switches, no build paths) and runs the release checks on it.
`MP5_NO_ONLINE=1` builds without Mbed TLS, for a build that is not going to be published.

## 3. Release files

From a clean clone, with the VPK built from that same commit:

    port/vita/tools/release/make_release_assets.sh . build/vita-player/mp5.vpk ../release-1.0

This checks the VPK and writes `Mario-Party-5-Vita.vpk`, `Mario-Party-5-Vita-install.zip`, `cboc-release.json` and `SHA256SUMS`. The VPK is never committed.

## 4. Required before publishing: the pictures

No release goes out without pictures from a real Vita. Run a development build of the same commit on the console with `shot_at_s=...` in
`ux0:data/mp5/config.txt` (title, menus, every board, the measured minigames), copy `shots/` and the log into one folder, and run

    python3 port/tools/release/check_pictures.py <that folder>

It must pass: it fails on a black or one-colour shot, a missing shot, or a shader that reports it will draw black. Then look at the pictures.
The speed and anti-aliasing figures in the documents must come from the same runs; the release checks refuse the documents while a
measurement placeholder is left in them. See `port/tools/release/README.md`.

## Development build

    port/vita/build-vita.sh                 # build/vita/mp5.vpk, test switches enabled

The host test build (no Vita needed) is described in `port/README.md`.

## Checks

    sh port/vita/tests/rel_gates_test.sh                    # release gates and release files, on made-up packages
    python3 port/vita/tools/release/check_links.py          # links in the documents, and the documents packed into the VPK

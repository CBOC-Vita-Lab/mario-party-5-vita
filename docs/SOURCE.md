# Source Record

Versions are plain numbers. Version 1.0 has `APP_VER` `01.00`, is tagged `v1.0`, and has the release ID `mario-party-5-v1.0`.

## Version 1.0

| Item | Value |
|---|---|
| Package | `Mario-Party-5-Vita.vpk` |
| Title ID | `MP5V00001` |
| Source | This repository at the tag `v1.0`. The same tree is in the install ZIP, in `source/` |
| Checksums | `SHA256SUMS` and `cboc-release.json` on the release page: the VPK, and its `eboot.bin` as `runtimeSha256` |
| Player build | `port/vita/build-release.sh` (`MP5_PLAYER=ON`), see [BUILDING.md](BUILDING.md) |
| Decompilation | [mariopartyrd/marioparty5](https://github.com/mariopartyrd/marioparty5), from commit `721f6ce7d0faf2f70f75e744665b060d184442dd`, with further matching work and the port changes on top |
| Mbed TLS | 3.6.8, commit `82e69999f91126589a28b70dd75b69fbcabe2711` |

The first release, so there is no earlier version to update from.

The checksums are not in this file because the package is built from the commit that contains it.
The start of `ux0:data/mp5/log.txt` has a `build` line with the commit the VPK was built from.

## What Is In The Source

- `src/`, `include/`, `config/`: the decompiled game.
- `port/`: everything the port adds (see [TECHNICAL.md](TECHNICAL.md#source-layout)).
- `licenses/`: licence texts. [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) says what each one covers.

No game data, Sony modules or keys are included. `LICENSE` (CC0) is the decompilation project's own file; the port's code is GPL-3.0-or-later, as its file headers say.

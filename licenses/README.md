# Licence texts shipped with Mario Party 5 for PS Vita

Keep this folder with the VPK, the sources and any redistribution. `../THIRD_PARTY_NOTICES.md` says what each piece is, where it came from and why it is here.

| File | Covers |
|---|---|
| `GPL-3.0.txt` | The port's own code and the code taken from Melee HD, Galaxy and Strikers (files marked `SPDX-License-Identifier: GPL-3.0-or-later`), and libSceShaccCgExt (GPL-3.0). |
| `LGPL-3.0.txt` | vitaShaRK (linked) and the vitaGL-derived shader translator in `port/gxm/shaderc` (compiled in). `libvitaGL.a` itself is not linked in the shipped GXM build. |
| `LGPL-2.1.txt` | VitaSDK's `libpthread` (pthread-embedded). |
| `newlib-COPYING.txt`, `newlib-libgloss-COPYING.txt` | newlib and libgloss, VitaSDK's C library (many permissive notices). |
| `GCC-runtime-exception.txt` | `libstdc++` and `libgcc` (GPL-3.0 with this exception; the GPL text is above). |
| `Apache-2.0.txt` | Mbed TLS 3.6.8 (used under Apache-2.0). |
| `monocypher-LICENCE.md` | Monocypher 4.0.3 (BSD-2-Clause or CC0-1.0). |
| `libco-ISC.txt` | libco (ISC). |
| `musyx-CC0-1.0.txt` | AxioDL musyx (CC0 1.0). |
| `xxHash-BSD-2-Clause.txt` | xxHash (BSD-2-Clause). |
| `vgx-Unlicense.txt` | The vgx renderer front end (Unlicense). |
| `math-neon-MIT.txt` | math-neon (MIT); only the fallback vitaGL build links it. |
| `taiHEN-MIT.txt` | taiHEN import stubs (MIT), linked. |
| `DejaVu-Bitstream-Vera.txt` | DejaVu Sans Mono, the boot and error screen text. |
| `zstd-LICENSE.txt`, `lzma-sdk-PUBLIC-DOMAIN.txt`, `bzip2-LICENSE.txt` | The disc image readers (Zstandard, LZMA SDK, bzip2). |

Not here: kubridge has no licence upstream; it is neither linked nor shipped. The decompiled game code and the GameCube SDK decompilation carry no licence from Nintendo or Hudson; the CC0 file at the top of the decompilation tree does not give any rights in the game itself.

# Notices for the disc image readers

The Mario Party 5 Vita port reads the player's own disc dump directly on the Vita (ISO, GCM, NKit ISO, CISO, GCZ, WIA, RVZ). Four pieces of other people's work are involved. The sources are in `port/third_party/discfmt/`.

| Component | Version / source | Licence | Used for | Licence file |
|---|---|---|---|---|
| **Zstandard** (decompression half only: `lib/common`, `lib/decompress`, `zstd.h`, `zstd_errors.h`; no assembly, no legacy formats) | v1.5.6, https://github.com/facebook/zstd | BSD-3-Clause (Zstandard is dual licensed BSD / GPLv2; the BSD licence is used) | RVZ groups (Dolphin's default) | `zstd-LICENSE.txt` |
| **LZMA SDK** (`LzmaDec`, `Lzma2Dec` and their headers) | Igor Pavlov, 7-Zip.org; the copy at https://github.com/jljusten/LZMA-SDK (files dated 2017-2018) | Public domain (every file header says "Igor Pavlov : Public domain") | WIA / RVZ files compressed with LZMA or LZMA2 | `lzma-sdk-PUBLIC-DOMAIN.txt` |
| **bzip2 / libbzip2** (the libarchive copy of 1.1.0; `bz_version.h` is the one generated line the original build writes) | Julian Seward, https://github.com/libarchive/bzip2 | bzip2 licence (BSD-like) | WIA / RVZ files compressed with bzip2 | `bzip2-LICENSE.txt` |
| **WIA / RVZ file format description** | Dolphin Emulator project, `docs/WiaAndRvz.md`; the format was designed by Wiimm (wit) and extended by Dolphin | Dolphin is GPL-2.0-or-later. **No Dolphin source code is used**: the reader in `port/vita/src/disc/mp5_dimg.c` is written from the written description only. | structure of RVZ / WIA, the RVZ packing and its padding generator | (none: a description, not code) |

CISO and GCZ are read from their published layouts (written for this port; the deflate reader in `mp5_inflate.c` is our own). Nothing of the game itself is included in the port or in these tests.

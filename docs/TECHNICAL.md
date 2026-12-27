# Technical Notes

For developers and testers. Player guides are at the top of the repository; nothing here is needed to play.

## Overview

A native port of the USA GameCube disc (`GP5E01`), built from the community decompilation. The game's C and C++ code is compiled for the Vita's ARM CPU; there is no PowerPC emulation or recompilation.

| Piece | How |
|---|---|
| Graphics | The game's GX command stream is decoded by a front end (`port/gx/vgx`) and drawn by a `sceGxm` back end (`port/gxm`) at 960×544 with 2x MSAA (4x in a scene that measures clearly light, stepping down in one that measures too heavy) |
| Shaders | GX TEV states become generated shaders. A precompiled pack ships in the VPK (`app0:shaders/mp5_gxp.pack`). Others are compiled on the console through `libshacccg.suprx` on a background thread and cached in `shader_cache.gxc`. Until one is ready, a stand-in is used or the draw is left out |
| Sound | MusyX mixing at 32 kHz, resampled to 48 kHz or sent as it is, through `SceAudio` |
| Movies | An own THP decoder (`port/thp`) |
| Disc | `port/vita/src/disc`: ISO, GCM, NKit ISO, CISO, GCZ, WIA and RVZ (zstd, LZMA, LZMA2, bzip2) are read directly, with a block cache and a reader thread |
| Pacing | One logic step per 60 Hz refresh. A late game still runs the whole step but leaves its picture undrawn (`port/include/port/skip_draw.h`). Everything that changes game state runs either way |
| Fast computer turns | Two logic steps in one refresh, the second one undrawn (`port/include/port/play_options.h`). The game takes the same steps as at normal speed. A step that overruns its refresh gets no second one. Board events run at normal speed as long as a person plays (`MBComTurnCheck`; test: `port/tests/fast_events_test.sh`) |
| Network | Delay-based lockstep with state checksums (`port/net`) |

Title ID `MP5V00001`, `APP_VER` `01.00`. The app needs unsafe homebrew because of the shader compiler and the clock profile.

## Threads And Cores

| Core | Main users |
|---|---|
| 0 | Game thread |
| 1 | GXM back end |
| 2 | GX front end, audio mixer, disc reader |
| 3 (system core, only with CapUnlocker) | Vertex decoding and draw finishing, skinning, audio output, movie decoding |

A probe checks at launch that the fourth core can be used. Without it, its work goes to cores 1 and 2. The table is in `port/vita/src/vita_cores.cpp`.

## Clocks

The game asks for CPU 500 MHz, GPU 222, bus 222 and crossbar 166. With PSVshellPlus it writes `ur0:data/PSVshell/profiles/MP5V00001` and restarts itself once so that the profile takes effect. **Clock Speed = System** stops this, but does not delete an existing profile.

## Files In `ux0:data/mp5/`

| File | Contents |
|---|---|
| `config.ini` | Settings. Only values that differ from the default; removed when everything is default |
| `config.txt` | Optional overrides, written by hand (below) |
| `log.txt`, `log.txt.prev` | Log of this run and the one before, up to 128 KiB. Holds the `build`, `psvshell:`, `clocks:` and `core3:` lines |
| `log.txt.crash`, `log.txt.freeze` | Log kept after a failed start or a freeze |
| `save/slotA/MARIPA5.gci` | The memory card file, with `.bak` (previous save) and `.bad` (a damaged one that was set aside) |
| `shader_cache.gxc` | Shaders compiled on this console |
| `reports/` | Saved problem reports, `q0.rep` to `q7.rep` |
| `online/online.dat` | Online account token |
| `launch_guard.txt` | Tracks failed starts for Safe Start |

## Config Switches

### `config.txt` in a release build

One `key=value` per line. A release build reads these keys only and ignores all others:

| Key | Purpose |
|---|---|
| `disc_iso=<file>`, `disc_root=<folder>` | Use this disc image or extracted folder |
| `core3=0` | Don't use the fourth core |
| `MP5_ARM_MHZ=<n>` | CPU clock to ask for and to expect in the start-up check (default `500`) |
| `MP5_REQUIRE_OC=0` | Skip the start-up warning about clocks and the fourth core |
| `MP5_SAFE_START=1` or `0` | Force Safe Start on or off |
| `MP5_BOOT_SLOW_S`, `MP5_BOOT_STUCK_S` | Seconds before the loading screen shows its "slow" (45) and "stuck" (240) hints |
| `MP5_KEEP_AWAKE=1` | Keep the console awake during long waits |
| `lang` | Reserved |

### `config.ini` keys

| Setting | Key | Values (default first) |
|---|---|---|
| Control Layout | `control_layout` | `standard`, `nintendo`, `custom` (with `bind_a` to `bind_start`) |
| Stick Sensitivity | `stick_sensitivity` | 1–10 (5): 60% to 150% |
| Stick Deadzone | `deadzone` | 1–10 (3): 6% to 24%, default 10% |
| Vibration, D-pad Moves | `vibration`, `dpad_moves` | `on`, `off` |
| Rear Touch | `rear_touch` | `off`, `z`, `lr` |
| Touch Controls | `touch_shortcuts` | `on`, `off` (menu taps, and corner zones of 16% × 14%) |
| Extra Controllers | `extra_pads` | `auto`, `mirror`, `own` |
| Performance Overlay | `performance_overlay` | `off`, `fps`, `detailed` |
| Ping Display | `ping_display` | `off`, `on` |
| Volumes | `music_volume`, `sfx_volume` | 1–10 (10) |
| Audio Output | `audio_output` | `48k`, `32k` (falls back to 48 kHz if refused) |
| Aspect Ratio | `aspect` | `auto` (16:9), `4_3` |
| HUD | `hud_position` | `edges`, `centred` |
| Movies | `movie_mode` | `fill` (about 12% cropped), `fit` |
| Screen Zoom | `zoom` | `100%`, `105%`, `110%`, `115%`, `120%`, `95%` |
| 4:3 Pictures | `screen_size` | `fit`, `full` |
| Performance Mode | `performance_mode` | `auto`, `steady` |
| Clock Speed | `clock_profile` | `fast`, `system` |
| Fourth Core | `fourth_core` | `on`, `off` |
| Speed Check at Start | `speed_check` | `on`, `off` |
| Anti-Aliasing | `anti_aliasing` | `2x`, `off` |
| Auto-60 MSAA | `autoq` | `on`, `off` |
| Online Name | `player_name` | 2–10 characters |
| Connection | `connection` | `auto`, `relay` |
| Input Delay | `input_delay` | `auto`, `1`–`4` |
| Unlock Everything | `unlock_everything` | `off`, `on` |
| Computer Turns | `computer_turns` | `normal`, `fast` |
| Party Setup | `party_setup` | `standard`, `last`. With `last`, `last_party` holds 17 numbers: type, board, turns, pack, bonus stars, then four characters, computer levels and handicaps |
| Screen Shake | `screen_shake` | `on`, `off` |

### Development builds

A development build reads any key from `config.txt`, and passes `MP5_*`, `MELEE_*` and `GXV_*` keys on as environment variables. Useful ones for comparing behaviour:

| Key (default) | Purpose |
|---|---|
| `MP5_SKIP_DRAW` (1) | 0 draws every step |
| `MP5_FAST_TURNS` (-1) | 0 or 1 wins over Settings > Computer Turns |
| `MP5_PAD_LATCH` (1) | 0 turns off the latch that keeps very short button presses |
| `MP5_AUDIO_THREAD` (1) | 0 mixes sound on the game's own schedule |
| `MP5_AUDIO_GRAIN` (256), `MP5_AUDIO_RING_MS` (45) | Audio output block size and buffer |
| `MP5_DVD_NET_SYNC` (1) | Same-step disc completion in network sessions |
| `MP5_PSVSHELL` (1) | 0 leaves PSVshellPlus alone |
| `MP5_PACE` (1) | 0 turns the frame clock off |
| `MP5_MISS_LOG` (1) | Writes the shaders that the pack lacks to `shader_miss.log` |

`port/config/tests/audit_settings_keys.py` lists every key that the code reads.

## Safe Start And The Freeze Button

- **Safe Start** (L + R at launch, or automatic after a launch that failed before 300 frames) turns off the fourth core, the captured title art and the faster clocks for one launch. After three failed launches in a row, it goes back to a normal start.
- **Freeze button** (L + R + Select for 3 seconds, from 5 seconds after launch) saves `log.txt.freeze` and asks whether to close the game. If the display thread itself has stopped, the question can't be drawn, but the log is still written.

## Network

- **Lockstep:** every console runs the whole game and exchanges button inputs, plus state checksums. The computer players run the same way on every console.
- **Drops:** a waiting banner appears after 0.5 s, "connection lost" after 1.5 s, and a Leave option after 3 s. After a 20 s timeout the remaining consoles agree on a frame and give the seat to the computer. The next player takes over from a host that drops.
- **Resync and rejoin:** if checksums differ, or a dropped console asks to come back, the acting host's board data is exchanged at the next turn boundary. This only exists on boards. A failed exchange can end the party.
- **Same Wi-Fi:** UDP port 24505. **Nearby:** ad hoc group `MP5VITA1`.
- **Encryption between consoles:** X25519 and XChaCha20-Poly1305. A room passcode is mixed into the key.
- **Online:** HTTPS (Mbed TLS) to `https://mp5.psvita.dev`, a Cloudflare Worker with a Durable Object. Direct connections use UPnP, NAT-PMP, STUN and hole punching, with a TURN relay as fallback. Sign-up uses a short proof of work, and the server stores a SHA-256 of the account token.
- **Reports from Settings** are only queued on the memory card unless the build sets `MP5_REPORT_ONLINE_LIVE=1`. The default is 0.

## Source Layout

| Folder | Contents |
|---|---|
| `src/`, `include/`, `config/` | The decompiled game. Port changes are behind `TARGET_PC`, `TARGET_VITA` or `BYTESWAPPING` |
| `port/runtime`, `port/sdk` | OS, memory, disc, pad and video services that the game calls |
| `port/gx`, `port/gxm` | GX front end and `sceGxm` back end |
| `port/audio`, `port/thp` | Sound and movies |
| `port/net` | Lockstep engine, transports, multiplayer screens |
| `port/config` | Settings and reworded messages |
| `port/vita` | Platform layer, start-up screens, shader pack, LiveArea, release tools |
| `port/host`, `port/tests` | PC test build and tests (see `port/README.md`) |

## Version 1.0 Changes

The first release. The engineering list:

- The game code builds natively for ARM, with byte-swapped asset loading and coroutine processes.
- `sceGxm` renderer with 2x MSAA, 4x where a scene is light enough, stepping down while the GPU is overloaded.
- Undrawn steps for scenes that miss a refresh.
- Precompiled shader pack, background compiles and an on-card shader cache.
- 16:9 in every scene, with HUD placement, movie scaling and zoom.
- 75 reworded messages, PlayStation button glyphs, and Vita textures for the controller, console and memory card models. The Dolby Pro Logic II logo is skipped.
- Direct reading of seven disc image formats, and conversion to a plain ISO on the console.
- Stick range limited to the GameCube's circle; short button presses are kept until the game reads them.
- Atomic saves with a backup.
- Computer players' turns at up to twice the speed, party setup from the last choices, camera shake switch, Restart and Quit for Free Play.
- Lockstep multiplayer over Same Wi-Fi, ad hoc and the internet, with host migration, resync and rejoin.
- Start-up checks, Safe Start, a freeze button and local problem reports.

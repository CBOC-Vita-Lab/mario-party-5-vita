# Mario Party 5 native port: build and run (host)

Host test build = x86 32-bit (`-m32`, needs gcc-multilib), null GX back end, silent-capable audio (WAV dump), scripted pad, virtual 60 Hz clock.

    cmake -S port -B build/host32 -G Ninja -DMP5_GX_BACKEND=null
    ninja -C build/host32 mp5_host32            # first build ~10 min (vgx), then incremental
    MP5_DISC=/path/to/mp5-disc build/host32/mp5_host32 --frames 3000 --verbose --pad-script pad.txt > run.log 2>&1

The disc is an extracted GP5E01 folder (`files/`, `sys/`). Options: `--disc DIR --frames N (0 = until quit) --pad-script F --verbose --realtime`.
Env: `MP5_DISC`, `MP5_VERBOSE=1`, `MP5_CLOCK=real`, `MP5_MEM1_MB` (48; GX addresses 64 MiB in all), `MP5_AUDIO_DUMP=out.wav` (write the mixed audio).
`--verbose` prints the game's OSReport log (very chatty: heap dumps; filter with `grep -v '^f[0-9a-f]\{7\} \|^MCB\|^==='`).

Pad script: lines `frame hexbuttons [stickx sticky]`; the state holds from that retrace on. Buttons: A 0100, B 0200, X 0400, Y 0800, START 1000,
Z 0010, R 0020, L 0040, D-pad L/R/D/U 0001/0002/0004/0008. Example that reaches boot -> file select -> mode select -> party mode in ~2500 frames:
a press (`1100`, 4 frames) then release (`0000`) every 40 frames starting at frame 300.

Layout: `port/CMakeLists.txt` (targets mp5_game, mp5_audio (P3-B: msm + AxioDL musyx + mixer, `cmake/audio.cmake`), mp5_runtime, mp5_sdk, gx/, modules),
`runtime/` (OS, heaps, DVD, ARAM/ARQ, VI/PAD, GX glue, misc stubs), `host/host_main.c` (CLI, frame hooks), `cmake/modules.cmake` (RELs linked statically).
`cmake/vita.cmake` belongs to the Vita driver (`port/vita/build-vita.sh`), not included by the host build.
Notes: the host has no interrupts, so DVD/ARQ completion callbacks are delivered once per frame and also when the game polls
(`DVDGetCommandBlockStatus`, `DVDGetDriveStatus`, `HuARDMACheck`). Movies (THP) are skipped (`HuTHP*` report done) until a decoder is ported.

# Release tools

## check_pictures.py (REQUIRED for every release)

A build can draw a black picture on real hardware while every other check passes (it happened before 1.0). So:

1. On the console, a test build of the release commit, `ux0:data/mp5/config.txt`:
   `shot_at_s=22,32,40,48` (up to 16 times, seconds after the first game frame) and, to have the log say it too, `MP5_PIC_CHECK=5`.
2. Cover the title, the menus, every board and the minigames that the documents speak of. One folder per release: `run.log` with `run-shot-N.ppm.gz` or
   `.png` (or `run/shot-N.*`).
3. `python3 port/tools/release/check_pictures.py <folder>` must pass. `--allow-black <file>` only for a fade or loading screen you looked at.
4. Look at the pictures next to the reference renderer. The script proves they are not empty, not that they are right.

`[gxm-perf]` lines of the same logs are the only source for speed figures in the documents (the release checks refuse a measurement placeholder).

## make_source_package.sh

The corresponding-source archive of a release.

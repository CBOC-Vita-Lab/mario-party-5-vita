# MP5 shader pack: harvest, key list, console compile

What Melee and Galaxy did (read from `/build/port-src/melee-hd-new/platforms/vita-hd/src/hd_shaderpack.h` and `vgx_shaderpack_hd.cpp`; their `tools/shaderpack` and
`docs/SHADERPACK.md` are not in that tree): the host plays the game on the GL back end with `GXV_SHADER_DUMP=<file>` and writes every shader text; the console, which is the only
place with libshacccg, compiles the merged list into the pack. MP5 does the same, with the GXM back end's own pack format (`port/gxm/gxm_shader.cpp`).
**There is no PC shacccg here**: the pack is compiled on the Vita.

## The pack / cache ABI (a mismatch rejects the whole file and logs it)
Header of `shader_cache.gxc` and `mp5_gxp.pack`: `'MP5G'`, cache version, entry count, **abi word** = hash of `translator=<kTranslatorVersion> gen=<kShaderGenVersion> cache=<kCacheVersion>
opt/fastmath/vertex-prec/fragment-prec/fastint` (the compiler options, `kCompilerOpts` in gxm_shader.cpp). The log prints `[gxm] shader abi ...` once and `... REJECTED as a whole ...`
for a stale file. A stale pack in the VPK is ignored (shaders compile on the console, the miss log shows it); a stale card cache is started again.
Bump `kTranslatorVersion` (gxm_shader.cpp) when `port/gxm/shaderc/` or the semantic table changes; `kShaderGenVersion` (vgx_shadergen.h) and `kCacheVersion` (gxm_internal.h) are the other two.
The key list has its own stamp: the vgx **profile word** (all `GXV_*` text switches + generator version). The console refuses a `keys.dump` made under another word (`-3`).

## Miss file (test builds)
`ux0:data/mp5/shader_miss.log` (config.txt `MP5_MISS_LOG=0` turns it off; absent in `MELEE_VITA_RELEASE` builds): one line per shader the pack lacked, first time only:
`<gxm hash> V|F id=<vgx id> scene=<overlay> frame=<n> via=card-cache|compile`. Also `[gxm] pack-miss ...` in log.txt. Feed it back: harvest that scene again on the host (tour.sh), re-run mkkeys.

## Steps
**The whole host side is one command** (steps 1-4 below are what it does; about 120 tours of a few seconds each):

    HEAVY=<job lock, if any> port/vita/shaderpack/harvest.sh -o DIR <console shader_cache.gxc ...> <console log.txt ...>

It writes `keys.dump` / `keys.txt` here and `DIR/mp5_gxp.pack` (checked-in pack + card caches). Then step 5 on the console, copy the console's pack here, and
`packstamp.py write`. `packstamp.py check` (run by the CMake configure step, and by build-release.sh as a gate) says when `mp5_gxp.stamp` no longer matches the
generator or the console's switches. The pack is keyed by shader text: other game code changes leave its entries valid and can only add misses.

1. **Freeze the generator and its switches** first. tour.sh reads the console's switches from `kGxmShaderCuts2`, `kGxmShaderCuts` (vgx_host_vita_mp5.cpp) and `kGxm`
   (gx_glue.cpp); switches set in the console's `config.txt` go in `HARVEST_ENV`. `[gxm] shader list ... REFUSED` on the console means they differ.
2. **Host tours** (null back end, no GL): `tour.sh` over every line of `tours/tours.list`; a finished tour has its marker in `DIR/tour/done`. A route that fails or
   crashes still keeps the texts it reached: see `DIR/tour/summary.tsv`.
3. **Key list**: `mkkeys.py` merges the dumps, `skinkeys.py` adds the other bone counts of each skinned vertex shader.
4. **Check**: `packcheck.py keys.dump mp5_gxp.pack log.txt ...` must show that the list makes most of what the console asked for; few means the host's texts differ
   from the console's and the list must not be used. `mkshaders.sh` checks that the translator accepts every text.
5. **Console, one go** (test VPK; run on Vita): copy `keys.dump` to `ux0:data/mp5/shaderpack/keys.dump` (or ship it as `app0:shaderpack/keys.dump`), put `MP5_HARVEST_COMPILE=1` in `ux0:data/mp5/config.txt`, start the app.
   It compiles every text with libshacccg (a few minutes, count on the loading screen, `[harvest] n / total` in log.txt), writes `ux0:data/mp5/shaderpack/mp5_gxp.pack` and quits.
   One shader at a time, each flushed to `shader_cache.gxc` as soon as it is built: start the app again after a crash or power loss and it goes on; the text it died in is
   written to `keys.dump.bad` and skipped. The last line is `[harvest] done: N texts, ... failed, ... skipped`.
   Copy the pack off, `mkpack.py list` it, put it in the VPK as `shaders/mp5_gxp.pack`, remove `MP5_HARVEST_COMPILE`.
6. **Prove it with an empty card cache**: delete `shader_cache.gxc`, play the tours' routes by hand or with the pad scripts on the console, and check `shader_miss.log` is empty (every line is a gap: harvest that scene, repeat from 3).
   A warm card cache hides gaps: the miss log lists them anyway (`via=card-cache`).

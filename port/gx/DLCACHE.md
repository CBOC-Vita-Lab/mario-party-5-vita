# Display-list caches in the MP5 GX path (E1)

Two independent mechanisms, one shared input: the write notification (`gxglue_notify_write(p, n)`, called by `DC*Range`, DVD/ARAM completion,
`HuDecodeData`, `HuMemMemoryFree` via `host_gx_notify_free`). It reaches both:

1. `__PortGXShDlWrite(p, n)` (sdk-gx/port/gx_fifo_gc.c): game thread, the register shadow's "state-free lists" table.
2. `vgx::hle::NotifyGuestWrite(p, n)` (vgx_guestmem.cpp): per-page write-generation counters that the decoded-vertex cache reads.

## Decoded-vertex cache (vgx_dlcache.cpp, owner of the key scheme; E1 does not change it)
- Key: list address + vertex descriptor + vertex format (VAT) + array bindings (address/stride/size/endianness).
- Valid while the write generations under the list bytes AND under every array range the decode read are unchanged; otherwise the content hash
  decides (rehash). Lists that keep changing go to a bypass map for a while (dlBypass).
- With `hash_always=0` (P6) this is active. Board steady state (Toy Dream): ~667 hits, 0 builds, ~35 rehash, ~163 bypassed calls per frame.
  Bypassed/rehashed lists are the CPU-skinned meshes: their arrays are rewritten every frame (EnvelopeExec ... DCStoreRangeNoSync), so their
  decode cannot be cached by design. Cutting that needs GPU skinning (see research/mp5-engine-60fps.md 2.2 item 1e), not a cache change.

## State-free list table (gx_fifo_gc.c, E1 rewrite)
- Purpose: a list the front end proved to write no register may be called without the shadow forgetting everything (`__PortGXShListCall`).
- Key: one 64-bit word per slot = list address (47 bits) | size (17 bits, lists over 131071 bytes are never marked); 2048 slots, two ways.
- `port_gx_sh_dl_free(list, n, gen)`: front-end thread marks; counts the 256-byte chunks the list occupies in a hashed counting filter (32768 x u16) BEFORE
  publishing the slot, then re-checks `sDlGen` (a write that raced is undone).
- `__PortGXShDlWrite`: O(1): bump `sDlGen`; outside the marked bounding range return; otherwise look up the chunks of the write in the filter and scan the
  2048 slots only if one is counted (false positives only cost a scan). Writes over more than 1 MiB scan directly.
- If P6 changes the notify protocol keep: every write must reach `__PortGXShDlWrite` AND `NotifyGuestWrite` with the same (p, n).

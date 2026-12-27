# Direct-GXM back end for vgx (P4)

Status of this document: design plus what is implemented in `port/gxm/`. Everything marked **[unverified]** has been written from the SDK headers and from reading vitaGL, and has not run on
a Vita or in Vita3K yet.

## 1. Decision

MP5 draws through vgx. vgx's front end turns the GX command stream into a `CmdBuf` per picture (`vgx_cmd.h`), and a back end executes it. Melee HD's
back end (`vgx_backend_gl.cpp`, 37 k lines) executes it through vitaGL, and Melee's own measurements put that path at 31.8 ms per frame (a frame-rate
limit). The question was whether a back end that talks to sceGxm directly is worth building. It is, for MP5, for three reasons:

1. **Per-draw cost.** Through vitaGL every vgx draw goes through GL entry points that validate and translate state: up to 14 `glVertexAttribPointer`
   calls, a hash of the attribute set to find the patched vertex program, a blend-key comparison to find the patched fragment program, `glUniform*`
   calls that look uniforms up by location, `glActiveTexture`/`glBindTexture` state, and a state-validation pass in `glDrawElements`. Melee's partial
   direct path (`GXV_GXM_DIRECT`, see 3) removes only the attribute part. vgx already knows everything a draw needs (shader ids, layout mask, blend
   key, offsets of each uniform block), so the direct back end resolves each of those once, into a table, and a draw is: set programs if changed,
   copy changed uniform blocks, bind textures if changed, `sceGxmDraw`.
2. **Control over scenes and memory.** vitaGL owns scene splitting, render targets, its garbage collector and its memory allocator. EFB copies (MP5 uses
   them for fades, mini-game effects, board transitions) are exactly where a GL layer costs the most, because it cannot know the copy is coming.
   A direct back end looks ahead in the `CmdBuf` (it is complete before execution) and chooses depth store/load per scene.
3. **No GL object model for things GX does not have.** MP5 needs 8 texture units, one fixed vertex layout family and generated shaders. None of GL's
   program/shader/uniform bookkeeping is useful to it.

Not a reason: GPU time. The SGX543 does the same work either way. If MP5 turns out GPU-bound (fill rate of the TEV shaders at 960x544 with MSAA 2x) this
back end will not change that; section 12 lists what to measure first. The vitaGL back end stays linked as a fallback (`MP5_GX_BACKEND=vitagl`).

## 2. What vgx's back end interface needs

The seam is `vgx::backend::` in `vgx_cmd.h` (declared there; `vgx_backend_null.cpp` is the smallest complete implementation and the template for a new one). A
back end must provide `Init`, `Execute(const CmdBuf&)`, `GetCaps`, `GetStats`, a list of ~80 diagnostic/feature hooks that may answer "not available", and
`host::CreateContext`. `Execute` walks `buf.cmds`:

| Command | Meaning | GXM implementation |
|---|---|---|
| `CMD_DRAW` (`DrawRec`) | one draw: vs/fs ids, `layoutMask` (decoded-vertex layout), `ublock[UB_*]` (float offsets into `buf.uni`), `RenderState` (blend, depth, cull, viewport, scissor, masks), 8 `TexBind`, vertex/index location (frame arenas or a static buffer) | `gxm_draw.cpp: Draw` |
| `CMD_SHADER` | a new `ShaderSource` (GLSL ES 1.0 text, declared uniform-array sizes, gather tables); ids dense, never reused | `RegisterShaderSource` -> `ShaderGet` (compile or load GXP) |
| `CMD_PROGRAM`, `CMD_VARIANT` | warm-up: this (vs, fs) pair / (vs, layout, blend key) will be drawn | `VariantWarm` creates the patched vertex/fragment program now |
| `CMD_TEX_UPLOAD` / `CMD_TEX_FREE` | `TexUpload`: format `TF_*`, size, authored levels | `gxm_tex.cpp` |
| `CMD_BUF_UPLOAD` / `CMD_BUF_FREE` | static vertex/index buffers (cached display lists) | LPDDR pool |
| `CMD_COPY_TEX` (`CopyTexCmd`) | EFB (colour, optional depth) -> texture, `out = M * rgba + add`, rect, scale, optional clear after | `gxm_efb.cpp: CopyTex` |
| `CMD_COPY_DISP` (`CopyDispCmd`) | EFB -> display (the GX "XFB copy"), optional clear after | `CopyDisp` + display queue |
| `CMD_SET_TARGET` | EFB size (guest coordinates for viewport/scissor/rect) | `EfbSetTarget` |
| `CMD_PRESENT` | end of picture | nothing: the display copy already queued it |
| `CMD_PASS_BEGIN` | offscreen "pass" optimisations (atlas, HRW, fx) | not implemented; those front-end switches stay off |

Shader interface (vgx_shadergen.cpp): attributes `a_pos a_nrm a_col0 a_col1 a_tex0..7 a_tmi0 a_tmi1`; varyings `v_col0 v_col1 v_tex0..7` and one fog varying
(`v_fog`, `v_fogc` or `v_fogt<slot>`); uniforms `u_proj` (mat4), `u_mv[3|6]`, `u_tm[n*3]`, `u_ptm[n*3]`, `u_pal[n]`, `u_lt[n]`, `u_tev[n]` (vec4 arrays) and
samplers `u_tex0..7`. A draw names one offset per block (`UB_PROJ 16 floats, UB_MV 24, UB_TEXM 192 (u_tm = first 96, u_ptm = second 96), UB_PAL 384,
UB_LIGHT 176, UB_TEV 112`); `ShaderSource::tevGather/tevSrc` and `ltGather/ltSrc` say which canonical rows fill a compacted `u_tev`/`u_lt`.

Vertices are interleaved in `buf.vtx` (`MakeLayout(layoutMask)`: pos 4xf32 or 4xs16, optional nrm/col0/col1/tex0..7/tmi, packed forms for static runs).
Indices are 16-bit triangle lists (lines/points for `PRIM_LINES/POINTS`), absolute within the draw's chunk (`vtxChunks[vchunk] + vtxOffset` is where index 0 is).
Texture formats: RGBA8, DXT1, DXT5, LA88, I8, RGB565, RGBA5551, RGBA4444. Capabilities are declared in `Caps`.

Conventions the front end has already applied (and a GXM back end must keep): `UB_PROJ` has the Y flip and the GX->GL depth remap folded in, so the image
comes out with EFB row 0 at window y 0 when drawn with GL's viewport mapping; GX front faces are clockwise on screen and become CCW "here".

## 3. What Melee HD's direct path covers now

Melee's `GXV_GXM_DIRECT=1` (`vgx_backend_gl.cpp` around line 6944; setting `gxm_renderer` in `player_settings.h`) is **not** a GXM back end. It is
vitaGL patch 0013 (`vglDrawElementsDirect`), 0027 (packed s16/s8 attributes), 0030 (displayable EFB buffers: `vgx_directdisplay.h`). What it replaces: the
attribute setup of one draw (up to 14 `glVertexAttribPointer` + enables) with one call that takes a precomputed `VgxDirectLayout` table per layout mask, and
vitaGL then keeps a patched vertex program per (program, layout) instead of hashing attributes. Everything else is still vitaGL's: shader objects,
program linking (including the GLSL -> Cg translation and the call to the on-device compiler), uniform storage (`glUniform*`, plus the "uniform shadow"
patch that lets vgx write straight into vitaGL's default-uniform-buffer copy), blend/fragment-program selection, scenes and render targets, the
display queue, memory. Related Melee pieces we reuse as reference: `vgx_swizzle_layout.h` (copied into `port/gxm`), `vgx_shader_dump.h` (shader text dump,
used as-is), the shader pack/cache seeding idea (`vgx_shader_pack.h`: not copied; ours is simpler and documented in 7).

## 4. How vitaGL drives sceGxm (what we replicate, what we drop)

Read from upstream vitaGL `source/` (`gxm.c`, `custom_shaders.c`, `utils/gxm_utils.c`, `utils/gpu_utils.c`, `misc.c`, `framebuffers.c`):

* Init: `sceGxmInitialize` (display queue callback, param buffer), context with VDM/vertex/fragment/USSE ring buffers allocated GPU-mapped, shader patcher with
  1 MB buffer + vertex/fragment USSE blocks and malloc callbacks, display colour surfaces `A8B8G8R8` linear in mapped CDRAM with sync objects, a depth/stencil
  surface `DF32M` (x2 samples for MSAA 2x), render target created with `scenesPerFrame` (vitaGL: 8..16).
* Shaders: GLSL -> Cg text rewrite (`glsl_utils.c`, with a C++ preprocessor), `shark_compile_shader_extended` (libvitashark wrapping libshacccg), then
  `sceGxmShaderPatcherRegisterProgram`; parameters found by name; **uniform storage is a CPU shadow copy of the default uniform buffer, parameter offset =
  `sceGxmProgramParameterGetResourceIndex(param)` words**, copied into `sceGxmReserve{Vertex,Fragment}DefaultUniformBuffer` memory at draw time.
* Per draw: vertex program from a hash cache keyed (shader id, attributes, streams) -> `sceGxmShaderPatcherCreateVertexProgram`; fragment program keyed by
  (shader, blend info, colour mask, MSAA) -> `sceGxmShaderPatcherCreateFragmentProgram(..., vertexProgram)`; `sceGxmSetVertexStream`, `sceGxmDraw` (U16 indices).
* Viewport: `x_scale = w/2, x_port = x + x_scale, y_scale = -h/2` (display) or `+h/2` (FBOs), z from the depth range; cull mode flips between display and FBOs.
* Scenes: a scene per render target use; `sceGxmEndScene` with a notification; render targets pooled by size; a garbage-collector thread frees
  deleted GPU memory a few frames later; display via `sceGxmDisplayQueueAddEntry` with a callback that sets the frame buffer and waits for vblank.

The direct back end keeps all of that, drops GL's object model and per-draw validation, and replaces the GC thread with frame-stamped deferred frees.

## 5. File map (`port/gxm/`)

| File | Contents |
|---|---|
| `gxm_backend.h` | the C interface for the platform code (init / frame / present / shutdown / display rect / info / harvest tool) |
| `gxm_backend_stub.c` | the same interface as no-ops, built when `MP5_GX_BACKEND=vitagl` |
| `gxm_sys.h`, `host_stub/` | picks the real vitasdk headers or the stub headers (type check on the host) |
| `gxm_internal.h` | shared declarations (namespace `vgx::gxm`) |
| `gxm_mem.cpp` | CDRAM / LPDDR pools, deferred free, USSE mapping |
| `gxm_core.cpp` | init, context, shader patcher, display buffers + queue, EFB surface, offscreen surfaces, scenes, frame ring + fences |
| `gxm_shader.cpp`, `shaderc/` | GLSL -> Cg (vitaGL's translator, GPLv3, copied with two include lines changed), libshacccg compile, pack/cache files, harvest |
| `gxm_tex.cpp`, `vgx_swizzle_layout.h` | texture upload, swizzle (Melee's header) |
| `gxm_draw.cpp` | pipeline caches, render state, uniform blocks, texture binding, `sceGxmDraw`, utility quads |
| `gxm_efb.cpp` | EFB scene lifetime, copy to texture, copy to display, clears |
| `vgx_backend_gxm.cpp` | `vgx::backend::` entry points + the C interface |
| `pack/mkpack.py`, `tests/` | pack tool, host test of the GLSL translation |

CMake: `MP5_GX_BACKEND=gxm` (Vita) builds `mp5_gxm_backend` and removes `vgx_backend_null/gl` from `mp5_vgxcore`; `vitagl` (and `null`/`gl` on the host) builds only the stub of the
C interface. `-DMP5_GXM_HOST_CHECK=ON` adds the `mp5_gxm_check` object library compiled against `host_stub/`.

## 6. Memory

Two kernel blocks mapped with `sceGxmMapMemory`, each carved by a first-fit offset allocator with coalescing (`gxm_mem.cpp`):

* **CDRAM** (`SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW`, default 104 MB, retried 16 MB smaller until the system grants it): textures, EFB colour + depth, copy-target surfaces, display
  buffers (3 x 1024x544x4). Fastest for the GPU; the CPU writes it write-combined (texture uploads are one `memcpy` per level, or the Morton swizzle loop).
* **LPDDR uncached** (`USER_RW_UNCACHE`, default 40 MB): static vertex/index buffers (`CMD_BUF_UPLOAD`), the per-frame dynamic rings, the shader patcher buffer, context rings, notification words,
  the 64-byte constants block (values for attributes a layout does not supply: nrm (0,0,1), col 1,1,1,1, tex 0, tmi 60).
* **USSE**: shader patcher vertex (2 MB) and fragment (2 MB) blocks, context fragment USSE ring (16 KB), each `sceGxmMap{Vertex,Fragment}UsseMemory`.
* **Rings.** Three frame slots (`kFramesInFlight`), each a 6 MB LPDDR block (`dyn_vertex_mb`): at the start of an `Execute` the whole `buf.vtx` and `buf.idx` of the picture are
  copied once into the slot's ring (`DrawFrameBegin`); a draw only computes pointers (`chunk + vtxOffset`, `idxOffset`). Utility quads also take their few vertices from the ring.
  The slot is reused only after its fence (a `SceGxmNotification` word written by the picture's last scene) reads the expected value; `CoreBeginFrame` polls it (50 us sleeps, 2 s then `sceGxmFinish`).
* **Uniforms.** `sceGxmReserve{Vertex,Fragment}DefaultUniformBuffer` allocates from the context's own vertex/fragment ring (4 MB / 2 MB, configurable). Per shader a CPU shadow of the default uniform buffer
  holds the last values; a draw copies each changed vgx block into the shadow at the parameter's word offset (rows clamped to the compiled array size, gather tables applied),
  and the whole shadow is copied into a freshly reserved buffer only when something changed or the program changed. vgx's per-program `applied[UB]` offsets dedupe blocks (reset per `CmdBuf`).
* **Deferred frees.** `MemFreeLater` stamps the frame; `MemCollect` returns blocks `kFreeLag` (4) pictures later. Textures replaced by a new upload under the same id are freed this way.
* **Budget (960x544, MSAA 2x):** display 3 x 2.2 MB, EFB colour 2.2 MB, EFB depth 4.2 MB, display depth 2.1 MB, copy targets (640x480x4 = 1.2 MB each, pooled by size), textures: the rest of CDRAM.

## 7. Shaders

**We cannot ship Sony's offline `psp2cgc`, so shaders are compiled on the device with libshacccg**, which every player of a vitaGL game already has (`ur0:data/external/libshacccg.suprx`;
`shark_init(NULL)` then the explicit path). The first-run cost is the compile itself; everything after is a cache hit.

Pipeline (`gxm_shader.cpp`):

1. vgx text (GLSL ES 1.0) -> **vitaGL's GLSL->Cg rewriter** (`glsl_translator_process`, run in the semantic-binding GLOBAL mode with a fixed table: `v_col0/1` -> COLOR0/1, `v_tex0..7` -> TEXCOORD0..7, every fog varying
   -> TEXCOORD8). A fixed table means a vertex and a fragment shader translate independently of each other, so a compiled GXP depends on its own text only (vitaGL's default pair mode makes the second
   depend on the first). The translator needs vitaGL's header of Cg macros (`shaderc/shaders/glsl_translator_hdr.h`) and its preprocessor; `shaderc/glsl_shim.h` supplies the few vitaGL
   types it names. `tests/run_translate_test.sh` runs vgx-style shaders through it on the host (passes).
2. `shark_compile_shader_extended(text, &size, type, SHARK_OPT_DEFAULT, fastmath, fastprecision, no fastint)` -> a `SceGxmProgram` image (the GXP).
3. Cache key = XXH64 of (stage, cache version, the vgx text) - the text *before* translation, so a hit skips the translator, the preprocessor and the compiler.
4. Lookup order: **pack** (`app0:` read-only file shipped in the VPK) -> **card cache** (`ux0:data/mp5/shader_cache.gxc`, append-only, one entry per newly compiled shader, torn tail repaired at start-up) -> compile.
   Both files use one format (`'MP5G'`, version, then `{u64 hash, u32 size, u32 flags, GXP padded to 16}` entries); `pack/mkpack.py merge|list` merges caches and drops duplicates.
5. The GXP is registered with the shader patcher (`sceGxmShaderPatcherRegisterProgram`); its parameter list is walked once: attribute register of each `a_*`, texture unit of each `u_tex<N>`, word offset
   (`ResourceIndex`) and array size of each `u_*` default-buffer uniform. Nothing is looked up by name again.

**Harvesting the shipped pack.** (a) Play with `harvest_log=1` and `GXV_SHADER_DUMP=<file>` set: the card cache fills, the dump lists every text the run needed. (b) A harvest tool on the device calls
`mp5_gxm_precompile_dump(dump, progress)` to compile the whole list (compiles only, no registration) with a progress UI. (c) `mkpack.py merge` the caches of all test devices into `mp5_gxp.pack`, ship it in the VPK
(`Mp5GxmConfig::shader_pack_path`). Players then compile nothing unless they hit a configuration the pack lacks (a different settings combination, a new front-end version: the cache version byte and the text hash invalidate it).
The same list also seeds Vita3K testing (Vita3K cannot be assumed to run libshacccg; with a pack it needs none).

**Cost control, to do:** compile on a worker thread and skip the draws that need the shader until it is ready (Melee's `vgx_async_shaders.h` idea); today a miss stalls the render thread for 0.3 - 1.4 s per shader.
`compile_shaders=0` runs from pack/cache only, skipping draws whose shader is missing (counted in `draws_skipped_last_frame`).

**Not done:** half-precision uniforms (`GXV_FS_HALF`, F16 parameters): detected and logged, not converted; keep the switch off. The utility shaders (copy, clear, plain present) are GLSL too, compiled and cached the same way.

## 8. Pipelines and render state

* **Vertex program** per (vsId, `layoutMask`) (`GetVertexProgram`): attributes the shader reads (`attrReg[loc] >= 0`) come from stream 0 at the layout's offsets (F32 / S16 / S8 / U8N / U8 per `VL_*`, packed forms
  included) or, when the layout lacks them, from stream 1 (stride 0, the 64-byte constants block). Created at the first draw or at `CMD_VARIANT`; no per-draw hashing.
* **Fragment program** per (vsId, fsId, `BlendKey(rs)` + bit 13 for `dstAlphaZero == 2`, MSAA) (`GetFragmentProgram`): blend function ADD / REVERSE_SUBTRACT, the 10 GX factors mapped to GXM factors, colour mask from the key,
  `dstAlphaZero` -> alpha factors ZERO/ZERO or ONE/ZERO, output `UCHAR4`, `multisampleMode` of the EFB, vertex program GXP for varying linking. No blend and all channels -> `blendInfo = NULL`.
* **State** (cached, invalidated at scene start): `sceGxmSetCullMode`, front+back depth func and write enable (`depthTest == 0` -> ALWAYS and no write), viewport and region clip (scissor) scaled from guest EFB pixels to the render target.
  `PRIM_LINES/POINTS` use the line/point primitive types and no culling; `CULL_ALL` skips the draw; a draw that writes nothing is dropped.
* **Coordinate conventions [unverified]:** the front end's projection already flips Y for GL's FBO convention, so the viewport uses a **positive** Y scale (`yOffset = y + h/2, yScale = +h/2`, like vitaGL for FBOs), EFB row 0 is
  memory row 0, and GL's "front = CCW, cull BACK" becomes `SCE_GXM_CULL_CCW` (CULL_FRONT -> CW). If a picture comes out upside down or with front faces culled, these two lines (`SetRenderState`) are the place.
* **Textures.** Per draw, per sampled map: copy the texture's 16-byte `SceGxmTexture`, set U/V address mode (clamp / repeat / mirror), min/mag filter, mip filter (only when the texture has mips), `sceGxmSetFragmentTexture(unit)`;
  skipped when the (texture, sampler state) pair is already bound on that unit. A missing texture binds an 8x8 white one. LOD bias (`TexBind::lodSteps`) is not applied yet.

## 9. Textures and EFB copies

* **Upload** (`gxm_tex.cpp`): power-of-two textures 8..1024 with all but compressed formats go **swizzled** (Morton, Melee's `vgx_swizzle_layout.h`) with their authored mip chain (`mipClamp` caps); everything else is **linear**,
  level 0 only, rows padded to 8 texels. Formats: RGBA8 -> `U8U8U8U8_ABGR`; RGB565 -> `U5U6U5_RGB`; RGBA5551 -> `U5U5U5U1_RGBA`; RGBA4444 -> `U4U4U4U4_RGBA`; I8 -> `U8_RRRR`; DXT1/DXT5 -> `UBC1/UBC3_ABGR` linear [unverified; set
  `MP5_GXM_UBC=0` to make vgx decode them to RGBA8 on the CPU instead]; LA88 is expanded to RGBA8 (L,L,L,A) because the 2-channel swizzle formats' channel order is unverified. Caps: `mipGen=false, mipClamp=true, la88, i8, tex16, dxt1/dxt5 = true`.
* **EFB**: one render target (`render_width x render_height`, default 960x544), colour `A8B8G8R8` linear, `MSAA_DOWNSCALE` (2x: the tile engine resolves on store), depth `DF32M` (x2 samples). Guest coordinates (viewport,
  scissor, copy rects) are scaled by `rt / efb`.
* **Scenes.** The EFB scene opens at the first draw of a picture (or clear) and ends at an EFB copy, a display copy or `CMD_SET_TARGET`. Colour is always loaded and stored by the tile engine (GXM has no colour force-load switch), so a split costs one
  tile load + store of the EFB (and blurs MSAA edges once, since the stored colour is already resolved); depth force-store is set only when the scene is followed by a texture copy (a forward scan of the `CmdBuf`), and force-load only when the
  EFB already holds this picture. A whole-EFB colour+alpha+depth clear before the first draw makes load unnecessary.
* **Copy to texture**: end the EFB scene; allocate (or reuse by size) a linear RGBA8 surface for `texId` (`TexCreateTarget`); open a scene on it; draw one quad with the copy shader (`out = M * c + add`, rows in `u_a..u_d`, add in `u_e`; bilinear
  when it scales, else nearest) sampling the EFB colour as a texture; end the scene. `fill` copies draw a constant colour. Not implemented: depth copies (texture left as it was, logged once), atlas / pass copies
  (`srcTex`, `dstTexW`, `fromPass`: keep the corresponding front-end switches off).
* **Clears** attached to copies run as a quad at the start of the next EFB scene (colour mask, alpha mask, depth write, depth value from `ClearSpec`).
* **Display**: `CopyDisp` ends the EFB scene, begins a scene on the next display buffer, draws black bars if a letterbox is set (`mp5_gxm_set_display_rect`), draws the EFB (`c.src` rect, bilinear, alpha forced 1) into the display rectangle, ends the scene with
  the fence notification, and `sceGxmDisplayQueueAddEntry`. The queue callback calls the platform's `display_hook` (overlays drawn straight into the buffer), `sceDisplaySetFrameBuf(NEXTFRAME)` and
  `sceDisplayWaitVblankStartMulti(vsync_interval)` - **60 Hz with interval 1** (`displayQueueMaxPendingCount = buffers - 1`). MSAA 2x costs a tile resolve, not a pass: the EFB texture the display copy samples is already resolved.
  A later optimisation (Melee's "direct display"): when the EFB is exactly the display picture, queue the EFB buffer itself and skip the copy.

## 10. Platform interface (`gxm_backend.h`)

`mp5_gxm_config_defaults`, `mp5_gxm_init(&cfg)` (before the GX glue's `backend::Init`; returns 0, -2 sceGxm failed, -3 neither compiler nor pack for the utility shaders), `mp5_gxm_begin_frame` (optional), `mp5_gxm_present` (re-show the last picture),
`mp5_gxm_wait_idle`, `mp5_gxm_set_display_rect`, `mp5_gxm_precompile_dump`, `mp5_gxm_get_info` (frames, shader counts, pipeline counts, draws, scenes, memory, GPU wait), `mp5_gxm_shutdown`. With `MP5_GX_BACKEND=vitagl` the same
functions exist as no-ops (init returns -1), so `port/vita` has no `#ifdef`. vgx's own `Execute` presents; the platform never has to call present in the normal loop.

Environment switches this back end needs off or set (`port/vita` owns the defaults): features that need passes/atlases/warps (`GXV_HRW`, `GXV_HUD_NATIVE`, `GXV_FXHALF`, `GXV_SHADOW_STENCIL`, `GXV_SILH_*`, `GXV_COPY_ATLAS`, `GXV_EFBSWAP2`, `GXV_FS_HALF`, ...) -> 0;
`GXV_DIRECT_DISPLAY` -> 0; `GXV_SHADER_DUMP=<file>` for harvesting.

## 11. Threading and failure behaviour

`Execute` runs on the render thread that owns the context (vgx's `SubmitToBackend`); the display callback runs on the system's display thread and touches no back-end state except the hook. A refused `sceGxmBeginScene` drops the
picture's draws and retries at the next scene. Out-of-memory in a texture upload logs and leaves the texture absent (draws bind the white texture). A failed shader compile marks it failed (draws skipped, counted); a missing
`libshacccg` with an empty pack makes init fail with -3 so the platform can fall back to the vitaGL back end.

## 12. Performance plan (hypotheses, not measurements)

Expected wins over vitaGL: less CPU per draw (no GL validation, no attribute hashing), no GC thread, explicit scene/depth store decisions. Unknown: how much of Melee's 31.8 ms was CPU and how much GPU. First measurements on hardware:
`gpu_wait_ms_last` (render thread waiting for the oldest frame in flight: if high, GPU-bound), CPU time of `Execute` split into draw submission and copies, `scenes_last_frame` (each split is a full EFB tile load/store), and the same scene
with MSAA off. Levers if GPU-bound: render below 960x544 and let the display copy upscale (`render_width/height`), half-precision fragment shaders, pruning `u_tev` work (already in the generator), cutting EFB splits (copy fewer/smaller rects).

## 13. Risks and open questions

1. `SceGxmNotification` completion semantics (we poll the word for `value`; GXM writes it when the scene's fragment work completes) [unverified].
2. UBC1/UBC3 linear layout, LA88 swizzle formats, positive-Y viewport + cull mapping, depth-surface reuse for offscreen scenes, `scenesPerFrame` limits (8 per copy-target size, 16 for the EFB: more copies of one size in one picture will fail `sceGxmBeginScene`).
3. `sceGxmSetViewport` takes floats in VFP registers; vitasdk code must be built hard-float (the default) or go through a wrapper (vitaGL's `HAVE_SOFTFP_ABI` `_sfp` shim).
4. Vita3K: libshacccg availability under Vita3K is unknown to me; with a harvested pack it is not needed. Vita3K's accuracy for MSAA downscale and for linear textures with repeat addressing should be checked against hardware.
5. The GLSL->Cg translator is vitaGL code that several shader features may stress (vgx's `hvec`/`half` markers, `texture2DProj`, `VGX_LOD0` macro, `discard` in loops): the host test only covers a basic pair; run the real dump through it first.
6. Uniform `half` parameters (see 7), compressed-texture mip chains, and `CMD_PASS_BEGIN` features are open until the corresponding switches are needed.

## 14. Roadmap

1. Build on Vita (done: `libmp5_gxm_backend.a` links the sources with the vitasdk toolchain), link into the VPK via P3-C, boot with a pack-less run on hardware: expect utility-shader compile, then the title screen.
2. Verify conventions on a known picture (Y flip, cull, MSAA, colour order of copies) with a one-triangle test inside the VPK (`DrawUtilQuad` path first, then a vgx draw).
3. Harvest shaders, build the pack, run with `compile_shaders=0`.
4. Async shader compile, LOD bias, depth copies, direct display, multi-copy scene budgeting.
5. Compare against the vitaGL back end on the same board with the counters of 12.

## P6: performance pass (planning, swap, rings, instrumentation)

- Plan: Execute() builds a plan (stable sort of consecutive opaque draws by pipeline/texture, merge of adjacent compatible draws) and gxm_efb.cpp scans ahead per scene for depth need: per-scene depth load/store, no depth on copy-only scenes, swap-instead-of-copy for whole-EFB identity colour copies whose own clear covers the target. Colour is never load-skipped.
- Draws: precomputed draws for static buffers (cap 2048, key includes buffer generation), cached stream/program/state setters, uniform rings in CDRAM (LPDDR fallback), sized from `sizing_path` file (peak per-frame bytes x3 x1.25).
- MSAA headroom gate: 2x MSAA at 960x544 only if free CDRAM/LPDDR leaves `min_texture_headroom_mb` (default 40); else falls back to MSAA off.
- Perf: `[gxm-perf]` line via cfg.log every `perf_log_frames` (300) pictures; GPU time from per-scene notifications (upper bound unless the render thread waits).
- Env kill switches: MP5_GXM_SWAP, SORT, MERGE, PRECOMP, NODEPTH, PERF, UBC. All unverified on hardware.
- GX coherence: runtime reports writes (DC*Range, DVD, ARAM, HuDecodeData) and frees (HuMemMemoryFree -> port_gx_notify_free); hash_always off by default (MP5_GX_HASH_ALWAYS=1 restores); MP5_GX_VERIFY=1 runs vgx verify modes.

// Interface between the Vita platform code (port/vita, P3-C) and the direct-GXM vgx back end (port/gxm, P4).
// Plain C so that app code in C or C++ can call it. Every function is cheap to call when the back end is not the selected one
// (MP5_GX_BACKEND=vitagl builds the stubs in gxm_backend_stub.c: init returns -1, the rest do nothing), so platform code needs no #ifdef.
//
// Order of use (all from the thread that later runs vgx's back end, normally the render thread):
//   1. mp5_gxm_config_defaults(&cfg); adjust; mp5_gxm_init(&cfg)       before vgx::backend::Init / the GX glue starts (gx_glue.cpp calls Init itself)
//   2. [every frame, optional] mp5_gxm_begin_frame()                   vgx's Execute calls it by itself when a picture starts; the platform
//                                                                      only calls it to force an early wait for the oldest frame in flight
//      mp5_gxm_present()                                                vgx's CMD_COPY_DISP / CMD_PRESENT present by themselves; the platform
//                                                                      calls this only to re-show the last picture (boot screens, pause)
//   3. mp5_gxm_shutdown()
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*Mp5GxmDisplayHook)(void* framebuffer_base, int width, int height, int stride_pixels);   // runs inside the display queue callback (vblank thread): draw overlays (boot UI, debug text) straight into the A8B8G8R8 buffer

typedef struct Mp5GxmConfig {
    uint32_t struct_size;            // sizeof(Mp5GxmConfig), set by mp5_gxm_config_defaults
    int display_width, display_height;   // 960 x 544
    int render_width, render_height;     // EFB render target size; 0 = display size
    int msaa;                        // 1 = off, 2 = MSAA 2x (default), 4 = MSAA 4x
    int vsync_interval;              // 1 = 60 Hz (default), 2 = 30 Hz, 0 = no wait in the display callback
    int display_buffers;             // 2 or 3 (default 3)
    uint32_t cdram_mb;               // size of the CDRAM pool (textures, render targets, display buffers); 0 = default 104
    uint32_t lpddr_mb;               // size of the GPU-mapped LPDDR pool (static vertex/index buffers, ring buffers); 0 = default 40
    uint32_t param_buffer_mb;        // GXM parameter buffer; 0 = 16
    uint32_t vertex_ring_kb;         // sceGxm context vertex ring (default uniform buffers); 0 = 4096
    uint32_t fragment_ring_kb;       // 0 = 2048
    uint32_t dyn_vertex_mb;          // per frame-in-flight ring for the picture's vertices and indices; 0 = 6
    const char* shader_pack_path;    // read-only pre-harvested pack in the VPK, e.g. "app0:shaders/mp5_gxp.pack" (NULL = none)
    const char* shader_cache_path;   // writable cache on the memory card, e.g. "ux0:data/mp5/shader_cache.gxc" (NULL = no cache)
    const char* shacccg_path;        // NULL = the system's ("ur0:data/external/libshacccg.suprx" is found by libvitashark itself)
    int compile_shaders;             // 1 = compile missing shaders with libshacccg (default); 0 = pack/cache only (draws needing others are skipped)
    int harvest_log;                 // 1 = log every compiled shader's hash + key to <shader_cache_path>.log (to build the pack)
    Mp5GxmDisplayHook display_hook;  // may be NULL
    void (*log)(const char* line);   // NULL = stderr (the platform maps it to ux0:data/mp5/log.txt)
    // ---- P6 (all 0 = the default in brackets; a field added after P4 so older initialisers stay valid)
    uint32_t min_texture_headroom_mb; // MSAA gate: CDRAM that must stay free for textures after the fixed surfaces; below it MSAA falls back to 1x [40]
    int uniform_ring_cdram;           // 0 = [1]: the context's vertex/fragment uniform rings go to CDRAM (falls back to LPDDR); 2 = force LPDDR
    int perf_level;                   // 0 = [1] (test builds; defaults give -1 when built with MELEE_VITA_RELEASE): counters + GPU-time estimate (scene notifications polled inside Execute and at every vblank); -1 = off
    int perf_log_frames;              // 0 = [300]: one "[gxm-perf]" line per this many pictures through `log`
    const char* sizing_path;          // where the measured per-frame uniform need is kept between runs (ring sizes), e.g. "ux0:data/mp5/gxm_sizing.txt"; NULL = beside shader_cache_path / none
    int disable_swap;                 // 1 = never hand the EFB colour buffer to a copy target (swap-instead-of-copy)
    int disable_sort;                 // 1 = keep the draw order of the front end (no opaque sorting)
    int disable_merge;                // 1 = no merging of consecutive compatible draws
    int disable_precompute;           // 1 = no sceGxmDrawPrecomputed for static buffers
    int (*present_filter)(void);      // V1: called per queued picture (vblank thread) before the framebuffer is shown; non-zero = the boot / loading screen owns the display, drop the picture; may be NULL
    void (*shader_compiled_hook)(uint32_t total);   // V1: libshacccg compiled one more shader (count so far; render thread); may be NULL
    const char* miss_log_path;        // test builds: the first miss of each shader against the pack (key + scene) is appended here, e.g. "ux0:data/mp5/shader_miss.log"; NULL = off
    void (*cache_flush)(const void* p, uint32_t bytes);   // writes the CPU's cached lines back to memory (kubridge); NULL = no such call here: MP5_GXM_ARENA=1 is then refused
} Mp5GxmConfig;

void mp5_gxm_config_defaults(Mp5GxmConfig* cfg);
int  mp5_gxm_init(const Mp5GxmConfig* cfg);           // 0 on success, negative on error (-1: back end not built; -2: sceGxm failed; -3: shader compiler missing and no pack)
void mp5_gxm_begin_frame(void);
void mp5_gxm_present(void);                            // re-queue the last displayed picture (blocks for the display queue like a normal present)
void mp5_gxm_wait_idle(void);                          // sceGxmFinish + display queue drained
void mp5_gxm_set_display_rect(int x, int y, int w, int h);   // where the picture goes inside display_width x display_height (letterbox); default: whole screen
void mp5_gxm_shutdown(void);
// Harvest tool entry: compile every shader text of a GXV_SHADER_DUMP file (written by a run with that environment variable set; the GXM back end writes it too)
// that the pack and the card cache lack, appending the results to the card cache. Returns shaders compiled, negative on a bad file. Blocks for seconds to minutes.
int  mp5_gxm_precompile_dump(const char* dump_path, void (*progress)(uint32_t done, uint32_t total));   // -2 bad file, -3 list harvested under another profile word / generator version (refused)
// Harvest mode, step 2: write the pack file (pack + card cache entries, stamped with this build's ABI: translator, generator, compiler options, cache version). Returns entries, -1 on error.
int  mp5_gxm_export_pack(const char* pack_path);

typedef struct Mp5GxmInfo {
    uint64_t frames_presented;
    uint32_t shaders_compiled, shaders_from_cache, shaders_from_pack, shader_compile_failures;
    uint32_t pipelines_vertex, pipelines_fragment;
    uint32_t draws_last_frame, scenes_last_frame, draws_skipped_last_frame;
    uint32_t cdram_used_kb, lpddr_used_kb;
    float    gpu_wait_ms_last;      // time the render thread waited for the oldest frame in flight
    // ---- P6
    float    cpu_ms_last, cpu_ms_avg, cpu_ms_max;     // time inside Execute (one picture), average / max since the last log line
    float    gpu_ms_last, gpu_ms_avg, gpu_ms_max;     // GPU time of one picture (sum of its scenes; a scene's end is seen by polling a notification word, so it is an upper bound when the render thread is idle between pictures)
    uint32_t uploads_last_frame, upload_kb_last_frame;// texture + static buffer uploads
    uint32_t merged_draws_last_frame, precomputed_draws_last_frame, sorted_draws_last_frame;
    uint32_t uniform_vertex_kb_last_frame, uniform_fragment_kb_last_frame;
    uint32_t cdram_free_kb;
    int      msaa_active;           // 1, 2 or 4 (the MSAA gate may have lowered it)
    uint32_t swaps_total, copies_total; // EFB colour handed to a copy target / copies drawn
} Mp5GxmInfo;
void mp5_gxm_get_info(Mp5GxmInfo* out);

// Wait counters for the profiler (tk_prof): running totals since start, read twice by the caller for a delta. fence = CoreBeginFrame waiting for the frame that
// used the slot kFramesInFlight pictures ago (the GPU is behind); idle = mp5_gxm_wait_idle (sceGxmFinish + display queue). Microseconds; any thread.
typedef struct Mp5GxmWait {
    uint32_t fence_waits, fence_us, fence_max_us, idle_waits, idle_us, frames;
} Mp5GxmWait;
void mp5_gxm_wait_counters(Mp5GxmWait* out);
int  mp5_gxm_is_active(void);                          // 1 when mp5_gxm_init succeeded (the GX glue reads it to choose its front-end defaults); 0 with the stub / before init

#ifdef __cplusplus
}
#endif

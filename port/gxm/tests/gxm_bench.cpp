// Host replay of a draw stream through the GXM back end with sceGxm stubbed: run_gxm_bench.sh.
//
// The stream is SYNTHETIC (no recorded one exists): a board picture's counts from the hardware's [gxm-perf] lines (about 350 draws, two thirds from
// static buffers, 10 EFB copies, one display copy), with text-like runs whose draws share state but not a vertex offset.
//
// Two uses:
//  * BENCH_HASH=1: a digest of what the GPU would be given (for every index of every draw: state, uniform bytes, vertex address).  Switch settings
//    that must not change the picture must print the same digest.
//  * BENCH_HASH=0 under callgrind: instructions inside vgx::backend::Execute.  Host x86 counts are relative only, never Vita time.
#include "gxm_internal.h"
#include "../include/port/test_env.h"
#include "vgx_arena.h"
#include <psp2/common_dialog.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

using namespace vgx;

// ------------------------------------------------------------------------------------------------------------------------ stub state
// (GXV_JOBSHARE_COPY: the front end is not linked here)
namespace vgx { namespace share { void SharedCopy(void* d, const void* s, uint32_t n, void (*copy)(void*, const void*, uint32_t)) { copy(d, s, n); } } }
namespace {
bool g_hash = true;
alignas(4096) uint8_t g_arena[200u << 20];
size_t g_arenaUsed = 0;
std::map<SceUID, void*> g_blocks;
// BENCH_EFB=1: the scenes of a picture as the GPU gets them (size, depth load / store, draws)
struct SceneRec { unsigned w, h, load, store, draws; };
std::vector<SceneRec> g_trace;
unsigned g_ld = 0, g_st = 0;
uint64_t g_digest = 1469598103934665603ull;
uint64_t g_calls = 0, g_draws = 0, g_scenes = 0;
inline void Mix(uint64_t v) { g_digest = (g_digest ^ v) * 1099511628211ull; }
uint64_t Off(const void* p) { const uint8_t* b = static_cast<const uint8_t*>(p); return (b >= g_arena && b < g_arena + sizeof g_arena) ? static_cast<uint64_t>(b - g_arena) : 0; }

// BENCH_CONTRACT=1: the stub also checks what the real library and GPU demand and cannot report: a buffer the display queue was given is rendered to only by
// a scene that waits for its sync object; vertices stay as they are until the GPU has run the scene (which it does late here); a draw samples the texture it names.
struct Contract {
    bool on = false;
    std::map<uint64_t, int> shown;                // colour buffers queued for the display and not waited for since
    struct Snap { const uint8_t* p; std::vector<uint8_t> was; };
    struct Job { std::vector<std::pair<volatile unsigned int*, unsigned int>> notes; std::vector<Snap> snaps; };
    std::vector<Job> queue; Job open;
    unsigned lag = 60;                            // scenes the GPU may be behind
    uint64_t panel = 0, ring = 0;
    std::vector<uint64_t> bound;                  // address of texture 0 of each draw
    void run() {
        Job j = std::move(queue.front()); queue.erase(queue.begin());
        for (const Snap& k : j.snaps) if (std::memcmp(k.p, k.was.data(), k.was.size())) { ++ring; break; }
        for (auto& n : j.notes) *n.first = n.second;
    }
} ct;
struct VProg { uint32_t stride0 = 0; uint32_t id = 0; };
struct Gx {
    const VProg* vp = nullptr; uintptr_t fp = 0;
    const void* stream[2] = {};
    uint64_t tex[16] = {};
    uint64_t misc[8] = {};
    uint8_t* vu = nullptr; uint8_t* fu = nullptr;
} gx;
uint32_t g_vpIds = 0, g_fpIds = 0;
alignas(16) uint8_t g_uniRing[4u << 20];
size_t g_uniAt = 0;
constexpr uint32_t kUniBytes = 256;

void DrawDigest(const VProg* vp, const void* const* stream, uint32_t prim, const void* idx, uint32_t count) {
    ++g_draws;
    if (!g_trace.empty()) ++g_trace.back().draws;
    if (ct.on && stream[0]) {
        const uint8_t* v = static_cast<const uint8_t*>(stream[0]);
        ct.open.snaps.push_back({v, std::vector<uint8_t>(v, v + 32)});
        ct.bound.push_back(gx.tex[0] >> 32);
    }
    if (!g_hash) return;
    uint64_t st = 1469598103934665603ull;
    auto add = [&](uint64_t v) { st = (st ^ v) * 1099511628211ull; };
    add(vp ? vp->id : 0); add(gx.fp); add(prim);
    for (uint64_t t : gx.tex) add(t);
    for (uint64_t m : gx.misc) add(m);
    for (uint32_t i = 0; i < kUniBytes; i += 4) { uint32_t a = 0, b = 0; if (gx.vu) std::memcpy(&a, gx.vu + i, 4); if (gx.fu) std::memcpy(&b, gx.fu + i, 4); add(a); add(b); }
    add(Off(stream[1]));
    const uint16_t* ix = static_cast<const uint16_t*>(idx);
    const uint32_t stride = vp ? vp->stride0 : 0;
    for (uint32_t i = 0; i < count; ++i) {
        Mix(st);
        static const bool bytes = std::getenv("BENCH_VERTS") != nullptr;    // BENCH_VERTS=1: every vertex by what it holds, not where it lies
        if (stride == 24 || bytes) {       // the back end's own quads: their ring address depends on what was allocated before, so digest the vertex itself
            const uint8_t* v = static_cast<const uint8_t*>(stream[0]) + static_cast<size_t>(ix[i]) * stride;
            for (uint32_t k = 0; k < stride; k += 4) { uint32_t w; std::memcpy(&w, v + k, 4); Mix(w); }
        } else {
            Mix(Off(stream[0]) + static_cast<uint64_t>(ix[i]) * stride);
        }
    }
}
struct PcRecStub { const VProg* vp; const void* stream[2]; const void* idx; uint32_t prim, count; };
static_assert(sizeof(PcRecStub) <= 512, "fits the memory block asked for");
}


// ------------------------------------------------------------------------------------------------------------------------ platform stubs
extern "C" {
#define CALL(a, b) do { ++g_calls; if (g_hash) { Mix(a); Mix(b); } } while (0)
int sceGxmInitialize(const SceGxmInitializeParams*) { return 0; }
int sceGxmTerminate() { return 0; }
int sceGxmMapMemory(void*, SceUInt32, SceGxmMemoryAttribFlags) { return 0; }
int sceGxmUnmapMemory(void*) { return 0; }
int sceGxmMapVertexUsseMemory(void*, SceUInt32, SceUInt32* o) { *o = 0; return 0; }
int sceGxmMapFragmentUsseMemory(void*, SceUInt32, SceUInt32* o) { *o = 0; return 0; }
int sceGxmCreateContext(const SceGxmContextParams*, SceGxmContext** c) { *c = reinterpret_cast<SceGxmContext*>(&gx); return 0; }
int sceGxmDestroyContext(SceGxmContext*) { return 0; }
void sceGxmSetWClampEnable(SceGxmContext*, SceGxmWClampMode) {}
uint64_t g_targets = 0;
int sceGxmCreateRenderTarget(const SceGxmRenderTargetParams*, SceGxmRenderTarget** rt) { ++g_targets; static int n; *rt = reinterpret_cast<SceGxmRenderTarget*>(static_cast<uintptr_t>(++n)); return 0; }
int sceGxmDestroyRenderTarget(SceGxmRenderTarget*) { return 0; }
int sceGxmSyncObjectCreate(SceGxmSyncObject** s) { static int n; *s = reinterpret_cast<SceGxmSyncObject*>(static_cast<uintptr_t>(++n)); return 0; }
int sceGxmSyncObjectDestroy(SceGxmSyncObject*) { return 0; }
int sceGxmColorSurfaceInit(SceGxmColorSurface* s, SceGxmColorFormat, SceGxmColorSurfaceType, SceGxmColorSurfaceScaleMode, SceGxmOutputRegisterSize, SceUInt32 w, SceUInt32 h, SceUInt32, void* d) {
    std::memset(s, 0, sizeof *s); s->pad[0] = static_cast<SceUInt32>(Off(d)); s->pad[1] = w; s->pad[2] = h; return 0; }
int sceGxmDepthStencilSurfaceInit(SceGxmDepthStencilSurface* s, SceGxmDepthStencilFormat, SceGxmDepthStencilSurfaceType, SceUInt32, void*, void*) { std::memset(s, 0, sizeof *s); return 0; }
void sceGxmDepthStencilSurfaceSetForceLoadMode(SceGxmDepthStencilSurface*, SceGxmDepthStencilForceLoadMode m) { g_ld = m != SCE_GXM_DEPTH_STENCIL_FORCE_LOAD_DISABLED; CALL(1, m); }
void sceGxmDepthStencilSurfaceSetForceStoreMode(SceGxmDepthStencilSurface*, SceGxmDepthStencilForceStoreMode m) { g_st = m != SCE_GXM_DEPTH_STENCIL_FORCE_STORE_DISABLED; CALL(2, m); }
int sceGxmBeginScene(SceGxmContext*, SceUInt32, const SceGxmRenderTarget*, const void*, SceGxmSyncObject*, SceGxmSyncObject* fs, const SceGxmColorSurface* cs, const SceGxmDepthStencilSurface* ds) {
    g_trace.push_back({cs->pad[1], cs->pad[2], ds ? g_ld : 0u, ds ? g_st : 0u, 0u});
    if (ct.on) { auto it = ct.shown.find(cs->pad[0]); if (it != ct.shown.end()) { if (!fs) ++ct.panel; ct.shown.erase(it); } }
    ++g_scenes; CALL(3, cs->pad[1] * 4096u + cs->pad[2]); return 0; }
int sceGxmEndScene(SceGxmContext*, const SceGxmNotification* v, const SceGxmNotification* f) {
    CALL(4, 0);
    if (ct.on) { if (f) ct.open.notes.push_back({f->address, f->value}); ct.queue.push_back(std::move(ct.open)); ct.open = {}; while (ct.queue.size() > ct.lag) ct.run(); return 0; }
    if (v) *v->address = v->value;
    if (f) *f->address = f->value;
    return 0; }
int sceGxmFinish(SceGxmContext*) { return 0; }
int sceGxmPadHeartbeat(const SceGxmColorSurface*, SceGxmSyncObject*) { return 0; }
int sceGxmDisplayQueueAddEntry(SceGxmSyncObject*, SceGxmSyncObject*, const void* d) { if (ct.on) ++ct.shown[Off(*static_cast<void* const*>(d))]; return 0; }
int sceGxmDisplayQueueFinish() { return 0; }
int sceGxmShaderPatcherCreate(const SceGxmShaderPatcherParams*, SceGxmShaderPatcher** p) { *p = reinterpret_cast<SceGxmShaderPatcher*>(&gx); return 0; }
int sceGxmShaderPatcherDestroy(SceGxmShaderPatcher*) { return 0; }
uint64_t g_patches = 0;
int sceGxmShaderPatcherCreateVertexProgram(SceGxmShaderPatcher*, SceGxmShaderPatcherId id, const SceGxmVertexAttribute*, SceUInt32, const SceGxmVertexStream* st, SceUInt32, SceGxmVertexProgram** vp) { ++g_patches;
    VProg* p = new VProg; p->stride0 = st[0].stride; p->id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(id)) * 64u + (++g_vpIds); *vp = reinterpret_cast<SceGxmVertexProgram*>(p); return 0; }
int sceGxmShaderPatcherCreateFragmentProgram(SceGxmShaderPatcher*, SceGxmShaderPatcherId, SceGxmOutputRegisterFormat, SceGxmMultisampleMode, const SceGxmBlendInfo*, const SceGxmProgram*, SceGxmFragmentProgram** fp) { ++g_patches;
    *fp = reinterpret_cast<SceGxmFragmentProgram*>(static_cast<uintptr_t>(++g_fpIds)); return 0; }
int sceGxmReserveVertexDefaultUniformBuffer(SceGxmContext*, void** b) { g_uniAt = (g_uniAt + kUniBytes) % (sizeof g_uniRing - kUniBytes); *b = gx.vu = g_uniRing + g_uniAt; ++g_calls; return 0; }
int sceGxmReserveFragmentDefaultUniformBuffer(SceGxmContext*, void** b) { g_uniAt = (g_uniAt + kUniBytes) % (sizeof g_uniRing - kUniBytes); *b = gx.fu = g_uniRing + g_uniAt; ++g_calls; return 0; }
void sceGxmSetVertexProgram(SceGxmContext*, const SceGxmVertexProgram* p) { ++g_calls; gx.vp = reinterpret_cast<const VProg*>(p); }
void sceGxmSetFragmentProgram(SceGxmContext*, const SceGxmFragmentProgram* p) { ++g_calls; gx.fp = reinterpret_cast<uintptr_t>(p); }
int sceGxmSetVertexStream(SceGxmContext*, SceUInt32 i, const void* d) { ++g_calls; gx.stream[i & 1] = d; return 0; }
int sceGxmSetFragmentTexture(SceGxmContext*, SceUInt32 i, const SceGxmTexture* t) { ++g_calls; gx.tex[i & 15] = (static_cast<uint64_t>(t->controlWords[0]) << 32) | t->controlWords[1]; return 0; }
void sceGxmSetCullMode(SceGxmContext*, SceGxmCullMode m) { ++g_calls; gx.misc[0] = m; }
void sceGxmSetFrontDepthFunc(SceGxmContext*, SceGxmDepthFunc f) { ++g_calls; gx.misc[1] = f; }
void sceGxmSetBackDepthFunc(SceGxmContext*, SceGxmDepthFunc) { ++g_calls; }
void sceGxmSetFrontDepthWriteEnable(SceGxmContext*, SceGxmDepthWriteMode m) { ++g_calls; gx.misc[2] = m; }
void sceGxmSetBackDepthWriteEnable(SceGxmContext*, SceGxmDepthWriteMode) { ++g_calls; }
void sceGxmSetViewportEnable(SceGxmContext*, SceGxmViewportMode) { ++g_calls; }
int sceGxmShaderPatcherCreateMaskUpdateFragmentProgram(SceGxmShaderPatcher*, SceGxmFragmentProgram** fp) { *fp = reinterpret_cast<SceGxmFragmentProgram*>(static_cast<uintptr_t>(++g_fpIds)); return 0; }
void sceGxmSetFrontStencilFunc(SceGxmContext*, SceGxmStencilFunc, SceGxmStencilOp, SceGxmStencilOp, SceGxmStencilOp, unsigned char, unsigned char) { ++g_calls; }
void sceGxmSetBackStencilFunc(SceGxmContext*, SceGxmStencilFunc, SceGxmStencilOp, SceGxmStencilOp, SceGxmStencilOp, unsigned char, unsigned char) { ++g_calls; }
void sceGxmSetFrontPolygonMode(SceGxmContext*, SceGxmPolygonMode) { ++g_calls; }
void sceGxmSetBackPolygonMode(SceGxmContext*, SceGxmPolygonMode) { ++g_calls; }
void sceGxmSetFrontPointLineWidth(SceGxmContext*, unsigned int) { ++g_calls; }
void sceGxmSetBackPointLineWidth(SceGxmContext*, unsigned int) { ++g_calls; }
void sceGxmSetViewport(SceGxmContext*, float a, float b, float c, float d, float e, float f) {
    ++g_calls; const float v[6] = {a, b, c, d, e, f}; std::memcpy(&gx.misc[3], v, sizeof v); }
void sceGxmSetRegionClip(SceGxmContext*, SceGxmRegionClipMode, SceUInt32 a, SceUInt32 b, SceUInt32 c, SceUInt32 d) {
    ++g_calls; gx.misc[6] = (static_cast<uint64_t>(a) << 48) | (static_cast<uint64_t>(b) << 32) | (c << 16) | d; }
unsigned int sceGxmGetPrecomputedDrawSize(const SceGxmVertexProgram*) { return 512; }
int sceGxmPrecomputedDrawInit(SceGxmPrecomputedDraw* pd, const SceGxmVertexProgram* vp, void* mem) {
    PcRecStub* r = static_cast<PcRecStub*>(mem); r->vp = reinterpret_cast<const VProg*>(vp); std::memcpy(pd->data, &mem, sizeof mem); return 0; }
int sceGxmPrecomputedDrawSetAllVertexStreams(SceGxmPrecomputedDraw* pd, const void* const* s) { PcRecStub* r; std::memcpy(&r, pd->data, sizeof r); r->stream[0] = s[0]; r->stream[1] = s[1]; return 0; }
void sceGxmPrecomputedDrawSetParams(SceGxmPrecomputedDraw* pd, SceGxmPrimitiveType prim, SceGxmIndexFormat, const void* idx, unsigned int n) {
    PcRecStub* r; std::memcpy(&r, pd->data, sizeof r); r->prim = prim; r->idx = idx; r->count = n; }
int sceGxmDrawPrecomputed(SceGxmContext*, const SceGxmPrecomputedDraw* pd) { ++g_calls; PcRecStub* r; std::memcpy(&r, pd->data, sizeof r); DrawDigest(r->vp, r->stream, r->prim, r->idx, r->count); return 0; }
int sceGxmDraw(SceGxmContext*, SceGxmPrimitiveType prim, SceGxmIndexFormat, const void* idx, SceUInt32 n) { ++g_calls; DrawDigest(gx.vp, gx.stream, prim, idx, n); return 0; }
static void TexInit(SceGxmTexture* t, const void* d, SceUInt32 w, SceUInt32 h) { std::memset(t, 0, sizeof *t); t->controlWords[0] = static_cast<SceUInt32>(Off(d)); t->controlWords[1] = w << 16 | h; }
int sceGxmTextureInitLinear(SceGxmTexture* t, const void* d, SceGxmTextureFormat, SceUInt32 w, SceUInt32 h, SceUInt32) { TexInit(t, d, w, h); return 0; }
int sceGxmTextureInitSwizzled(SceGxmTexture* t, const void* d, SceGxmTextureFormat, SceUInt32 w, SceUInt32 h, SceUInt32) { TexInit(t, d, w, h); return 0; }
int sceGxmTextureSetUAddrMode(SceGxmTexture*, SceGxmTextureAddrMode) { return 0; }
int sceGxmTextureSetVAddrMode(SceGxmTexture*, SceGxmTextureAddrMode) { return 0; }
int sceGxmTextureSetMinFilter(SceGxmTexture*, SceGxmTextureFilter) { return 0; }
int sceGxmTextureSetMagFilter(SceGxmTexture*, SceGxmTextureFilter) { return 0; }
int sceGxmTextureSetMipFilter(SceGxmTexture*, SceGxmTextureMipFilter) { return 0; }
int sceCommonDialogUpdate(const SceCommonDialogUpdateParam*) { return 0; }
}

// (the display / kernel stub headers declare these with C++ linkage)
SceUID sceKernelAllocMemBlock(const char*, SceKernelMemBlockType, int size, SceKernelAllocMemBlockOpt*) {
    static SceUID n = 1;
    g_arenaUsed = (g_arenaUsed + 0x3FFFF) & ~static_cast<size_t>(0x3FFFF);
    if (g_arenaUsed + static_cast<size_t>(size) > sizeof g_arena) return -1;
    g_blocks[n] = g_arena + g_arenaUsed; g_arenaUsed += static_cast<size_t>(size);
    return n++; }
int sceKernelFreeMemBlock(SceUID) { return 0; }
int sceKernelGetMemBlockBase(SceUID u, void** b) { *b = g_blocks[u]; return 0; }
int sceKernelGetFreeMemorySize(SceKernelFreeMemorySizeInfo* i) { i->size_cdram = 120 << 20; return 0; }
int sceKernelDelayThread(SceUInt32) { if (ct.on && !ct.queue.empty()) ct.run(); return 0; }
extern "C" void gxglue_picture_tag(uint32_t* f, void**) { *f = ct.on ? 1u : 0u; }   // a wide picture: direct presentation
uint64_t sceKernelGetSystemTimeWide() { static uint64_t t; return t += 3; }
int sceDisplayGetVcount() { static int n; return ++n; }
int sceDisplaySetFrameBuf(const SceDisplayFrameBuf*, int) { return 0; }
int sceDisplayWaitVblankStartMulti(unsigned int) { return 0; }

// ------------------------------------------------------------------------------------------------------------------------ shaders (gxm_shader.cpp is not linked)
namespace vgx { namespace gxm {
namespace {
std::vector<Shader*> g_made;
Shader* Make(bool fragment) {
    Shader* s = new Shader();
    s->fragment = fragment;
    s->prog = reinterpret_cast<const SceGxmProgram*>(static_cast<uintptr_t>(1));
    s->id = reinterpret_cast<SceGxmShaderPatcherId>(static_cast<uintptr_t>(g_made.size() + 1));
    s->uniformBytes = kUniBytes;
    s->shadow.assign(512, 0);
    for (auto& v : s->attrReg) v = -1;
    for (auto& v : s->samplerUnit) v = -1;
    for (auto& v : s->util) v = -1;
    for (auto& v : s->applied) v = kNoBlock;
    g_made.push_back(s);
    return s;
}
}
bool ShaderInit(const Mp5GxmConfig&) { return true; }
void ShaderShutdown() {}
Shader* ShaderPreload(bool fragment, uint64_t h);
void Fill(Shader* s, bool fragment, uint16_t id);
Shader* ShaderGet(const ShaderSource& src) {
    Shader* s = ShaderPreload(src.fragment, (src.fragment ? 2000u : 1000u) + src.id);
    s->vgxId = src.id;
    return s;
}
void Fill(Shader* s, bool fragment, uint16_t id) {
    if (fragment) {
        s->texMask = id % 7 == 0 ? 3 : 1;
        for (int m = 0; m < 8; ++m) s->samplerUnit[m] = (s->texMask >> m) & 1 ? static_cast<int8_t>(m) : -1;
        s->slot[US_TEV] = UniformSlot{0, 8, true};
    } else {
        s->attrReg[AT_POS] = 0; s->attrReg[AT_NRM] = 4; s->attrReg[AT_TEX0] = 8;
        s->slot[US_PROJ] = UniformSlot{0, 4, false};
        s->slot[US_MV] = UniformSlot{16, 6, false};
    }
}
bool ShaderRetry(Shader*) { return false; }
void ShaderNotePendingDraw(Shader*) {}
void ShaderDrainCompleted(double) {}
// BENCH_WARM: programs by text hash, as gxm_shader.cpp keeps them (made ahead under a made-up id, taken over by the game's)
std::map<uint64_t, Shader*> g_byHash;
char g_scene[64] = "";
void ShaderSceneName(char (&out)[64]) { std::memcpy(out, g_scene, 64); }
void Fill(Shader* s, bool fragment, uint16_t id);
Shader* ShaderPreload(bool fragment, uint64_t h) {
    auto it = g_byHash.find(h);
    if (it != g_byHash.end()) return it->second;
    Shader* s = Make(fragment);
    s->vgxId = static_cast<uint16_t>(0xF000 + g_byHash.size());
    Fill(s, fragment, static_cast<uint16_t>(h % 1000));
    return g_byHash[h] = s;
}
Shader* ShaderGetUtility(const char* name, bool fragment, const char*) {
    Shader* s = Make(fragment);
    s->attrReg[AT_POS] = 0;
    if (std::string(name) != "mp5.util.fs.color") s->attrReg[AT_TEX0] = 4;
    s->srcUnit = 0;
    for (int i = 0; i < 8; ++i) s->util[i] = static_cast<int16_t>(i * 4);
    return s;
}
int ShaderExportPack(const char*) { return 0; }
int ShaderPrecompileDump(const char*, void (*)(uint32_t, uint32_t)) { return 0; }
void ShaderStats(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) { a = b = c = d = 0; }
} }

// ------------------------------------------------------------------------------------------------------------------------ the stream
namespace {
uint32_t g_rng = 12345;
uint32_t Rnd(uint32_t n) { g_rng = g_rng * 1103515245u + 12345u; return (g_rng >> 8) % n; }
constexpr int kVs = 8, kFs = 60, kTex = 80, kStatic = 240;
constexpr uint32_t kLayout = VL_NRM | VL_TEX0;     // 36 bytes a vertex
ShaderSource g_src[kVs + kFs];

void Setup(CmdBuf& b) {
    b.clear();
    for (int i = 0; i < kVs + kFs; ++i) {
        ShaderSource& s = g_src[i];
        s.fragment = i >= kVs;
        s.id = static_cast<uint16_t>(s.fragment ? i - kVs : i);
        s.texMask = s.fragment ? (s.id % 7 == 0 ? 3 : 1) : 0;
        b.shaders.push_back(&s);
        b.cmds.push_back(Cmd{CMD_SHADER, static_cast<uint32_t>(i)});
    }
    for (int i = 0; i < kTex; ++i) {
        TexUpload u;
        u.texId = 1 + i; u.width = u.height = ct.on ? 32 : 16; u.format = TF_RGBA8;    // 32: 4 KB each, one after the other
        u.levels.push_back(std::vector<uint8_t>(static_cast<size_t>(u.width) * u.height * 4, static_cast<uint8_t>(i)));
        b.uploads.push_back(u);
        b.cmds.push_back(Cmd{CMD_TEX_UPLOAD, static_cast<uint32_t>(i)});
    }
    for (int i = 0; i < kStatic; ++i) {
        BufUpload u;
        u.bufId = 1 + i;
        u.vtx.resize(36 * 64);
        for (size_t k = 0; k < u.vtx.size(); ++k) u.vtx[k] = static_cast<uint8_t>(k * 7 + i);
        for (int k = 0; k < 96; ++k) u.idx.push_back(static_cast<uint16_t>(Rnd(64)));
        b.bufUploads.push_back(std::move(u));
        b.cmds.push_back(Cmd{CMD_BUF_UPLOAD, static_cast<uint32_t>(i)});
    }
}

uint32_t Block(CmdBuf& b, uint32_t floats, float seed) {
    const uint32_t off = static_cast<uint32_t>(b.uni.size());
    for (uint32_t i = 0; i < floats; ++i) b.uni.push_back(seed + static_cast<float>(i) * 0.015625f);
    return off;
}

void Picture(CmdBuf& b) {
    b.clear();
    g_rng = 777;
    b.targets.push_back(SetTargetCmd{640, 480});
    b.cmds.push_back(Cmd{CMD_SET_TARGET, 0});
    const uint32_t proj = Block(b, 16, 1.f);
    uint32_t tev[40];
    for (int i = 0; i < 40; ++i) tev[i] = Block(b, 112, 0.25f + static_cast<float>(i));
    int drawn = 0;
    auto addDraw = [&](const DrawRec& d) {
        b.draws.push_back(d);
        b.cmds.push_back(Cmd{CMD_DRAW, static_cast<uint32_t>(b.draws.size() - 1)});
        ++drawn;
    };
    auto base = [&](int mat) {
        DrawRec d;
        d.vsId = static_cast<uint16_t>(mat % kVs);
        d.fsId = static_cast<uint16_t>(mat % kFs);
        d.layoutMask = kLayout;
        d.texMask = (d.fsId % 7 == 0) ? 3 : 1;
        for (int m = 0; m < 2; ++m) {
            d.tex[m].texId = static_cast<uint32_t>(1 + (mat + m * 13) % kTex);
            d.tex[m].wrapS = d.tex[m].wrapT = WRAP_REPEAT;
            d.tex[m].minFilter = d.tex[m].magFilter = FILT_LINEAR;
            d.tex[m].lodSteps = 0;
        }
        d.rs.depthTest = d.rs.depthWrite = 1;
        d.rs.scW = d.rs.vpW = 640; d.rs.scH = d.rs.vpH = 480;
        d.ublock[UB_PROJ] = proj;
        d.ublock[UB_TEV] = tev[mat % 40];
        return d;
    };
    auto dynamic = [&](DrawRec d, uint32_t verts) {       // GXV_ABSIDX=0: its own vertex offset, indices from 0
        d.vtxOffset = static_cast<uint32_t>(b.vtx.size());
        d.vtxCount = verts;
        d.idxOffset = static_cast<uint32_t>(b.idx.size());
        d.idxCount = verts / 4 * 6;
        const size_t at = b.vtx.size();
        b.vtx.resize(at + verts * 36u);
        for (size_t i = at; i < b.vtx.size(); ++i) b.vtx[i] = static_cast<uint8_t>(i);
        for (uint32_t q = 0; q < verts / 4; ++q)
            for (uint32_t k : {0u, 1u, 2u, 2u, 1u, 3u}) b.idx.push_back(static_cast<uint16_t>(q * 4 + k));
        return d;
    };
    for (int copy = 0; copy < 10; ++copy) {
        // a stretch of the scene: mostly static meshes, some skinned (dynamic), now and then a run of quads in one state (text)
        for (int k = 0; k < 22; ++k) {
            const int mat = static_cast<int>(Rnd(90));
            DrawRec d = base(mat);
            d.ublock[UB_MV] = Block(b, 24, static_cast<float>(drawn));
            d.vbuf = 1 + Rnd(kStatic);
            d.idxCount = 96; d.vtxCount = 64;
            addDraw(d);
        }
        for (int k = 0; k < 7; ++k) {
            DrawRec d = base(static_cast<int>(Rnd(90)));
            d.ublock[UB_MV] = Block(b, 24, static_cast<float>(drawn));
            addDraw(dynamic(d, 64));
        }
        DrawRec hud = base(static_cast<int>(Rnd(90)));
        hud.ublock[UB_MV] = Block(b, 24, 3.f);
        for (int k = 0; k < 6; ++k) addDraw(dynamic(hud, 4));
        CopyTexCmd c;
        c.texId = static_cast<uint32_t>(200 + copy % 9);      // one destination is used at two sizes (the surface is remade each time)
        c.src = EfbRect{0, 0, 640, 480};
        c.dstW = static_cast<uint16_t>(copy == 9 ? 160 : 320); c.dstH = static_cast<uint16_t>(copy == 9 ? 120 : 240);
        for (int i = 0; i < 4; ++i) c.mat[i][i] = 1.f;
        b.copyTex.push_back(c);
        b.cmds.push_back(Cmd{CMD_COPY_TEX, static_cast<uint32_t>(b.copyTex.size() - 1)});
    }
    if (ct.on) {                                    // something drawn after the last copy: the picture's last scene is an EFB scene, which can be presented directly
        DrawRec d = base(0);
        d.ublock[UB_MV] = Block(b, 24, 5.f);
        addDraw(dynamic(d, 4));
    }
    CopyDispCmd cd;
    cd.src = EfbRect{0, 0, 640, 480};
    cd.clear.enable = true;
    b.copyDisp.push_back(cd);
    b.cmds.push_back(Cmd{CMD_COPY_DISP, 0});
}
}

// The shape of the game's pictures with a shadow map and with a row of small copies: shadow in a corner -> copy with clear -> scene -> nine 64x64 copies -> scene.
void EfbPicture(CmdBuf& b, bool shadowInside) {
    b.clear();
    b.targets.push_back(SetTargetCmd{640, 480});
    b.cmds.push_back(Cmd{CMD_SET_TARGET, 0});
    const uint32_t proj = Block(b, 16, 1.f), tev = Block(b, 112, 2.f);
    auto draw = [&](int x, int y, int w, int h) {
        DrawRec d;
        d.vsId = 0; d.fsId = 1; d.layoutMask = kLayout; d.texMask = 1; d.tex[0].texId = 1;
        d.rs.depthTest = d.rs.depthWrite = 1; d.rs.blend = 1;
        d.rs.scX = d.exX = static_cast<int16_t>(x); d.rs.scY = d.exY = static_cast<int16_t>(y); d.rs.scW = d.exW = static_cast<int16_t>(w); d.rs.scH = d.exH = static_cast<int16_t>(h);
        d.rs.vpW = 640; d.rs.vpH = 480;
        d.ublock[UB_PROJ] = proj; d.ublock[UB_TEV] = tev; d.ublock[UB_MV] = Block(b, 24, static_cast<float>(b.draws.size()));
        d.vbuf = 1; d.idxCount = 96; d.vtxCount = 64;
        b.draws.push_back(d);
        b.cmds.push_back(Cmd{CMD_DRAW, static_cast<uint32_t>(b.draws.size() - 1)});
    };
    auto copy = [&](uint32_t id, EfbRect src, int dw, int dh, bool clear) {
        CopyTexCmd c;
        c.texId = id; c.src = src; c.dstW = static_cast<uint16_t>(dw); c.dstH = static_cast<uint16_t>(dh);
        for (int i = 0; i < 4; ++i) c.mat[i][i] = 1.f;
        c.clear.enable = clear;
        b.copyTex.push_back(c);
        b.cmds.push_back(Cmd{CMD_COPY_TEX, static_cast<uint32_t>(b.copyTex.size() - 1)});
    };
    for (int i = 0; i < 3; ++i) draw(2, 2, shadowInside ? 476 : 600, 476);
    copy(300, EfbRect{0, 0, 480, 480}, 240, 240, true);
    for (int i = 0; i < 4; ++i) draw(0, 0, 640, 480);
    for (int i = 0; i < 9; ++i) copy(310u + static_cast<uint32_t>(i), EfbRect{static_cast<int16_t>(i * 60), 100, 64, 64}, 64, 64, false);
    for (int i = 0; i < 5; ++i) draw(0, 0, 640, 480);
    CopyDispCmd cd;
    cd.src = EfbRect{0, 0, 640, 480};
    cd.clear.enable = true;
    b.copyDisp.push_back(cd);
    b.cmds.push_back(Cmd{CMD_COPY_DISP, 0});
}
// The game's own shape (Hu3DShadowExec): `views` shadow maps, each drawn without depth into the corner, copied with a clear that leaves depth alone, then the EFB
// filled with a colour by a quad without depth; then the 3D scene. fault 1: a shadow draw writes depth; 2: nothing fills the EFB after the second map.
void GameShadows(CmdBuf& b, int views, int fault) {
    b.clear();
    b.targets.push_back(SetTargetCmd{640, 480});
    b.cmds.push_back(Cmd{CMD_SET_TARGET, 0});
    const uint32_t proj = Block(b, 16, 1.f), tev = Block(b, 112, 2.f);
    auto draw = [&](int x, int y, int w, int h, bool depth, bool cover) {
        DrawRec d;
        d.vsId = 0; d.fsId = 1; d.layoutMask = kLayout; d.texMask = 1; d.tex[0].texId = 1;
        d.rs.depthTest = d.rs.depthWrite = depth ? 1 : 0; d.rs.blend = 0; d.rs.alphaWrite = 0; d.coverCull = cover ? 1 : 0;
        d.rs.scX = d.exX = static_cast<int16_t>(x); d.rs.scY = d.exY = static_cast<int16_t>(y); d.rs.scW = d.exW = static_cast<int16_t>(w); d.rs.scH = d.exH = static_cast<int16_t>(h);
        d.rs.vpW = 640; d.rs.vpH = 480;
        d.ublock[UB_PROJ] = proj; d.ublock[UB_TEV] = tev; d.ublock[UB_MV] = Block(b, 24, static_cast<float>(b.draws.size()));
        d.vbuf = 1; d.idxCount = 96; d.vtxCount = 64;
        b.draws.push_back(d);
        b.cmds.push_back(Cmd{CMD_DRAW, static_cast<uint32_t>(b.draws.size() - 1)});
    };
    for (int v = 0; v < views; ++v) {
        for (int i = 0; i < 3; ++i) draw(2, 2, 380, 380, fault == 1 && v == 0, false);
        CopyTexCmd c;
        c.texId = 300u + static_cast<uint32_t>(v); c.src = EfbRect{0, 0, 384, 384}; c.dstW = c.dstH = 192;
        for (int i = 0; i < 4; ++i) c.mat[i][i] = 1.f;
        c.clear.enable = true; c.clear.depth = false;
        b.copyTex.push_back(c);
        b.cmds.push_back(Cmd{CMD_COPY_TEX, static_cast<uint32_t>(b.copyTex.size() - 1)});
        if (!(fault == 2 && v == 1)) draw(0, 0, 640, 480, false, true);
    }
    for (int i = 0; i < 5; ++i) draw(0, 0, 640, 480, true, false);
    CopyDispCmd cd;
    cd.src = EfbRect{0, 0, 640, 480};
    cd.clear.enable = true;
    b.copyDisp.push_back(cd);
    b.cmds.push_back(Cmd{CMD_COPY_DISP, 0});
}
int main(int argc, char** argv) {
    const int pictures = argc > 1 ? std::atoi(argv[1]) : 20;
    if (const char* e = std::getenv("BENCH_HASH")) g_hash = std::atoi(e) != 0;
    Mp5GxmConfig cfg;
    mp5_gxm_config_defaults(&cfg);
    cfg.perf_log_frames = std::getenv("BENCH_LOG") ? 4 : 1000000;      // BENCH_LOG=1: print the back end's own log lines
    cfg.log = [](const char* l) { if (std::getenv("BENCH_LOG")) std::puts(l); };
    cfg.cache_flush = [](const void*, uint32_t) {};
    static std::string warmPath;
    if (const char* dir = std::getenv("BENCH_WARM")) { warmPath = std::string(dir) + "/x.gxc"; cfg.shader_cache_path = cfg.shader_pack_path = warmPath.c_str(); }
    if (mp5_gxm_init(&cfg) != 0) { std::puts("init failed"); return 1; }
    static CmdBuf setup, pic;
    if (std::getenv("BENCH_WARM")) {      // what the pictures of a scene still make themselves; the sizes one run writes down are made ahead by the next
        for (const char* scene : {"w01dll", "m501dll"}) {
            std::strcpy(gxm::g_scene, scene);
            int turns = 0;
            const uint64_t a = g_patches, ra = g_targets;
            for (int quiet = 0; quiet < 20000 && turns < 5000; ++quiet) if (backend::WarmPending()) { backend::WarmIdle(); ++turns; quiet = 0; }      // (the clock runs 3 us a look)
            const uint64_t c = g_patches, rc = g_targets;
            if (scene[0] == 'w') { Setup(setup); backend::Execute(setup); Picture(pic); }
            for (int k = 0; k < 12; ++k) backend::Execute(pic);
            std::printf("%s: idle: %llu programs, %llu render targets (%d turns); in its pictures: %llu programs, %llu render targets\n", scene, (unsigned long long)(c - a),
                        (unsigned long long)(rc - ra), turns, (unsigned long long)(g_patches - c), (unsigned long long)(g_targets - rc));
        }
        std::strcpy(gxm::g_scene, "enddll");
        for (int k = 0; k < 20 && backend::WarmPending(); ++k) backend::WarmIdle();
        return 0;
    }
    const char* ar = std::getenv("MP5_GXM_ARENA");
    const bool arena = ar && std::atoi(ar) > 0;
    vgx::arena::Reserve(pic, vgx::arena::Get());
    ct.on = std::getenv("BENCH_CONTRACT") != nullptr;
    Setup(setup);
    backend::Execute(setup);
    if (std::getenv("BENCH_EFB")) {
        for (int inside = 1; inside >= 0; --inside) {
            EfbPicture(pic, inside != 0);
            backend::Execute(pic); backend::Execute(pic);
            g_trace.clear();
            backend::Execute(pic);
            std::printf("shadow %s the copied corner:", inside ? "inside" : "outside");
            for (const SceneRec& t : g_trace) std::printf("  [%ux%u %s%s %u draws]", t.w, t.h, t.load ? "LOAD " : "", t.store ? "STORE" : "", t.draws);
            std::puts("");
        }
        for (int k = 0; k < 4; ++k) {
            static const int views[4] = {1, 4, 1, 4}, fault[4] = {0, 0, 1, 2};
            GameShadows(pic, views[k], fault[k]);
            backend::Execute(pic); backend::Execute(pic);
            g_trace.clear();
            backend::Execute(pic);
            std::printf("game, %d shadow map(s)%s:", views[k], fault[k] == 1 ? ", one drawn with depth" : fault[k] == 2 ? ", no fill after the second" : "");
            for (const SceneRec& s : g_trace) std::printf("  [%ux%u %s%s %u draws]", s.w, s.h, s.load ? "LOAD " : "", s.store ? "STORE" : "", s.draws);
            std::puts("");
        }
        return 0;
    }
    Picture(pic);
    g_digest = 1469598103934665603ull;
    g_draws = g_calls = g_scenes = 0;
    if (ct.on) {
        int inPlace = 0;
        for (int i = 0; i < pictures; ++i) {
            if (arena && i % 8 == 3) pic.vtx.reserve(8u << 20);                    // a picture that outgrew its arena
            if (arena && i) { pic.clear(); Picture(pic); }                        // (the picture's arena went to the GPU: the front end writes into the one it got)
            for (uint8_t& v : pic.vtx) v = static_cast<uint8_t>(v + 1 + (arena ? i : 0));   // another picture's vertices
            pic.presentAllowed = i % 8 < 4;                                       // four pictures shown, four not (skipped, or ended early for a CPU read-back)
            inPlace += gxm::ArenaOwns(pic.vtx.data(), 1);
            backend::Execute(pic);
        }
        mp5_gxm_wait_idle();
        const uint64_t panel = ct.panel, ring = ct.ring;
        if (arena) std::printf("%d of %d pictures drawn from their arena (one in eight outgrows it)\n", inPlace, pictures);
        // one blended draw (never sorted or merged) per texture
        static CmdBuf t;
        t.clear();
        t.targets.push_back(SetTargetCmd{640, 480});
        t.cmds.push_back(Cmd{CMD_SET_TARGET, 0});
        const uint32_t uni = Block(t, 16, 1.f), tev = Block(t, 112, 2.f);
        for (int i = 0; i < kTex; ++i) {
            DrawRec d;
            d.vsId = 0; d.fsId = 1; d.layoutMask = kLayout; d.texMask = 1;
            d.tex[0].texId = static_cast<uint32_t>(1 + i);
            d.rs.blend = 1; d.rs.scH = 480; d.rs.vpH = 480;
            d.ublock[UB_PROJ] = uni; d.ublock[UB_TEV] = tev; d.ublock[UB_MV] = Block(t, 24, static_cast<float>(i));
            d.vbuf = 1; d.idxCount = 96; d.vtxCount = 64;
            t.draws.push_back(d);
            t.cmds.push_back(Cmd{CMD_DRAW, static_cast<uint32_t>(i)});
        }
        ct.bound.clear();
        backend::Execute(t);
        uint64_t wrong = 0;
        const size_t first = ct.bound.size() - kTex;                              // (a pending clear may come first)
        for (int i = 0; i < kTex; ++i) if (ct.bound[first + i] != Off(gxm::TexGet(static_cast<uint32_t>(1 + i))->mem.ptr)) ++wrong;
        std::printf("contract: scenes into a buffer the panel may still read %llu | scenes whose vertices changed before the GPU read them %llu | draws with another texture %llu of %d\n",
                    static_cast<unsigned long long>(panel), static_cast<unsigned long long>(ring), static_cast<unsigned long long>(wrong), kTex);
        return panel || ring || wrong ? 1 : 0;
    }
    unsigned reused = 0;
    const void* last[3] = {};
    for (int i = 0; i < pictures; ++i) {
        if (i) { pic.clear(); Picture(pic); }                          // (MP5_GXM_ARENA=1 takes the picture's vertex arena away)
        const void* at = pic.vtx.data();
        if (arena && (at == last[0] || at == last[1] || at == last[2])) ++reused;       // the GPU may still read the arenas of the last three pictures
        last[i % 3] = at;
        backend::Execute(pic);
    }
    if (arena) std::printf("arenas in place: %u of %d pictures wrote into one still in flight\n", reused, pictures);
    std::printf("pictures %d recorded-draws %zu gpu-draws/pic %.1f scenes/pic %.1f sce-calls/pic %.0f digest %016llx\n", pictures, pic.draws.size(),
                static_cast<double>(g_draws) / pictures, static_cast<double>(g_scenes) / pictures, static_cast<double>(g_calls) / pictures,
                static_cast<unsigned long long>(g_hash ? g_digest : 0));
    return 0;
}

// Shared declarations of the GXM back end (namespace vgx::gxm). Not part of the interface to the platform code (that is gxm_backend.h).
#pragma once
#include "gxm_sys.h"
#include "gxm_backend.h"
#include "vgx_cmd.h"
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <atomic>

namespace vgx { namespace gxm {

// ------------------------------------------------------------------------------------------------------------- logging
void Log(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
double NowMs();

// ------------------------------------------------------------------------------------------------------------- config / globals
struct Globals {
    Mp5GxmConfig cfg{};
    bool up = false;
    SceGxmContext* ctx = nullptr;
    SceGxmShaderPatcher* patcher = nullptr;
    int dispW = 960, dispH = 544, rtW = 960, rtH = 544;
    SceGxmMultisampleMode msaa = SCE_GXM_MULTISAMPLE_NONE;
    int dispRect[4] = {0, 0, 960, 544};
    uint64_t frame = 0;          // pictures begun
    uint64_t presented = 0;
};
extern Globals G;

// ------------------------------------------------------------------------------------------------------------- plan + counters (P6)
// The picture's command list as the back end runs it: vgx's list with consecutive opaque draws sorted by pipeline / texture and consecutive compatible draws
// merged into one (idxCount = the sum; 0 = the DrawRec's own). Built once per Execute in vgx_backend_gxm.cpp; the EFB planner looks ahead in it.
struct PlanCmd {
    uint8_t type; uint32_t arg; uint32_t idxCount;
    const uint16_t* idx = nullptr;     // MP5_GXM_MERGE_REBASE: a merged draw's own index list (rebased, already in the frame ring)
};
// MP5_GXM_CPU_SPLIT: where Execute's wall time goes, ms per picture ([gxm-cpu] line). CP_COPY and CP_DISP include their scenes' begin / end.
enum CpuPhase : int { CP_WALL, CP_BEGIN, CP_SHADER, CP_PLAN, CP_ARENA, CP_UPLOAD, CP_COPY, CP_SCENE_BEGIN, CP_SCENE_END, CP_DISP,
                      CP_BUFUP, CP_REG, CP_PATCH, CP_RT, CP_COUNT };   // CP_RT: render targets made (inside copy, or wherever a new size is first asked for); CP_BUFUP: the static buffers' part of CP_UPLOAD; CP_REG: CMD_SHADER; CP_PATCH: the patcher making programs (both inside "draws+efb")
struct PerfCounters {            // per picture (reset by PerfFrameBegin)
    uint32_t draws = 0, drawsSkipped = 0, mergedAway = 0, precomputed = 0, sorted = 0;
    uint32_t scenes = 0, scenesEfb = 0, scenesCopy = 0, scenesDisplay = 0, swaps = 0, copies = 0;
    uint32_t uploads = 0, uploadBytes = 0, bufUploads = 0;
    uint32_t uniV = 0, uniF = 0;  // bytes reserved from the context's uniform rings
    uint32_t stateSets = 0, stateSkipped = 0;
    uint32_t rebased = 0, targetNew = 0, arenaBytes = 0, arenaSkip = 0, bufBytes = 0, shaderRegs = 0, patched = 0, pcMade = 0, rtMade = 0;
    uint32_t depthStores = 0, depthLoads = 0, depthStoresAvoided = 0, copyNoDepth = 0, clearFwd = 0, copyBatched = 0;
    double ph[CP_COUNT] = {};
};
extern PerfCounters PC;
extern bool g_cpuSplit;
struct DrawProf { uint32_t n = 0; double ms[6] = {}; uint32_t pairs = 0, why[10] = {}; double made = 0; };      // sampled draws: look-up, render state, uniform values, programs + uniform upload, textures, submit
extern DrawProf g_drawProf;
inline double CpT() { return g_cpuSplit ? NowMs() : 0.0; }
inline void CpAdd(CpuPhase p, double t0) { if (g_cpuSplit) PC.ph[p] += NowMs() - t0; }
extern uint32_t g_totalSwaps, g_totalCopies;
enum SceneKind : uint8_t { SK_EFB = 0, SK_COPY = 1, SK_DISPLAY = 2 };
// gxm_perf.cpp
void PerfInit(const Mp5GxmConfig& cfg);
void PerfShutdown();
bool PerfOn();
void PerfFrameBegin();                                   // start of Execute
void PerfFrameEnd(double cpuMs);                         // end of Execute: logs every perf_log_frames pictures
void PerfPoll();                                         // look at the outstanding scene notifications (cheap; call often)
void PerfWatchStart();                                   // Vita: a thread that polls while scenes are outstanding, so GPU times are not upper bounds
void PerfWatchStop();
void PerfHold(bool on);                                  // no completion is processed while held (short, no logging inside)
volatile uint32_t* PerfNoteWord(uint32_t& expected);     // a zeroed notification word for the next non-final scene (nullptr when perf is off / none free)
void PerfSceneSubmitted(SceneKind kind, bool finalOfFrame, volatile uint32_t* word, uint32_t expected, volatile uint32_t* vtxWord, uint32_t vtxExpected);
volatile uint32_t* PerfVtxWord(uint32_t& expected);      // the word the scene's vertex half sets (nullptr unless MP5_GXM_SCENELOG, on in test builds)
void PerfNoteUniform(bool vertex, uint32_t bytes);
void PerfInfoFill(Mp5GxmInfo& o);
uint32_t PerfSuggestedRingKb(bool vertex);               // measured peak per-frame need x frames in flight (0 = none measured yet)
void PerfSizingLoad(const char* path);
void PerfSizingSave();
uint32_t PerfSizingKb(bool vertex);                      // value read from the sizing file (0 = none)
volatile uint32_t* PerfVtxWordBase();
volatile uint32_t* PerfWordBase();                       // gxm_core.cpp: where the perf notification words live
unsigned PerfWordCount();
void WaitCounters(Mp5GxmWait& o);                        // tk_prof wait counters (gxm_core.cpp)
float GpuWaitMs();                                       // render thread's wait for the oldest frame in flight (last picture)

// ------------------------------------------------------------------------------------------------------------- memory (gxm_mem.cpp)
// Two big GPU-mapped blocks carved by an offset allocator: CDRAM (fast for the GPU, CPU writes are slow-ish write-combined: textures, render
// targets, display buffers) and LPDDR (uncached CPU-visible: static vertex/index buffers, rings). Frees are deferred kFreeLag pictures so that a
// frame still in flight on the GPU never loses memory it reads.
enum PoolKind : uint8_t { POOL_CDRAM = 0, POOL_LPDDR = 1, POOL_COUNT };
struct Mem {
    void* ptr = nullptr;
    uint32_t off = 0, size = 0;
    uint8_t pool = 0;
    uint8_t bin = 0;                 // gxm_mem.cpp: the size class it goes back to, + 1 (0: the offset map)
    explicit operator bool() const { return ptr != nullptr; }
};
constexpr unsigned kFramesInFlight = 3;
constexpr unsigned kFreeLag = kFramesInFlight + 1;
bool MemInit(uint32_t cdramMb, uint32_t lpddrMb);
void MemShutdown();
bool MemAlloc(PoolKind pool, size_t size, size_t align, Mem& out);   // falls back CDRAM -> LPDDR (never the other way) when allowed by `fallback`
void MemFreeLater(Mem& m);                                           // queued under the current frame number
void MemFreeNow(Mem& m);
void MemCollect(uint64_t completedFrame);                            // release everything freed under frames <= completedFrame - kFreeLag
void MemStats(uint32_t& cdramUsedKb, uint32_t& lpddrUsedKb, uint32_t& cdramFreeKb);
uint32_t MemLargestFreeKb(PoolKind pool);                            // the biggest contiguous free block (fragmentation check before a swap)
// MP5_GXM_ARENA=1: the front end's vertex arenas live in cached main memory that is mapped for the GPU. The picture's vertices are drawn from where the front end
// wrote them: no copy, one cache write-back per picture. An arena the GPU may still read is not given back to the front end: Execute swaps it for the one this
// frame slot used three pictures ago (its fence has been waited for). Off (default) or without a write-back call: the copy into the frame ring.
void ArenaInit();
void ArenaShutdown();
bool ArenaOwns(const void* p, size_t bytes);
void ArenaFlush(const void* p, size_t bytes);
void ArenaRecycle(NoInitBytes& v, unsigned slot);
void ArenaRestore(NoInitBytes& v);           // a picture too big for an arena moved its buffer to the heap: when a later one fits again, the buffer gets the arena back
void BigCopy(void* dst, const void* src, size_t bytes, const uint32_t* want = nullptr);   // want: which KBs, 32 to a word (null: all)
               // cached memory -> memory the GPU reads, shared with a helper thread when it is large
float BigCopyShare();                                                // per cent of the large copies' pieces that the helper made since the last call
void CopyBench();                                                    // MP5_GXM_COPYBENCH=1: one log block with the speed of every way to hand memory to the GPU
unsigned FrameSlot();                                                // this picture's slot (0 .. kFramesInFlight - 1)
// USSE memory for the shader patcher (vertex / fragment): mapped separately.
void* UsseAlloc(bool fragment, uint32_t size, uint32_t& offset);

// ------------------------------------------------------------------------------------------------------------- shaders (gxm_shader.cpp)
struct UniformSlot {            // where one vgx block lands in a stage's default uniform buffer
    int16_t wordOffset = -1;    // resource index (in 32-bit words) of the parameter in the default uniform buffer; -1 = shader lacks it
    uint16_t rows = 0;          // vec4 rows the compiled program really has (array size, clamped to the declared size)
    bool half = false;          // F16 parameter: values are converted on copy
};
enum : int { US_PROJ, US_MV, US_TM, US_PTM, US_PAL, US_LT, US_TEV, US_COUNT };
inline uint16_t NextShaderUid() { static uint16_t n = 0; if (++n == 0) n = 1; return n; }   // (render thread; a run makes well under a thousand programs)
struct Shader {                 // one compiled vgx shader (vertex or fragment)
    const SceGxmProgram* prog = nullptr;
    SceGxmShaderPatcherId id = nullptr;
    bool fragment = false;
    uint16_t vgxId = 0xFFFF;
    uint16_t uid = NextShaderUid();      // names the program in the pipeline caches: never changes (vgxId does, when the game asks for a program made ahead)
    uint32_t uniformBytes = 0;           // size of the default uniform buffer
    UniformSlot slot[US_COUNT];
    int8_t samplerUnit[8];               // fragment: texture unit of u_texN, -1 = unused
    // vertex: attribute register of each AT_* location, -1 = the shader does not read it
    int16_t attrReg[AT_COUNT];
    uint32_t attrNeed = 0;               // bit per AT_*
    // CPU shadow of the default uniform buffer (what the last draw with this program left there), copied to the ring when anything changed
    std::vector<uint32_t> shadow;
    uint32_t applied[UB_COUNT];          // last offsets into CmdBuf::uni applied (kNoBlock = none): the dedupe of vgx's draw loop
    uint64_t lastBufStamp = 0;           // which CmdBuf the offsets belong to (offsets are meaningless across buffers)
    bool failed = false;
    // a failed program stays visible (draws are dropped and counted) but is retried: only a patcher / registration failure is transient
    bool retryable = false;
    uint8_t tries = 0;
    uint64_t retryAt = 0;                // G.frame from which the next retry may run
    std::string failText;                // the vgx text, kept only while a retry is possible
    bool hasDiscard = false;             // fragment: the text has `discard` (alpha test): not sorted with the opaque draws
    // copied from the vgx ShaderSource (which the front end owns): declared sizes and the gather tables of GXV_FS_REGS / GXV_VS_LT_REGS
    int16_t util[8];                     // utility shaders: word offsets of u_a..u_h (vec4 each), -1 = absent
    int8_t srcUnit = -1;                 // utility shaders: texture unit of u_src
    uint8_t nMv = 0, nTm = 0, nPtm = 0, nPal = 0, nLt = 0, nTev = 28, texMask = 0;
    bool tevGather = false, ltGather = false;
    uint8_t tevSrc[32] = {}, ltSrc[44] = {};
    // Smart async shader priority & stand-in metadata (Galaxy/Melee pattern)
    bool pending = false;                // true while queued/compiling on mp5_gxm_shc
    uint64_t standInStamp = 0;           // gxm_draw.cpp: (picture + 1, vs) this fragment shader was last recorded under as a stand-in
    uint64_t cacheHash = 0;             // XXH64 hash of GLSL text for priority lookup
    std::atomic<uint32_t> pendingAsks{0};
    std::atomic<uint32_t> pendingLastMs{0};
};
bool ShaderInit(const Mp5GxmConfig& cfg);
void ShaderShutdown();
// Compile (or load from pack / cache) a shader whose text is vgx's GLSL ES 1.0 text. nullptr on failure (draws using it are skipped).
// A program that failed is still returned (Shader::failed set; draws using it are dropped and counted) so ShaderRetry can bring it back later.
Shader* ShaderGet(const ShaderSource& src);
// Pre-warm: the pack / card-cache program with this text hash, registered before the game asks for it (ShaderGet then takes it over). nullptr if
// neither file has it; nothing is ever compiled here.
Shader* ShaderPreload(bool fragment, uint64_t hash);
void ShaderSceneName(char (&out)[64]);   // the overlay the game is in (set by the module table)
bool ShaderRetry(Shader* sh);          // re-attempt a failed, retryable program (throttled); true when it is usable now
void ShaderNotePendingDraw(Shader* sh); // bump lock-free ask count + timestamp for priority compile queue
void ShaderDrainCompleted(double budgetMs = 4.0); // sliced drain of completed async shaders (0 = unlimited)
Shader* ShaderGetUtility(const char* name, bool fragment, const char* glslText);   // the back end's own shaders (copy, clear, present)
int ShaderExportPack(const char* path);   // pack + card cache entries -> one pack file stamped with this build's ABI (harvest mode)
int ShaderPrecompileDump(const char* path, void (*progress)(uint32_t done, uint32_t total));
void ShaderStats(uint32_t& compiled, uint32_t& fromCache, uint32_t& fromPack, uint32_t& failed);
// Pack / cache file format (see DESIGN.md "Shader cache"): little-endian, 'MP5G' magic.
constexpr uint32_t kCacheMagic = 0x4735504Du;   // "MP5G"
constexpr uint32_t kCacheVersion = 2;   // 2: vertex shaders compiled at full precision (1 compiled both stages with fast precision)
uint64_t ShaderHash(bool fragment, const char* text, size_t len);

// ------------------------------------------------------------------------------------------------------------- core (gxm_core.cpp)
struct RenderTargetPool;
struct Surface {                // an offscreen colour target also usable as a texture
    Mem mem;
    SceGxmColorSurface cs;
    SceGxmRenderTarget* rt = nullptr;
    SceGxmTexture tex;
    SceGxmSyncObject* sync = nullptr;
    int w = 0, h = 0, stride = 0;
    bool swizzled = false;      // rendered and sampled twiddled: the only layout the sampler can wrap (SurfaceSetNextRepeat)
};
bool CoreInit(const Mp5GxmConfig& cfg);
void CoreShutdown();
void CoreBeginFrame();                                   // waits for the oldest frame in flight, rotates rings
void CoreSceneChanged(const char* name);                 // the game entered another overlay (any thread): the MSAA choice is made per scene
void CoreIdleScene();                                    // between pictures: a scene the game has entered already gets its MSAA level now (its programs are made for that level)
bool CoreRtWarm(int w, int h, unsigned count, bool efb);  // `count` render targets of this size: makes one that is missing (true); false: all there, or refused
bool CorePatcherRoom();                                  // the shader patcher has room for programs made ahead
void EfbDepthLost();                                     // the EFB depth memory was re-described: nothing in it may be read (gxm_efb.cpp)
uint8_t* RingAlloc(size_t bytes, size_t align, uint32_t& gpuOffset);   // per-frame dynamic memory (vertices, indices); nullptr when exhausted
void* RingBase();
bool SceneBegin(bool loadDepth, bool storeDepth);        // begins a scene on the EFB (colour is always loaded by the tile engine; depth load / store as asked); false if the GPU refused
void SceneEnd(bool finalOfFrame);
bool SceneOpen();
volatile uint32_t* ReadbackWord(unsigned i);                 // readback1: a notification word of the CPU read-back of an EFB copy (i < 64)
bool SceneEndNotify(volatile uint32_t* word, uint32_t value); // readback1: end the open scene; the GPU writes `value` to `word` when it is done
void CpuRbFlush();                                            // readback1: after the picture's scenes: wait for each marked copy, read its surface, write the guest buffer (gxm_efb.cpp)
bool SurfaceCreate(Surface& s, int w, int h);            // linear A8B8G8R8 render target + texture view
void SurfaceDestroy(Surface& s);
bool SceneBeginSurface(Surface& s);                      // a scene on an offscreen colour surface (no depth surface unless the GPU refuses that)
bool EfbSwapColorTo(Surface& out);                       // hand the EFB's colour buffer to `out` (a copy target) and give the EFB a fresh one; false (nothing changed) when none is free
bool EfbSpareFits();                                     // a fresh EFB colour buffer can be allocated now
int  MsaaActive();                                       // 1, 2 or 4
void DisplayBegin();                                     // scene on the next display buffer
void DisplayEndAndQueue();                               // end it and put it on the display queue
void DisplayRequeueLast();
void WaitIdle();
SceGxmColorSurface* EfbColor();
const SceGxmTexture* EfbTexture();                       // the EFB colour as a texture (valid after its scene ended)
int EfbW();
int EfbH();
void EfbCreate(int efbW, int efbH);                       // CMD_SET_TARGET: guest EFB size (coordinates of rects / viewports); render size stays rtW x rtH
void NoteDrawCounts(uint32_t draws, uint32_t skipped);
void CoreInfo(Mp5GxmInfo& out);

// ------------------------------------------------------------------------------------------------------------- textures (gxm_tex.cpp)
struct Tex {
    SceGxmTexture gxm;                 // base descriptor (sampler state is patched on a copy per draw)
    Mem mem;
    uint16_t w = 0, h = 0;
    uint8_t levels = 1;
    uint8_t format = 0;
    bool swizzled = false, hasMips = false, valid = false;
    Surface* surf = nullptr;           // EFB-copy destination: the surface view (owned)
    uint64_t lastFrame = 0;
    // the descriptor as the last draw had it bound (wrap, filter, LOD bias on a copy of drawnBase), so that the next bind with the same bits only copies it
    SceGxmTexture drawn, drawnBase;
    uint32_t drawnBits = 0;
    bool drawnOk = false;
};
void TexUploadCmd(const vgx::TexUpload& u);
void TexFree(uint32_t id);
Tex* TexGet(uint32_t id);
Tex* TexCreateTarget(uint32_t id, int w, int h);   // (re)allocates id as an EFB-copy destination
Surface* TexCreateTargetStack(const uint32_t* ids, const int* hs, int n, int w);   // one linear surface holding n copy textures of the same width below each other; nullptr: no memory
Tex* TexSwapTarget(uint32_t id);                   // id becomes the EFB's colour buffer itself (swap instead of copy); nullptr (nothing changed) when no spare buffer fits
void TexShutdown();
const SceGxmTexture* TexWhite();

// ------------------------------------------------------------------------------------------------------------- drawing (gxm_draw.cpp)
void DrawInit();
void DrawShutdown();
void DrawFrameBegin(const CmdBuf& buf);        // copies the picture's vertex / index arenas into the ring
void DrawFrameEnd(CmdBuf& buf);                // the picture is recorded: its vertex arena stays with the GPU, `buf` gets a free one (MP5_GXM_ARENA=1)
void Draw(const CmdBuf& buf, const DrawRec& r, uint32_t idxCountOverride = 0, const uint16_t* idxData = nullptr);
bool DrawsMergeable(const CmdBuf& buf, const DrawRec& a, uint32_t aIdxCount, const DrawRec& b);   // b follows a (a drawn with aIdxCount indices): one sceGxmDraw over both index ranges draws the same pixels
int DrawPairDiffers(const CmdBuf& buf, const DrawRec& a, const DrawRec& b);    // log only: the first thing that keeps two neighbours from being one draw ([gxm-draw] in gxm_perf.cpp)
bool DrawsSameState(const CmdBuf& buf, const DrawRec& a, const DrawRec& b);   // everything but the vertex / index offsets is equal
int32_t DrawRebaseDelta(const CmdBuf& buf, const DrawRec& head, const DrawRec& b);   // what to add to b's indices to draw them from head's vertex base; -1 = cannot
uint16_t* DrawIdxScratch(size_t count);        // u16 space in the frame ring (nullptr when it is full)
bool DrawSortable(const CmdBuf& buf, const DrawRec& r);                        // opaque, depth tested and written, no alpha test: may be reordered among its neighbours
void DrawSortKey(const DrawRec& r, uint64_t out[2]);
void BufUploadCmd(const vgx::BufUpload& b);
void BufFree(uint32_t id);
bool WarmWaiting();                            // programs of the scene being loaded are still to be made (WarmIdleStep)
void WarmNoteRt(int w, int h, unsigned count, bool efb);   // the current scene uses that many render targets of this size
extern uint16_t g_warmSerial;                  // another number for every scene entered
void WarmIdleStep();                           // nothing to draw: make one of them
void ProgramWarm(const CmdBuf& buf, uint16_t vsId, uint16_t fsId);
void MsaaPrep(int mode);                        // mode >= 0: every EFB program the draws ask for is also patched for this multisample mode, a few per picture; -1: off
void MsaaPrepPicture();                        // a new picture begins (its budget)
bool MsaaPrepDone();                           // the last picture asked for nothing that was not there
void VariantWarm(const CmdBuf& buf, const VariantCmd& v);
void SetEfbRenderState();                      // viewport/scissor/state invalidation after a scene begins
void InvalidateState();
void ScissorMaskBegin();                       // a new EFB scene: the mask passes everything
void ScissorMaskWant(const int c[4]);          // inclusive render-target rectangle of the next draw
void ScissorMaskRestore();                     // make the mask full again (scene end, the back end's own quads)
struct UtilQuad {                // one rectangle drawn with the back end's own shaders (EFB copy, display present, clear)
    Shader* vs = nullptr;
    Shader* fs = nullptr;
    int tw = 0, th = 0;          // size of the target (viewport 0,0,tw,th; NDC maps onto it)
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;   // rectangle in target pixels, y down (row 0 = top)
    float z = 0;                 // vertex depth (clear)
    float uv[4] = {0, 0, 1, 1};  // u0 v0 u1 v1 of the source texture
    const SceGxmTexture* src = nullptr;
    bool linear = true;
    float vsU[2][4] = {};        // u_a, u_b of the vertex stage
    float fsU[8][4] = {};        // u_a..u_h of the fragment stage
    unsigned fsUCount = 0;
    bool msaa = false;           // target is the multisampled EFB
    bool colorMask = true, alphaMask = true;
    bool depthWrite = false, depthAlways = true;
    bool blend = false;
};
void DrawPipelineCounts(uint32_t& vertex, uint32_t& fragment);
void UtilInit();
void DrawUtilQuad(const UtilQuad& q);
void RegisterShaderSource(const ShaderSource* s);   // CMD_SHADER
Shader* UtilVs(); Shader* UtilFsCopy(); Shader* UtilFsPlain(); Shader* UtilFsColor();

// ------------------------------------------------------------------------------------------------------------- EFB copies (gxm_efb.cpp)
void CopyTex(const CmdBuf& buf, const CopyTexCmd& c, size_t cmdIndex);
void CopyDisp(const CmdBuf& buf, const CopyDispCmd& c, size_t cmdIndex);
void EfbSetPlan(const CmdBuf& buf, const PlanCmd* cmds, size_t n);   // the commands this picture will run (look-ahead for depth store/load and swaps)
void EfbBeginIfNeeded(const CmdBuf& buf, size_t cmdIndex);   // opens the EFB scene before a draw / clear (cmdIndex indexes the plan)
void EfbEndScene();
void EfbSetTarget(const SetTargetCmd& t);
void EfbPresent(const CmdBuf& buf);
void EfbShutdown();
void EfbSchedulePendingClear(const ClearSpec& c, const EfbRect& r);
bool EfbHasPendingClear();
bool EfbSceneFailed();

} } // namespace vgx::gxm

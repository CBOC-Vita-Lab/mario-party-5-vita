// EFB handling: the EFB scene (one render target, MSAA 2x resolved when stored), scene splits at EFB copies, the copy-to-texture pass, the copy to the display
// (letterboxed, bilinear) and the clears that GX attaches to copies.
//
// P6 planning (the picture's command list is complete before it runs, so every decision looks ahead):
//  * depth: a scene force-LOADS depth only when one of its draws reads it and the EFB holds live depth; it force-STORES depth only when one of its draws or
//    its clear writes it and a later scene of the picture (or the next picture, when the display copy does not clear depth) reads it before a whole clear.
//    A scene that touches no depth neither loads nor stores (the buffer's memory keeps its content for a later scene).
//  * swap instead of copy: a whole-EFB 1:1 colour copy whose own clear then covers the whole EFB hands the EFB's colour buffer to the texture and continues
//    in a fresh buffer: no copy pass, no extra scene.
//  * copy targets are drawn without a depth surface (gxm_core.cpp).
//  * colour is always loaded/stored by the tile engine; there is never a colour load skip (retail GXM refuses it with 0x805B0000).
#include "../include/port/test_env.h"
#include "gxm_internal.h"
#include <algorithm>
#include "vgx_cpucopy.h"

extern "C" void gxglue_picture_tag(uint32_t* flags, void** ptr) __attribute__((weak));   // gx_glue.cpp: the tag of the picture being presented (bit 0: wide, E3)
extern "C" int port_present_pillar_style(void) __attribute__((weak));                      // runtime/widescreen.c
extern "C" int mp5s_zoom_pct(void) __attribute__((weak));                                  // config/mp5_settings.c: screen zoom % (100 default, 95..120)
namespace vgx { namespace gxm {
bool DisplayCanDirectPresent();
void DisplayPresentEfbDirect();
void SceneSetDisplayEligible(bool on);
void SceneSetValidRegion(int xMin, int yMin, int xMax, int yMax);
void SceneClearValidRegion();
Shader* ShaderPeek(bool fragment, uint16_t id);
Shader* UtilFsPassthrough();
namespace {
int g_directDispMode = -1;
bool DirectDispOn() {
    if (g_directDispMode < 0) {
        g_directDispMode = 1;
        if (const char* e = MP5_TEST_ENV("MP5_GXM_DIRECT_DISP")) g_directDispMode = std::atoi(e) != 0 ? 1 : 0;
    }
    return g_directDispMode != 0;
}
const CmdBuf* g_buf = nullptr;
const PlanCmd* g_cmds = nullptr;
size_t g_n = 0;

bool g_open = false;          // an EFB scene is open
bool g_failed = false;        // sceGxmBeginScene refused: draws are dropped until the next attempt
bool g_hasContent = false;    // the EFB has held a picture (false only before the first scene: it then starts black, depth far)
bool g_depthLive = false;     // the EFB's depth memory holds depth a later scene may read
bool g_sceneWrites = false, g_sceneStores = false;
bool g_pendingClear = false;
ClearSpec g_clear;
EfbRect g_clearRect;
bool g_pendingClear2 = false; // clear forwarding: the copy's own clear, drawn after the forwarded whole one when their values differ
ClearSpec g_clear2;
EfbRect g_clearRect2;
size_t g_fwdAt = static_cast<size_t>(-1);   // the open scene's clear is forwarded: plan index of the copy that ends it (see ForwardCopy)
ClearSpec g_fwdClear;
size_t g_batchFirst = 1, g_batchLast = 0;     // plan indices whose copies the scene of the first one has already made
bool g_warnedDepth = false, g_warnedAtlas = false;
int g_swapMode = -1;          // 1 on, 0 off

bool WholeEfb(const EfbRect& r) { return r.x <= 0 && r.y <= 0 && r.w >= EfbW() && r.h >= EfbH(); }
bool ClearsDepthWhole(const ClearSpec& c, bool elided, const EfbRect& r) { return c.enable && !elided && c.depth && WholeEfb(r); }

// a copy that really ends the EFB scene (a pass over the EFB into a texture)
bool Splits(const CopyTexCmd& c) { return !c.skip && !c.depth && !c.fromPass && !c.srcTex && !c.dstTexW && c.dstW && c.dstH; }

struct SceneUse {
    bool reads = false, writes = false;
    bool hasRect = false;
    int x0 = 0, y0 = 0, x1 = -1, y1 = -1;
};
// What the scene that starts at plan index `idx` does to depth and its union scissor/clear bounding box in RT pixels.
SceneUse ScanScene(size_t idx) {
    SceneUse u;
    const int ew = EfbW(), eh = EfbH();
    const float sx = ew > 0 ? static_cast<float>(G.rtW) / static_cast<float>(ew) : 0.f;
    const float sy = eh > 0 ? static_cast<float>(G.rtH) / static_cast<float>(eh) : 0.f;
    auto addRect = [&](int rx, int ry, int rw, int rh) {
        if (rw <= 0 || rh <= 0 || ew <= 0 || eh <= 0 || G.rtW <= 0 || G.rtH <= 0) return;
        const int a0 = std::max(0, static_cast<int>(rx * sx));
        const int b0 = std::max(0, static_cast<int>(ry * sy));
        const int a1 = std::min(G.rtW - 1, static_cast<int>((rx + rw) * sx + 0.5f));
        const int b1 = std::min(G.rtH - 1, static_cast<int>((ry + rh) * sy + 0.5f));
        if (a1 < a0 || b1 < b0) return;
        if (!u.hasRect) { u.x0 = a0; u.y0 = b0; u.x1 = a1; u.y1 = b1; u.hasRect = true; }
        else { u.x0 = std::min(u.x0, a0); u.y0 = std::min(u.y0, b0); u.x1 = std::max(u.x1, a1); u.y1 = std::max(u.y1, b1); }
    };
    if (g_pendingClear && (g_clear.color || g_clear.alpha || g_clear.depth)) {
        if (g_clearRect.w <= 0 || g_clearRect.h <= 0) addRect(0, 0, ew, eh);
        else addRect(g_clearRect.x, g_clearRect.y, g_clearRect.w, g_clearRect.h);
    }
    for (size_t i = idx; i < g_n; ++i) {
        const PlanCmd& p = g_cmds[i];
        if (p.type == CMD_DRAW) {
            const RenderState& rs = g_buf->draws[p.arg].rs;
            addRect(rs.scX, rs.scY, rs.scW, rs.scH);
            if (!rs.depthTest) continue;
            if (rs.depthFunc == CMP_ALWAYS && !rs.depthWrite) continue;
            u.reads = true;
            if (rs.depthWrite) u.writes = true;
        } else if (p.type == CMD_COPY_TEX) {
            const CopyTexCmd& c = g_buf->copyTex[p.arg];
            if (Splits(c)) break;
            if (c.clear.enable && !c.clearElided) {
                if (c.clear.color || c.clear.alpha || c.clear.depth) {
                    if (c.src.w <= 0 || c.src.h <= 0) addRect(0, 0, ew, eh);
                    else addRect(c.src.x, c.src.y, c.src.w, c.src.h);
                }
                if (c.clear.depth) { u.writes = true; if (!WholeEfb(c.src)) u.reads = true; }   // an in-scene clear (a copy that only clears)
            }
        } else if (p.type == CMD_COPY_DISP || p.type == CMD_SET_TARGET) break;
    }
    return u;
}

// Does this draw overwrite the whole EFB's colour (needAlpha: and alpha), whatever was there?
bool CoversWholeEfb(const DrawRec& d, bool needAlpha) {
    const int ew = EfbW(), eh = EfbH();
    const RenderState& rs = d.rs;
    if (!(d.cover || d.coverCull) || d.idxCount == 0 || d.stOp) return false;      // (coverCull: a rectangle whose cull mode keeps it)
    if (rs.blend || !rs.colorWrite || (needAlpha && !rs.alphaWrite)) return false;
    if (rs.depthTest && rs.depthFunc != CMP_ALWAYS) return false;
    if (!needAlpha && rs.depthTest && rs.depthWrite) return false;
    if (d.exX > 0 || d.exY > 0 || d.exX + d.exW < ew || d.exY + d.exH < eh) return false;
    if (rs.scX > 0 || rs.scY > 0 || rs.scX + rs.scW < ew || rs.scY + rs.scH < eh) return false;
    const Shader* fs = ShaderPeek(true, d.fsId);
    const Shader* vs = ShaderPeek(false, d.vsId);
    return fs && vs && !fs->failed && !vs->failed && !fs->hasDiscard;
}
// Does the next EFB-touching command after `cmdIndex` completely overwrite the whole EFB colour before anything reads it?
bool NextDrawCoversWholeEfb(size_t cmdIndex, bool needAlpha = true) {
    if (!g_buf || !g_cmds) return false;
    for (size_t i = cmdIndex + 1; i < g_n; ++i) {
        const PlanCmd& p = g_cmds[i];
        if (p.type == CMD_DRAW) return CoversWholeEfb(g_buf->draws[p.arg], needAlpha);
        if (p.type == CMD_COPY_TEX) {
            const CopyTexCmd& ct = g_buf->copyTex[p.arg];
            if (Splits(ct) && !ct.fill) return false;
            return ct.clear.enable && !ct.clearElided && ct.clear.color && ct.clear.alpha && WholeEfb(ct.src);
        }
        if (p.type == CMD_COPY_DISP || p.type == CMD_PRESENT || p.type == CMD_SET_TARGET) return false;
    }
    return false;
}

// Clear forwarding (MP5_GXM_CLEARFWD=0 off). The game's shadow map: the picture starts with a whole clear, the shadow is drawn into a corner of the EFB, copied to
// a texture, the copy clears that corner, and the 3D scene follows. Nothing of the first scene is left but the clear, so the second scene can begin with that
// whole clear again: no depth store and load (4 MB each at 2x), no colour load, and the first scene only runs the corner's tiles.
// Returns the plan index of the copy that ends the scene starting at `idx` when all of that holds, else size_t(-1).
size_t ForwardCopy(size_t idx) {
    static const bool on = [] { const char* e = MP5_TEST_ENV("MP5_GXM_CLEARFWD"); return !e || std::atoi(e) != 0; }();
    constexpr size_t kNo = static_cast<size_t>(-1);
    if (!on || !g_pendingClear || g_pendingClear2 || !(g_clear.color && g_clear.depth) || !WholeEfb(g_clearRect)) return kNo;
    bool coverAfter = false, coverAlpha = false;       // a draw of the scene filled the whole EFB: the next scene must begin with one that does too
    size_t j = idx;
    for (; j < g_n; ++j) {
        const PlanCmd& p = g_cmds[j];
        if (p.type == CMD_COPY_TEX) break;
        if (p.type == CMD_COPY_DISP || p.type == CMD_SET_TARGET) return kNo;
    }
    if (j >= g_n) return kNo;
    const CopyTexCmd& c = g_buf->copyTex[g_cmds[j].arg];
    // What the scene leaves inside the copied rectangle must be wiped by the copy's clear, plane by plane, where the scene wrote the plane at all. (The shadow
    // map is drawn without depth, and its copy then clears none: asking for a depth clear kept this from ever happening on the console.)
    if (!Splits(c) || !c.clear.enable || c.clearElided || !c.clear.color || (c.clear.alpha && !g_clear.alpha)) return kNo;
    if (c.src.w <= 0 || c.src.h <= 0 || c.src.x < 0 || c.src.y < 0 || WholeEfb(c.src)) return kNo;
    for (size_t i = idx; i < j; ++i) {
        if (g_cmds[i].type != CMD_DRAW) continue;
        const DrawRec& d = g_buf->draws[g_cmds[i].arg];
        if (d.exW <= 0 || d.exH <= 0) continue;
        if ((d.rs.alphaWrite && !c.clear.alpha) || (d.rs.depthTest && d.rs.depthWrite && !c.clear.depth)) return kNo;
        if (d.exX < c.src.x || d.exY < c.src.y || d.exX + d.exW > c.src.x + c.src.w || d.exY + d.exH > c.src.y + c.src.h) {
            // several views, a shadow map each (m506: four): the game fills the EFB with a colour after each map, before the next one
            if (!CoversWholeEfb(d, false)) return kNo;
            coverAfter = true; coverAlpha = coverAlpha || d.rs.alphaWrite;
        }
    }
    if (coverAfter && !NextDrawCoversWholeEfb(j, coverAlpha)) return kNo;
    return j;
}

// Does the scene starting at `idx` run straight to CMD_COPY_DISP (with present allowed)?
bool SceneEndsAtPresent(size_t idx) {
    if (!g_buf || !g_buf->presentAllowed) return false;
    for (size_t i = idx; i < g_n; ++i) {
        const PlanCmd& p = g_cmds[i];
        if (p.type == CMD_COPY_TEX && Splits(g_buf->copyTex[p.arg])) return false;
        if (p.type == CMD_SET_TARGET) return false;
        if (p.type == CMD_COPY_DISP) return true;
    }
    return false;
}

// Does anything after the scene that starts at `idx` read the depth it leaves?
bool DepthStoreNeeded(size_t idx) {
    size_t i = idx;
    for (;;) {
        for (; i < g_n; ++i) {                                  // the scene's end
            const PlanCmd& p = g_cmds[i];
            if (p.type == CMD_COPY_TEX && Splits(g_buf->copyTex[p.arg])) break;
            if (p.type == CMD_COPY_DISP || p.type == CMD_SET_TARGET) break;
        }
        if (i >= g_n) return true;                              // the list ends inside the picture: the next list continues it
        const PlanCmd& p = g_cmds[i];
        if (p.type == CMD_SET_TARGET) return false;             // the EFB is re-made
        if (p.type == CMD_COPY_DISP) {
            if (!g_buf->presentAllowed) return true;
            const CopyDispCmd& d = g_buf->copyDisp[p.arg];
            return !ClearsDepthWhole(d.clear, d.clearElided, d.src);   // the next picture starts clean when the display copy clears depth
        }
        const CopyTexCmd& c = g_buf->copyTex[p.arg];
        if (ClearsDepthWhole(c.clear, c.clearElided, c.src)) return false;
        for (++i; i < g_n; ++i) {                               // the next scene: does it read depth before a whole clear?
            const PlanCmd& q = g_cmds[i];
            if (q.type == CMD_DRAW) {
                const RenderState& rs = g_buf->draws[q.arg].rs;
                if (rs.depthTest && !(rs.depthFunc == CMP_ALWAYS && !rs.depthWrite)) return true;
            } else if (q.type == CMD_COPY_TEX) {
                const CopyTexCmd& d = g_buf->copyTex[q.arg];
                if (Splits(d)) break;
                if (ClearsDepthWhole(d.clear, d.clearElided, d.src)) return false;
            } else if (q.type == CMD_COPY_DISP || q.type == CMD_SET_TARGET) break;
        }
    }
}

void DrawClear(const ClearSpec& g_clear, const EfbRect& g_clearRect) {
    if (!(g_clear.color || g_clear.alpha || g_clear.depth)) return;
    const float sx = static_cast<float>(G.rtW) / EfbW(), sy = static_cast<float>(G.rtH) / EfbH();
    UtilQuad q;
    q.vs = UtilVs(); q.fs = UtilFsColor();
    q.tw = G.rtW; q.th = G.rtH;
    EfbRect r = g_clearRect;
    if (r.w <= 0 || r.h <= 0) r = EfbRect{0, 0, static_cast<int16_t>(EfbW()), static_cast<int16_t>(EfbH())};
    q.x0 = r.x * sx; q.y0 = r.y * sy; q.x1 = (r.x + r.w) * sx; q.y1 = (r.y + r.h) * sy;
    q.z = g_clear.depth ? g_clear.z : 0.f;
    std::memcpy(q.fsU[0], g_clear.rgba, 16);
    q.fsUCount = 1;
    q.msaa = true;
    q.colorMask = g_clear.color; q.alphaMask = g_clear.alpha;
    // test builds: MP5_PROBE_CLEAR=1 clears every picture to magenta (magenta on screen = scenes and the display work, the draws do not)
    static const bool probe = [] { const char* e = MP5_TEST_ENV("MP5_PROBE_CLEAR"); return e && std::atoi(e) != 0; }();
    if (probe) { q.fsU[0][0] = 1.f; q.fsU[0][1] = 0.f; q.fsU[0][2] = 1.f; q.colorMask = q.alphaMask = true; }
    q.depthAlways = true; q.depthWrite = g_clear.depth;
    DrawUtilQuad(q);
}

void ApplyPendingClear() {
    if (!g_pendingClear) return;
    g_pendingClear = false;
    DrawClear(g_clear, g_clearRect);
    if (g_pendingClear2) { g_pendingClear2 = false; DrawClear(g_clear2, g_clearRect2); }
}

// a clear that GX attaches to a copy: pending until the next scene opens, or drawn at once when a scene is open (a copy that only clears)
// `cmdIndex`: the plan index of the command the clear belongs to when that command only clears (kNoCmd otherwise)
constexpr size_t kNoCmd = ~static_cast<size_t>(0);
void ScheduleClear(const ClearSpec& c, const EfbRect& r, size_t cmdIndex = kNoCmd) {
    if (!c.enable) return;
    if (g_pendingClear && !g_open) {                    // two clears with nothing drawn between them: the later one must not make the earlier one disappear
        const bool sameArea = (WholeEfb(r) && WholeEfb(g_clearRect)) || (r.x == g_clearRect.x && r.y == g_clearRect.y && r.w == g_clearRect.w && r.h == g_clearRect.h);
        const bool covers = sameArea || WholeEfb(r);
        const bool allChannels = (c.color || !g_clear.color) && (c.alpha || !g_clear.alpha) && (c.depth || !g_clear.depth);
        if (covers && allChannels) {}                   // nothing of the earlier one is left
        else if (sameArea && !g_pendingClear2) {        // one quad does both: each channel from the later clear that has it
            if (c.color) { std::memcpy(g_clear.rgba, c.rgba, 12); g_clear.color = true; }
            if (c.alpha) { g_clear.rgba[3] = c.rgba[3]; g_clear.alpha = true; }
            if (c.depth) { g_clear.z = c.z; g_clear.depth = true; }
            return;
        } else if (cmdIndex != kNoCmd && g_buf) EfbBeginIfNeeded(*g_buf, cmdIndex);      // draws the earlier one; this one follows in the open scene
    }
    g_pendingClear = true; g_clear = c; g_clearRect = r;
    g_pendingClear2 = false;
    if (g_open) ApplyPendingClear();                    // (ScanScene counted this clear's depth write when it planned the scene)
}

// The copy at the end of a scene whose clear is forwarded: the next scene starts with that whole clear, then the copy's own where its values differ.
void ScheduleForwarded(const CopyTexCmd& c) {
    g_pendingClear = true; g_clear = g_fwdClear;
    g_clearRect = EfbRect{0, 0, static_cast<int16_t>(EfbW()), static_cast<int16_t>(EfbH())};
    g_pendingClear2 = std::memcmp(c.clear.rgba, g_fwdClear.rgba, sizeof c.clear.rgba) != 0 || (c.clear.depth && c.clear.z != g_fwdClear.z);
    g_clear2 = c.clear; g_clearRect2 = c.src;
}

bool SwapOn() {
    if (g_swapMode < 0) {
        g_swapMode = G.cfg.disable_swap ? 0 : 1;
        if (const char* e = MP5_TEST_ENV("MP5_GXM_SWAP")) g_swapMode = std::atoi(e) != 0 ? 1 : 0;
    }
    return g_swapMode != 0;
}
bool CopyFullRes() {          // MP5_GXM_COPY_FULLRES=0: EFB copy textures at the guest's size (the older picture)
    static const bool on = [] {
        const char* e = std::getenv("MP5_GXM_COPY_FULLRES");
        return !e || std::atoi(e) != 0;
    }();
    return on;
}
bool Identity(const CopyTexCmd& c) {
    for (int i = 0; i < 4; ++i) {
        if (c.add[i] != 0.f) return false;
        for (int j = 0; j < 4; ++j) if (c.mat[i][j] != (i == j ? 1.f : 0.f)) return false;
    }
    return true;
}
// the EFB's colour buffer can stand for this copy's texture: the whole picture, unconverted, one to one, and either the copy's own clear
// wipes the whole EFB colour or the very next draw before any colour-reading draw/copy is a full-screen opaque cover draw.
bool CanSwap(const CopyTexCmd& c, size_t cmdIndex) {
    if (!SwapOn() || c.fill || c.cpuRead || c.dstW != c.src.w || c.dstH != c.src.h || !WholeEfb(c.src)) return false;
    if (!Identity(c)) return false;
    if (c.clear.enable && !c.clearElided && c.clear.color && c.clear.alpha) return true;
    return NextDrawCoversWholeEfb(cmdIndex);
}
} // namespace

// readback1 (port_gx_cpu_copy): the EFB copies the game's CPU reads. The copy's own scene ends with a notification word; after the picture's scenes are submitted the
// render thread waits for that word (the GPU runs scenes in order: no sceGxmFinish, no wait on the frames behind it), reads the copy's surface (CDRAM, A8B8G8R8
// linear = R,G,B,A bytes, row 0 = the picture's top), encodes it in the copy's GX format (vgx_cpucopy.h) into the guest buffer. Only marked copies pay.
// Cost note: the surface is CDRAM (uncached for the CPU, ~tens of MB/s): the marked copies of m505 are 56x60 / 80x68 RGB5A3, ~25 KB each.
namespace {
struct CpuRb { const uint8_t* ptr; int stride, w, h; uint32_t dest, fmt; volatile uint32_t* word; uint32_t value; };
std::vector<CpuRb> g_rb;
uint32_t g_rbSeq = 0;
bool CpuRbOn() {
    static int on = -1;
    if (on < 0) { on = sizeof(void*) == 4 ? 1 : 0; if (const char* e = MP5_TEST_ENV("GXV_CPUCOPY")) on = on && std::atoi(e) != 0; }
    return on != 0;
}
// true: the open scene (the copy's) was ended here with a notification
bool CpuRbEndScene(const CopyTexCmd& c, const Tex& t) {
    vgx::cpucopy::Fmt f;
    if (!c.cpuRead || !CpuRbOn() || !t.surf || !t.surf->mem.ptr || !vgx::cpucopy::FmtInfo(c.gxFmt, f)) return false;
    for (size_t i = 0; i < g_rb.size(); ++i)
        if (g_rb[i].dest == c.gxDest) { g_rb.erase(g_rb.begin() + static_cast<long>(i)); break; }   // (copied again before the picture ended: the last one is what the buffer holds)
    if (g_rb.size() >= 64) return false;
    volatile uint32_t* w = ReadbackWord(g_rbSeq & 63u);
    const uint32_t value = ++g_rbSeq ? g_rbSeq : ++g_rbSeq;
    if (!SceneEndNotify(w, value)) return false;
    g_rb.push_back(CpuRb{static_cast<const uint8_t*>(t.surf->mem.ptr), t.surf->stride, t.surf->w, t.surf->h, c.gxDest, c.gxFmt, w, value});
    return true;
}
} // namespace

void CpuRbFlush() {
    if (g_rb.empty()) return;
    // readback2: this is the mid-picture stall of a port_gx_cpu_sync (the front end ended the buffer at the marked copy). Log: "[gxm] cpu read-back #n: k copies, wait x ms, read y ms".
    const double tStart = NowMs();
    double waitMs = 0;
    const size_t nCopies = g_rb.size();
    static std::vector<uint8_t> rgba, enc;
    for (const CpuRb& r : g_rb) {
        int spins = 0;
        while (*r.word != r.value) {
            sceKernelDelayThread(50);
            if (++spins > 40000) { Log("[gxm] read-back of the copy to %08x timed out; sceGxmFinish", r.dest); sceGxmFinish(G.ctx); break; }
        }
        if (waitMs == 0) waitMs = NowMs() - tStart;
        rgba.resize(static_cast<size_t>(r.w) * r.h * 4);
        for (int y = 0; y < r.h; ++y) std::memcpy(rgba.data() + static_cast<size_t>(y) * r.w * 4, r.ptr + static_cast<size_t>(y) * r.stride * 4, static_cast<size_t>(r.w) * 4);
        enc.assign(vgx::cpucopy::BufferSize(r.fmt, r.w, r.h), 0);
        if (vgx::cpucopy::Encode(r.fmt, rgba.data(), r.w, r.h, r.w, r.h, false, enc.data()))
            std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(r.dest)), enc.data(), enc.size());
    }
    g_rb.clear();
    static uint32_t n = 0;
    ++n;
    if (n <= 5 || (n % 600) == 0) Log("[gxm] cpu read-back #%u: %u copies, wait %.2f ms, read+encode %.2f ms", n, static_cast<unsigned>(nCopies), waitMs, NowMs() - tStart - waitMs);
}

bool EfbHasPendingClear() { return g_pendingClear; }

void EfbSetPlan(const CmdBuf& buf, const PlanCmd* cmds, size_t n) { g_buf = &buf; g_cmds = cmds; g_n = n; g_batchFirst = 1; g_batchLast = 0; }

void EfbSchedulePendingClear(const ClearSpec& c, const EfbRect& r) { ScheduleClear(c, r); }

void EfbBeginIfNeeded(const CmdBuf& buf, size_t cmdIndex) {
    if (g_open) return;
    if (!g_hasContent && !g_pendingClear) {         // first scene after start-up: start from black, depth far
        g_pendingClear = true; g_clear = ClearSpec{}; g_clear.enable = true; g_clear.rgba[0] = g_clear.rgba[1] = g_clear.rgba[2] = 0.f; g_clear.rgba[3] = 1.f; g_clear.z = 1.f;
        g_clearRect = EfbRect{0, 0, static_cast<int16_t>(EfbW()), static_cast<int16_t>(EfbH())};
    }
    SceneUse u = ScanScene(cmdIndex);
    const bool pcDepth = g_pendingClear && g_clear.depth;
    const bool pcWhole = pcDepth && WholeEfb(g_clearRect);
    if (pcDepth) { u.writes = true; if (!pcWhole) u.reads = true; }
    const bool loadDepth = u.reads && g_depthLive && !pcWhole;
    const size_t fwd = ForwardCopy(cmdIndex);
    const bool forward = fwd != static_cast<size_t>(-1);
    const bool storeDepth = !forward && u.writes && DepthStoreNeeded(cmdIndex);
    if (u.writes && !storeDepth) ++PC.depthStoresAvoided;
    SceneSetDisplayEligible(DirectDispOn() && SceneEndsAtPresent(cmdIndex));
    // Depth that is stored but was not loaded is made by this scene alone: tiles outside the region would keep an older picture's depth, which a later scene
    // of this picture then loads (objects cut off along 32-pixel steps). Such a scene covers the whole target.
    if (forward) {      // only the copied corner is looked at again (its depth is not stored)
        const EfbRect& s = g_buf->copyTex[g_cmds[fwd].arg].src;
        SceneSetValidRegion(0, 0, std::min(G.rtW - 1, (s.x + s.w) * G.rtW / EfbW() + 1), std::min(G.rtH - 1, (s.y + s.h) * G.rtH / EfbH() + 1));
        if (!g_clear.alpha) { g_clear.alpha = true; g_clear.rgba[3] = 1.f; }      // (nothing writes or clears alpha here: a constant, so that nothing of the old picture is loaded)
        g_fwdClear = g_clear;
    } else if (u.hasRect && !(storeDepth && !loadDepth)) SceneSetValidRegion(u.x0, u.y0, u.x1, u.y1);
    else SceneClearValidRegion();
    g_failed = !SceneBegin(loadDepth, storeDepth);
    g_open = !g_failed;
    g_fwdAt = forward && g_open ? fwd : static_cast<size_t>(-1);
    if (g_open) {
        g_sceneWrites = u.writes; g_sceneStores = storeDepth;
        ApplyPendingClear();
        g_hasContent = true;
    }
    (void)buf;
}

void EfbEndScene() {
    if (!g_open) return;
    SceneEnd(false);
    g_open = false;
    if (g_sceneWrites) g_depthLive = g_sceneStores;        // a scene that wrote depth and did not store it left nothing a later scene needs (the planner checked)
}

bool EfbSceneFailed() { return g_failed; }

void EfbDepthLost() { g_depthLive = false; }
void EfbSetTarget(const SetTargetCmd& t) {
    EfbEndScene();
    EfbCreate(t.efbW, t.efbH);
    InvalidateState();
}

namespace {
// the quad that makes copy `c` as a tw x th picture (at 0,0 of its target)
UtilQuad CopyQuad(const CopyTexCmd& c, int tw, int th) {
    const float sx = static_cast<float>(G.rtW) / EfbW(), sy = static_cast<float>(G.rtH) / EfbH();
    UtilQuad q;
    q.vs = UtilVs();
    q.tw = tw; q.th = th;
    q.x0 = 0; q.y0 = 0; q.x1 = static_cast<float>(tw); q.y1 = static_cast<float>(th);
    if (c.fill) {
        q.fs = UtilFsColor();
        std::memcpy(q.fsU[0], c.fillRgba, 16);
        q.fsUCount = 1;
    } else {
        q.src = EfbTexture();
        const float ew = static_cast<float>(EfbW()), eh = static_cast<float>(EfbH());
        q.uv[0] = c.src.x / ew; q.uv[1] = c.src.y / eh; q.uv[2] = (c.src.x + c.src.w) / ew; q.uv[3] = (c.src.y + c.src.h) / eh;
        // point = one texel per pixel; linear otherwise (a half-size copy then samples the corner of 2x2 texels: the box filter).
        // A copy kept at the game's own size still shrinks the picture when the render target (960x544) is larger than the EFB.
        static const bool copyLinear = [] { const char* e = MP5_TEST_ENV("MP5_GXM_COPY_LINEAR"); return !e || std::atoi(e) != 0; }();
        if (tw != c.dstW || th != c.dstH)
            q.linear = !(tw == static_cast<int>(c.src.w * sx + 0.5f) && th == static_cast<int>(c.src.h * sy + 0.5f));
        else
            q.linear = !(c.dstW == c.src.w && c.dstH == c.src.h) ||
                       (copyLinear && !c.cpuRead && (G.rtW != EfbW() || G.rtH != EfbH()));
        if (Identity(c) && UtilFsPassthrough()) {
            q.fs = UtilFsPassthrough();
            q.fsUCount = 0;
        } else {
            q.fs = UtilFsCopy();
            for (int i = 0; i < 4; ++i) std::memcpy(q.fsU[i], c.mat[i], 16);
            std::memcpy(q.fsU[4], c.add, 16);
            q.fsUCount = 5;
        }
    }
    return q;
}
// the size a copy's texture is made at (see CopyTex)
void CopySize(const CopyTexCmd& c, int& tw, int& th) {
    tw = c.dstW; th = c.dstH;
    if (CopyFullRes() && !c.cpuRead && c.gxFmt != 0x2C) {   // (GB8: the warp ramps are sampled with GX_REPEAT, which needs the power-of-two size)
        tw = std::min(4096, std::max(1, static_cast<int>(tw * (static_cast<float>(G.rtW) / EfbW()) + 0.5f)));
        th = std::min(4096, std::max(1, static_cast<int>(th * (static_cast<float>(G.rtH) / EfbH()) + 0.5f)));
    }
}
// Copies that follow each other without a draw between them (the file and party set-up screens: nine or ten 64x64 pictures a frame) are made in one scene.
// A scene costs about 0.3 ms of GPU time whatever its size. MP5_GXM_COPY_BATCH=0: a scene each. The EFB scene has ended. Returns true when they were made.
bool CopyBatch(size_t first) {
    static const bool on = [] { const char* e = MP5_TEST_ENV("MP5_GXM_COPY_BATCH"); return !e || std::atoi(e) != 0; }();
    constexpr int kMax = 16;
    if (!on) return false;
    const CopyTexCmd* cs[kMax];
    uint32_t ids[kMax];
    int hs[kMax], n = 0, w = 0, total = 0;
    size_t last = first;
    for (size_t i = first; i < g_n && n < kMax && g_cmds[i].type == CMD_COPY_TEX; ++i) {
        const CopyTexCmd& c = g_buf->copyTex[g_cmds[i].arg];
        if (!Splits(c) || c.fill || c.cpuRead || c.gxFmt == 0x2C || !c.texId || WholeEfb(c.src)) break;
        int tw, th;
        CopySize(c, tw, th);
        if (n && tw != w) break;
        if (total + th > 2048) break;
        bool dup = false;
        for (int k = 0; k < n; ++k) dup = dup || ids[k] == c.texId;
        if (dup) break;
        cs[n] = &c; ids[n] = c.texId; hs[n] = th; w = tw; total += th; ++n;
        last = i;
        if (c.clear.enable && !c.clearElided) break;      // the next copy sees this one's clear
    }
    if (n < 2) return false;
    Surface* s = TexCreateTargetStack(ids, hs, n, w);
    if (!s || !SceneBeginSurface(*s)) return false;
    float y = 0.f;
    for (int k = 0; k < n; ++k) {
        UtilQuad q = CopyQuad(*cs[k], w, hs[k]);
        q.tw = w; q.th = total;
        q.y0 = y; q.y1 = y + static_cast<float>(hs[k]);
        y += static_cast<float>(hs[k]);
        DrawUtilQuad(q);
    }
    SceneEnd(false);
    g_batchFirst = first; g_batchLast = last;
    PC.copyBatched += static_cast<uint32_t>(n - 1);
    return true;
}
} // namespace

void CopyTex(const CmdBuf& buf, const CopyTexCmd& c, size_t cmdIndex) {
    const bool wantsPixels = !c.skip;
    const bool forwarded = g_open && g_fwdAt == cmdIndex;
    g_fwdAt = static_cast<size_t>(-1);
    if (forwarded) ++PC.clearFwd;
    if (c.depth) { if (wantsPixels && !g_warnedDepth) { g_warnedDepth = true; Log("[gxm] depth copy to texture not implemented (texture left as it was)"); } }
    else if (c.fromPass || c.srcTex || c.dstTexW) { if (!g_warnedAtlas) { g_warnedAtlas = true; Log("[gxm] copy atlas / pass copies not implemented (switch GXV_* pass features off)"); } }
    else if (wantsPixels && c.dstW && c.dstH) {
        if (g_pendingClear && !g_open) EfbBeginIfNeeded(buf, cmdIndex);   // the copy must see the clear that came before it
        EfbEndScene();                                         // the copy reads the resolved colour of the EFB
        ++PC.copies; ++g_totalCopies;
        const bool done = cmdIndex > g_batchFirst && cmdIndex <= g_batchLast;
        if (!done) { g_batchFirst = 1; g_batchLast = 0; }
        if (done || CopyBatch(cmdIndex)) {
            if (forwarded) ScheduleForwarded(c);
            else if (c.clear.enable && !c.clearElided) ScheduleClear(c.clear, c.src);
            return;
        }
        if (CanSwap(c, cmdIndex) && EfbSpareFits()) {
            if (Tex* t = TexSwapTarget(c.texId)) {            // the texture IS the finished picture; no copy pass, no scene
                (void)t;
                ++PC.swaps; ++g_totalSwaps;
                if (c.clear.enable && !c.clearElided) ScheduleClear(c.clear, c.src);
                return;
            }
        }
        // Copy textures at the render resolution, as the reference (GL) back end makes them (copy size x render/EFB scale): at the guest's size the
        // 960x544 EFB was point-sampled down to about 640x480 and stretched back by the wipe / blur / water draw that reads it (dropped columns).
        // Not for the copies the game's CPU reads (their pixels are encoded at the guest size, and must stay what they were).
        int tw, th;
        CopySize(c, tw, th);
        const bool scaled = tw != c.dstW || th != c.dstH;
        Tex* t = TexCreateTarget(c.texId, tw, th);
        if (!t && scaled) { tw = c.dstW; th = c.dstH; t = TexCreateTarget(c.texId, tw, th); }   // (no video memory for the large one)
        if (t && t->surf && SceneBeginSurface(*t->surf)) {
            const UtilQuad q = CopyQuad(c, tw, th);
            DrawUtilQuad(q);
            if (!CpuRbEndScene(c, *t)) SceneEnd(false);
        }
    }
    if (forwarded) ScheduleForwarded(c);
    else if (c.clear.enable && !c.clearElided) ScheduleClear(c.clear, c.src, Splits(c) ? kNoCmd : cmdIndex);
}

void CopyDisp(const CmdBuf& buf, const CopyDispCmd& c, size_t cmdIndex) {
    if (g_pendingClear && !g_open) EfbBeginIfNeeded(buf, cmdIndex);   // a picture without draws shows the cleared EFB, not the last picture
    uint32_t flags = 0;
    if (gxglue_picture_tag) gxglue_picture_tag(&flags, nullptr);
    const int zoom = (mp5s_zoom_pct && mp5s_zoom_pct() > 0) ? mp5s_zoom_pct() : 100;
    const bool full = G.dispRect[0] == 0 && G.dispRect[1] == 0 && G.dispRect[2] == G.dispW && G.dispRect[3] == G.dispH;
    const bool fullSrc = c.src.x == 0 && c.src.y == 0 && c.src.w == EfbW() && c.src.h == EfbH();
    // Direct presentation hands the EFB's buffer to the display and takes one shown three pictures ago, so it needs a copy
    // that clears the colour: without one the next picture starts from the EFB as it is (a black or still screen).
    if (g_open && zoom == 100 && DirectDispOn() && c.clear.enable && !c.clearElided && c.clear.color && (flags & 1u)&& full && fullSrc && G.rtW == G.dispW && G.rtH == G.dispH && DisplayCanDirectPresent()) {
        SceneEnd(true);
        g_open = false;
        if (g_sceneWrites) g_depthLive = g_sceneStores;
        DisplayPresentEfbDirect();
        ClearSpec cs = c.clear;
        cs.alpha = true;            // the alpha the game kept is in the buffer just given away; this one holds the alpha of a picture shown three times ago: a constant does not flicker
        ScheduleClear(cs, c.src);
        g_hasContent = true;
        return;
    }
    EfbEndScene();
    DisplayBegin();
    if (!SceneOpen()) {
        if (c.clear.enable && !c.clearElided) ScheduleClear(c.clear, c.src);
        g_hasContent = true;
        return;
    }
    UtilQuad q;
    q.vs = UtilVs();
    q.tw = G.dispW; q.th = G.dispH;
    auto scaleZoom = [&](UtilQuad& quad) {
        if (zoom == 100) return;
        const float cx = G.dispW * 0.5f, cy = G.dispH * 0.5f;
        const float z = zoom / 100.0f;
        quad.x0 = cx + (quad.x0 - cx) * z;
        quad.y0 = cy + (quad.y0 - cy) * z;
        quad.x1 = cx + (quad.x1 - cx) * z;
        quad.y1 = cy + (quad.y1 - cy) * z;
    };
    // E3: the picture's tag says wide (fill the screen) or 4:3 (centred, bars); mp5_gxm_set_display_rect still sets the base rectangle (stretch option)
    int e3rect[4] = {G.dispRect[0], G.dispRect[1], G.dispRect[2], G.dispRect[3]};
    bool e3pillar = false;
    if (full && !(flags & 1u)) {   // 4:3 picture on a full-screen display: centred at the screen's height
        const int pw = (G.dispH * 4 + 1) / 3;
        e3rect[0] = (G.dispW - pw) / 2; e3rect[2] = pw;
        e3pillar = true;
    }
    // letterbox bars: black (or the picture's edge columns stretched, MP5_PILLAR default); also drawn when underscanned (zoom < 100) for a clean border
    const int* d = e3rect;
    if (zoom < 100 || d[0] != 0 || d[1] != 0 || d[2] != G.dispW || d[3] != G.dispH) {
        UtilQuad b = q;
        b.fs = UtilFsColor();
        b.x0 = 0; b.y0 = 0; b.x1 = static_cast<float>(G.dispW); b.y1 = static_cast<float>(G.dispH);
        static const float black[4] = {0, 0, 0, 1};
        std::memcpy(b.fsU[0], black, 16); b.fsUCount = 1;
        DrawUtilQuad(b);
        if (e3pillar && !(flags & 2u) && port_present_pillar_style && port_present_pillar_style() == 1 && c.src.w > 12) {
            const float ew0 = static_cast<float>(EfbW()), eh0 = static_cast<float>(EfbH());
            UtilQuad e = q;
            e.fs = UtilFsPlain();
            e.src = EfbTexture();
            e.linear = true;
            e.uv[1] = c.src.y / eh0; e.uv[3] = (c.src.y + c.src.h) / eh0;
            e.y0 = 0; e.y1 = static_cast<float>(G.dispH);
            e.uv[0] = (c.src.x + 5.0f) / ew0; e.uv[2] = (c.src.x + 6.0f) / ew0;                   // left bar: 5px inward column
            e.x0 = 0; e.x1 = static_cast<float>(d[0]);
            scaleZoom(e);
            DrawUtilQuad(e);
            e.uv[0] = (c.src.x + c.src.w - 6.0f) / ew0; e.uv[2] = (c.src.x + c.src.w - 5.0f) / ew0; // right bar: 5px inward column
            e.x0 = static_cast<float>(d[0] + d[2]); e.x1 = static_cast<float>(G.dispW);
            scaleZoom(e);
            DrawUtilQuad(e);
        }
    }
    q.fs = UtilFsPlain();
    q.src = EfbTexture();
    q.x0 = static_cast<float>(d[0]); q.y0 = static_cast<float>(d[1]); q.x1 = static_cast<float>(d[0] + d[2]); q.y1 = static_cast<float>(d[1] + d[3]);
    scaleZoom(q);
    const float ew = static_cast<float>(EfbW()), eh = static_cast<float>(EfbH());
    q.uv[0] = c.src.x / ew; q.uv[1] = c.src.y / eh; q.uv[2] = (c.src.x + c.src.w) / ew; q.uv[3] = (c.src.y + c.src.h) / eh;
    q.linear = true;
    DrawUtilQuad(q);
    DisplayEndAndQueue();
    if (c.clear.enable && !c.clearElided) ScheduleClear(c.clear, c.src);
    g_hasContent = true;                                      // the next picture's scene starts from what the EFB holds unless a clear is pending
}

void EfbPresent(const CmdBuf&) {}
void EfbShutdown() { g_open = false; g_pendingClear2 = false; g_fwdAt = static_cast<size_t>(-1); g_hasContent = false; g_pendingClear = false; g_depthLive = false; g_buf = nullptr; g_cmds = nullptr; g_n = 0; }

} } // namespace vgx::gxm

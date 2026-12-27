// Null back end: accepts command buffers and draws nothing. Selected at build
// time (BACKEND=null) for targets without a GL library, i.e. the armhf Linux
// build that runs under qemu to count what the front end costs the game
// thread. GXV_NULL_WALK=1 makes it touch every command the way a real
// back end would have to (so the cost of *reading* a frame's buffer shows up
// on the render thread in profiles).
#include "vgx_cmd.h"
#include "vgx_shader_dump.h"
#include <string>
#include <unordered_map>
#include <unordered_set>

extern "C" void vgx_shaderdump_set_scene(const char* name) { if (vgx::shaderdump::On()) vgx::shaderdump::SetScene(name); }
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>

namespace vgx {

namespace host {
bool CreateContext() { return true; }
}

namespace backend {

namespace {
Stats g_stats;
std::vector<uint8_t> g_none;
uint64_t g_walkSum = 0;

// GXV_SHADER_DUMP=<file> also writes <file>.warm: one line per new (scene, vertex text, fragment text, vertex layout, blend) combination
// drawn: what the GXM back end patches ahead of a scene's first draws (port/vita/shaderpack/mkkeys.py -> mp5_warm.txt).
std::unordered_map<uint16_t, uint64_t> g_vsHash, g_fsHash;
std::unordered_set<std::string> g_warmSeen;
void WarmLine(const char* line) {
    static FILE* f = nullptr;
    static bool tried = false;
    if (!tried) { tried = true; f = std::fopen((std::string(std::getenv("GXV_SHADER_DUMP")) + ".warm").c_str(), "w"); }
    if (f && g_warmSeen.insert(line).second) { std::fprintf(f, "%s\n", line); std::fflush(f); }
}
// "<scene> rt <w> <h> 1 0": the size of a copy as the GXM back end makes it (gxm_efb.cpp CopySize at the console's 960x544; what the CPU reads back keeps its size)
int g_warmEfbW = 640, g_warmEfbH = 480;
void NoteWarmCopy(const CopyTexCmd& c) {
    if (c.skip || c.depth || c.fromPass || c.srcTex || c.dstTexW || !c.dstW || !c.dstH) return;
    int w = c.dstW, h = c.dstH;
    if (!c.cpuRead && c.gxFmt != 0x2C && g_warmEfbW > 0 && g_warmEfbH > 0) {
        w = static_cast<int>(w * (960.f / g_warmEfbW) + 0.5f);
        h = static_cast<int>(h * (544.f / g_warmEfbH) + 0.5f);
    }
    char line[128];
    std::snprintf(line, sizeof line, "%s rt %d %d 1 0", shaderdump::St().scene, w, h);
    WarmLine(line);
}
void NoteWarm(const DrawRec& r) {
    const auto vs = g_vsHash.find(r.vsId), fs = g_fsHash.find(r.fsId);
    if (vs == g_vsHash.end() || fs == g_fsHash.end()) return;
    char line[160];
    std::snprintf(line, sizeof line, "%s %016llx %016llx %x %x", shaderdump::St().scene, static_cast<unsigned long long>(vs->second),
                  static_cast<unsigned long long>(fs->second), static_cast<unsigned>(r.layoutMask),
                  static_cast<unsigned>(BlendKey(r.rs) | (r.rs.dstAlphaZero == 2 ? 1u << 13 : 0u)));
    WarmLine(line);
}
// MP5_VTXSTAT=<n>: every n buffers, what the frame's vertex arena holds: bytes, the share some draw's indices reach, bytes per vertex layout, the biggest draws.
void VtxStat(const CmdBuf& buf) {
    static const long every = EnvInt("MP5_VTXSTAT", 0);
    static long n = 0;
    if (every <= 0 || ++n % every) return;
    std::vector<uint8_t> used(buf.vtx.size() / 32u + 1u, 0);
    std::map<uint32_t, std::pair<uint64_t, uint32_t>> lay;
    uint64_t sum = 0; uint32_t draws = 0;
    for (const Cmd& c : buf.cmds) {
        if (c.type != CMD_DRAW) continue;
        const DrawRec& d = buf.draws[c.arg];
        if (d.vbuf || !d.idxCount || d.rs.cull == CULL_ALL) continue;
        const uint32_t st = MakeLayout(d.layoutMask).stride;
        uint32_t lo = 0xFFFF, hi = 0;
        for (uint32_t i = 0; i < d.idxCount; ++i) { const uint32_t v = buf.idx[d.idxOffset + i]; lo = std::min(lo, v); hi = std::max(hi, v); }
        const size_t base = (buf.vtxChunks.empty() ? 0 : buf.vtxChunks[d.vchunk]) + d.vtxOffset;
        for (size_t a = (base + size_t(lo) * st) / 32u; a <= (base + size_t(hi + 1) * st - 1) / 32u && a < used.size(); ++a) used[a] = 1;
        auto& l = lay[d.layoutMask]; l.first += uint64_t(hi - lo + 1) * st; l.second++;
        sum += uint64_t(hi - lo + 1) * st; ++draws;
    }
    uint64_t u = 0; for (uint8_t b : used) u += b * 32u;
    std::fprintf(stderr, "vtxstat %s: arena %zu KB, reached %llu KB, sum over %u dynamic draws %llu KB, idx %zu KB |", shaderdump::St().scene, buf.vtx.size() >> 10, (unsigned long long)u >> 10, draws, (unsigned long long)sum >> 10, buf.idx.size() * 2 >> 10);
    for (auto& l : lay) std::fprintf(stderr, " %x(%u B): %u draws %llu KB", l.first, MakeLayout(l.first).stride, l.second.second, (unsigned long long)l.second.first >> 10);
    std::fprintf(stderr, "\n");
}
// MP5_DRAWDIGEST=<file>: one line per command buffer, "<buffer> <draws> <hash>", a hash of what a real back end would be handed: every draw's
// program, render state, textures, uniform values and the vertices its indices name, plus texture uploads and copies. Two runs with the same
// input that print the same file draw the same pictures. MP5_DRAWDIGEST_DRAWS=1 adds one line per draw (to find the first one that differs).
// MP5_DRAWDIGEST_STREAM=1: the same content without the cut into records: a draw's state is hashed where it differs from the draw before,
// then the vertices its indices name ("<buffer> <indices> <hash>"), so that two runs that only batch differently print the same.
struct DrawDigest {
    FILE* f = nullptr;
    bool perDraw = false;
    bool stream = false;
    uint64_t lastState = 0, total = 0;
    uint64_t n = 0;
    std::map<uint32_t, uint64_t> shader;
    // MP5_DRAWDIGEST_CONTENT=1: the line holds only draws and EFB copies, and names a texture by what it holds, not by its id, so
    // that a run which left some pictures out can be compared with one that drew all (port/tests/skipdraw_test.sh).
    bool content = false;
    std::map<uint32_t, uint64_t> texContent;
    // content: the uniform rows each program declares.  Blocks are as long as the draw needs, so hashing kUbSize floats from a block's
    // start would take in whatever the NEXT draws stored, and registers no shader reads keep whatever the last draw left there.
    std::map<uint32_t, ShaderSource> source;
    void MixRows(uint64_t& h, const CmdBuf& buf, size_t off, uint32_t row, uint32_t count) {
        const size_t at = off + row * 4u;
        if (count && at + count * 4u <= buf.uni.size()) Mix(h, buf.uni.data() + at, count * 4u * sizeof(float));
    }
    void MixRead(uint64_t& h, const CmdBuf& buf, const DrawRec& r) {
        const ShaderSource& vs = source[r.vsId];
        const ShaderSource& fs = source[0x10000u | r.fsId];
        for (int b = 0; b < UB_COUNT; ++b) {
            const uint32_t off = r.ublock[b];
            if (off == kNoBlock) continue;
            switch (b) {
            case UB_PROJ: MixRows(h, buf, off, 0, 4); break;
            case UB_MV: MixRows(h, buf, off, 0, vs.nMv); break;
            case UB_TEXM: MixRows(h, buf, off, 0, vs.nTm); MixRows(h, buf, off, 24, vs.nPtm); break;
            case UB_PAL: MixRows(h, buf, off, 0, vs.nPal); break;
            case UB_LIGHT:
                for (uint32_t i = 0; i < vs.nLt; ++i) MixRows(h, buf, off, vs.ltGather ? vs.ltSrc[i] : i, 1);
                break;
            case UB_TEV:
                for (uint32_t i = 0; i < fs.nTev; ++i) MixRows(h, buf, off, fs.tevGather ? fs.tevSrc[i] : i, 1);
                break;
            default: break;
            }
        }
    }
    struct Static { std::vector<uint8_t> vtx; std::vector<uint16_t> idx; };
    std::map<uint32_t, Static> statics;

    static void Mix(uint64_t& h, const void* p, size_t bytes) {
        const uint8_t* b = static_cast<const uint8_t*>(p);
        for (size_t i = 0; i < bytes; ++i) h = (h ^ b[i]) * 1099511628211ull;
    }
    template <typename T> static void Mix(uint64_t& h, const T& v) { Mix(h, &v, sizeof v); }

    uint64_t part[4] = {};   // MP5_DRAWDIGEST_DRAWS: the last draw's hash after state, textures, uniforms, vertices
    uint64_t Draw(const CmdBuf& buf, const DrawRec& r, uint64_t* into = nullptr) {
        uint64_t h = 1469598103934665603ull;
        Mix(h, shader[r.vsId]); Mix(h, shader[0x10000u | r.fsId]); /* (vertex and fragment ids are numbered apart) */ Mix(h, r.prim); Mix(h, r.texMask); Mix(h, r.layoutMask); if (!into) Mix(h, r.idxCount);
        Mix(h, r.rs.blend); Mix(h, r.rs.blendSrc); Mix(h, r.rs.blendDst); Mix(h, r.rs.blendEq); Mix(h, r.rs.depthTest); Mix(h, r.rs.depthFunc);
        Mix(h, r.rs.depthWrite); Mix(h, r.rs.cull); Mix(h, r.rs.colorWrite); Mix(h, r.rs.alphaWrite); Mix(h, r.rs.dstAlphaZero); Mix(h, r.rs.lineWidth6);
        Mix(h, r.rs.scX); Mix(h, r.rs.scY); Mix(h, r.rs.scW); Mix(h, r.rs.scH);
        Mix(h, r.rs.vpX); Mix(h, r.rs.vpY); Mix(h, r.rs.vpW); Mix(h, r.rs.vpH); Mix(h, r.rs.zNear); Mix(h, r.rs.zFar);
        part[0] = h;
        for (int i = 0; i < 8; ++i)
            if (r.texMask & (1 << i)) { const TexBind& t = r.tex[i]; if (content) Mix(h, texContent[t.texId]); else Mix(h, t.texId); Mix(h, t.wrapS); Mix(h, t.wrapT); Mix(h, t.minFilter); Mix(h, t.magFilter); Mix(h, t.lodSteps); }
        part[1] = h;
        if (content) MixRead(h, buf, r);
        else for (int b = 0; b < UB_COUNT; ++b) {
            const uint32_t off = r.ublock[b];
            if (off == kNoBlock || off >= buf.uni.size()) continue;
            const size_t len = std::min<size_t>(kUbSize[b], buf.uni.size() - off);
            Mix(h, buf.uni.data() + off, len * sizeof(float));
        }
        part[2] = h;
        const uint8_t* vtx = nullptr;
        const uint16_t* idx = nullptr;
        size_t vtxBytes = 0, idxLen = 0;
        if (r.vbuf) {
            const Static& s = statics[r.vbuf];
            vtx = s.vtx.data(); vtxBytes = s.vtx.size(); idx = s.idx.data(); idxLen = s.idx.size();
        } else {
            vtx = buf.vtx.data(); vtxBytes = buf.vtx.size(); idx = buf.idx.data(); idxLen = buf.idx.size();
        }
        const size_t stride = MakeLayout(r.layoutMask).stride;
        const size_t base = r.vtxOffset + (!r.vbuf && r.vchunk < buf.vtxChunks.size() ? buf.vtxChunks[r.vchunk] : 0);
        if (into) {
            if (h != lastState) Mix(*into, h);
            lastState = h;
            total += r.idxCount;
        }
        uint64_t& hv = into ? *into : h;
        for (uint32_t k = 0; k < r.idxCount && r.idxOffset + k < idxLen; ++k) {
            const size_t at = base + static_cast<size_t>(idx[r.idxOffset + k]) * stride;
            if (at + stride <= vtxBytes) Mix(hv, vtx + at, stride);
        }
        return h;
    }

    void Buffer(const CmdBuf& buf) {
        uint64_t h = 1469598103934665603ull;
        unsigned draws = 0;
        lastState = 0;
        total = 0;
        for (const Cmd& c : buf.cmds) {
            if (!content && (!stream || (c.type != CMD_DRAW && c.type != CMD_SHADER && c.type != CMD_BUF_UPLOAD))) { Mix(h, c.type); lastState = 0; }
            switch (c.type) {
            case CMD_SHADER: {
                const uint32_t key = (buf.shaders[c.arg]->fragment ? 0x10000u : 0u) | buf.shaders[c.arg]->id;   // (vertex and fragment ids overlap)
                shader[key] = buf.shaders[c.arg]->keyHash;
                if (content) source[key] = *buf.shaders[c.arg];
                break;
            }
            case CMD_BUF_UPLOAD: {
                const BufUpload& u = buf.bufUploads[c.arg];
                Static& s = statics[u.bufId];
                s.vtx.assign(u.vtx.begin(), u.vtx.end());
                s.idx.assign(u.idx.begin(), u.idx.end());
                break;
            }
            case CMD_DRAW: {
                const uint64_t d = Draw(buf, buf.draws[c.arg], stream ? &h : nullptr);
                if (!stream) Mix(h, d);
                if (perDraw) std::fprintf(f, "  %llu d%u %016llx vs%u fs%u idx%u tex%u state %08x tex %08x uni %08x\n", (unsigned long long)n, draws, (unsigned long long)d,
                                          buf.draws[c.arg].vsId, buf.draws[c.arg].fsId, buf.draws[c.arg].idxCount, buf.draws[c.arg].tex[0].texId,
                                          (unsigned)part[0], (unsigned)part[1], (unsigned)part[2]);
                ++draws;
                break;
            }
            case CMD_TEX_UPLOAD: {
                const TexUpload& u = buf.uploads[c.arg];
                uint64_t th = 1469598103934665603ull;
                Mix(th, u.width); Mix(th, u.height); Mix(th, u.format);
                for (const auto& l : u.levels) Mix(th, l.data(), l.size());
                texContent[u.texId] = th;
                if (!content) { Mix(h, u.texId); Mix(h, th); }
                break;
            }
            case CMD_COPY_TEX: {
                const CopyTexCmd& t = buf.copyTex[c.arg];
                uint64_t th = 1469598103934665603ull;
                Mix(th, t.src.x); Mix(th, t.src.y); Mix(th, t.src.w); Mix(th, t.src.h); Mix(th, t.dstW); Mix(th, t.dstH); Mix(th, t.depth);
                texContent[t.texId] = th;
                if (content) Mix(h, th); else Mix(h, t.texId);
                Mix(h, t.src.x); Mix(h, t.src.y); Mix(h, t.src.w); Mix(h, t.src.h); Mix(h, t.dstW); Mix(h, t.dstH); Mix(h, t.depth); Mix(h, t.skip);
                break;
            }
            case CMD_COPY_DISP: {
                const CopyDispCmd& d = buf.copyDisp[c.arg];
                Mix(h, d.src.x); Mix(h, d.src.y); Mix(h, d.src.w); Mix(h, d.src.h);
                break;
            }
            default: break;
            }
        }
        std::fprintf(f, "%llu %llu %016llx\n", (unsigned long long)n++, stream ? (unsigned long long)total : (unsigned long long)draws, (unsigned long long)h);
    }
};

DrawDigest* Digest() {
    static DrawDigest* d = [] () -> DrawDigest* {
        const char* path = std::getenv("MP5_DRAWDIGEST");
        if (!path || !*path) return nullptr;
        DrawDigest* x = new DrawDigest;
        x->f = std::fopen(path, "w");
        x->perDraw = EnvInt("MP5_DRAWDIGEST_DRAWS", 0) != 0;
        x->content = EnvInt("MP5_DRAWDIGEST_CONTENT", 0) != 0;
        x->stream = EnvInt("MP5_DRAWDIGEST_STREAM", 0) != 0;
        return x->f ? x : nullptr;
    }();
    return d;
}
}

bool Init(int, int) { return true; }
int ExportCountLog() { return 0; }
uint64_t Cache24Hints() { return 0; }

// The same answers as the GL back end's (vgx_backend_gl.cpp), so that a run on this back
// end hands over exactly what a run on that one would be handed.
const Caps& GetCaps() {
    static const Caps caps = [] {
        const long vita = EnvInt("GXV_VITA", 0);
        Caps c;
        c.dxt1 = EnvInt("GXV_DXT1", 1) != 0;
        c.mipGen = EnvInt("GXV_MIPGEN", vita) != 0;
        c.mipClamp = EnvInt("GXV_MIPCLAMP", vita) != 0;
        const long la88 = EnvInt("GXV_LA88", vita);
        c.la88 = la88 != 0;
        c.i8 = la88 >= 2;
        return c;
    }();
    return caps;
}

void Execute(const CmdBuf& buf) {
    static const bool walk = EnvInt("GXV_NULL_WALK", 0) != 0;
    g_stats.drawCallsThisFrame = 0;
    if (DrawDigest* d = Digest()) d->Buffer(buf);
    VtxStat(buf);
    for (const Cmd& c : buf.cmds) {
        switch (c.type) {
        case CMD_DRAW:
            ++g_stats.drawCallsThisFrame;
            if (shaderdump::On()) NoteWarm(buf.draws[c.arg]);
            break;
        case CMD_SHADER:
            if (buf.shaders[c.arg]->fragment) ++g_stats.fragmentShaders; else ++g_stats.vertexShaders;
            if (shaderdump::On()) {   // shader pack harvest: the same text the GXM back end would hash, without a GL library
                const ShaderSource& src = *buf.shaders[c.arg];
                const char* parts[2] = {"#version 100\n", src.text.c_str()};
                shaderdump::Shader(src.fragment ? 2 : 1, parts, 2);
                // the pack's key (port/gxm/gxm_shader.cpp ShaderHash, cache version 2), for the warm list below
                (src.fragment ? g_fsHash : g_vsHash)[src.id] = XXH64(src.text.data(), src.text.size(), 0x4D503547ull + (src.fragment ? 1 : 0) + (2ull << 8));
            }
            break;
        case CMD_TEX_UPLOAD:
            ++g_stats.textures;
            for (const auto& l : buf.uploads[c.arg].levels) g_stats.textureBytes += l.size();
            break;
        case CMD_SET_TARGET: g_warmEfbW = buf.targets[c.arg].efbW; g_warmEfbH = buf.targets[c.arg].efbH; break;
        case CMD_COPY_TEX: if (shaderdump::On()) NoteWarmCopy(buf.copyTex[c.arg]); break;
        default: break;
        }
    }
    if (walk) {
        uint64_t s = 0;
        for (size_t i = 0; i < buf.vtx.size(); i += 64) s += buf.vtx[i];
        for (size_t i = 0; i < buf.idx.size(); i += 32) s += buf.idx[i];
        for (size_t i = 0; i < buf.uni.size(); i += 16) s += static_cast<uint64_t>(buf.uni[i]);
        g_walkSum += s;
    }
}

const std::vector<uint8_t>& LastDisplayCopy(int& width, int& height) {
    width = height = 0;
    return g_none;
}
void RequestCapture(bool) {}
void SetPresentHook(PresentHook) {}
void SetHudNativeHost(int, int) {}
int PresentPhase() { return 0; }
void SetHudNativeDepth(bool) {}
void SetHudNativeTarget(unsigned, int, int, int, int, bool) {}
void TailFoldCounters(uint64_t out[4]) { for (int i = 0; i < 4; ++i) out[i] = 0; }
void HudNativeCounters(uint64_t out[kHudNativeReasons + 4]) { for (int i = 0; i < kHudNativeReasons + 4; ++i) out[i] = 0; }
const char* HudNativeReasonName(int) { return "?"; }
int PresentCharaAA(unsigned, int, int, int, int, int, int, int, int, float, bool) { return 0; }
void CharaAACounters(uint64_t& a, uint64_t& b, uint64_t& c, uint64_t& d) { a = b = c = d = 0; }
bool PresentEdgeAA(unsigned, int, int, int, int, int, int, int, int, float, bool) { return false; }
void WarmEdgeAA() {}
void EdgeAACounters(uint64_t& a, uint64_t& b, uint64_t& c, uint64_t& d) { a = b = c = d = 0; }
void PresentFastCounters(uint64_t& a, uint64_t& b, uint64_t& c) { a = b = c = 0; }
void UpscaleCounters(uint64_t& a, uint64_t& b, uint64_t& c) { a = b = c = 0; }
void PlayerPassCounters(uint64_t& a, uint64_t& b, uint64_t& c) { a = b = c = 0; }
int PlayerLookText(char* buf, size_t n) { if (n) buf[0] = 0; return 0; }
void QualityRungSize(int& w, int& h, int& samples) { w = h = 0; samples = 1; }
void DebugSetQualitySteps(bool, bool) {}
void DebugSetEdgeStep(bool) {}
void SetAnisotropicHook(AnisoHook) {}
void DebugSetAnisotropic(bool, unsigned) {}
void SetSmallPassScale(float) {}
float SmallPassScale() { return 1.0f; }
bool AnisotropicOn() { return false; }
unsigned DebugLastFrameScenes() { return 0; }
void DebugHsr(uint64_t out[4]) { out[0] = out[1] = out[2] = out[3] = 0; }
void DebugHsrGeo(uint64_t out[8]) { for (int i = 0; i < 8; ++i) out[i] = 0; }
void DebugAtpp(uint64_t out[5]) { out[0] = out[1] = out[2] = out[3] = out[4] = 0; }
unsigned TextureSlots() { return 0; }
void NoteSceneGone() {}
void DebugPxCuts(uint64_t& a, uint64_t& b, uint64_t& c, uint64_t& d, uint64_t& e) { a = b = c = d = e = 0; }
void SetProgressDisplay(unsigned, int, int, ProgressShowHook) {}
bool SetPicture(const uint32_t*, int, int) { return false; }
bool SetBootPicture(const uint32_t*, int, int, bool) { return false; }
bool DrawPicture() { return false; }
void ReleasePicture() {}
void SetProgressHostDraws(bool) {}
bool PlayStarted() { return false; }
uint32_t PlayStage() { return 0; }
bool PlayScreenLive() { return false; }
void SetWarmBudget(double) {}
unsigned WarmPending() { return 0; }
void WarmIdle() {}
unsigned StageWarmPending() { return 0; }
void SetColorLoadHook(ColorLoadHook) {}
unsigned DebugEfbLoadFroms() { return 0; }
bool StageWarmIdleWanted() { return false; }
void StageWarmIdle() {}
unsigned WarmTotal() { return 0; }
void WarmSliceStats(unsigned& slices, double& worstMs, double& totalMs) { slices = 0; worstMs = totalMs = 0.0; }
void EndWaitCumulative(EndWaitCum& out) { out = EndWaitCum{}; }
void EndWaitTag(uint64_t) {}
void SetProgressPolicy(uint64_t, unsigned) {}
void SetSkipDraws(bool) {}
Stats GetStats() { return g_stats; }

} // namespace backend
} // namespace vgx

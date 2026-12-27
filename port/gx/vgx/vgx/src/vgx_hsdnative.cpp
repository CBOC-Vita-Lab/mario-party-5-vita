// vgx_hsdnative.cpp — Phase 2 pre-resolved DrawRec & static geometry bypass.
#include "vgx_state.h"
#include "vgx_j3n2.h"
#include "vgx_rowbounds.h"
#include "vgx_fesplit.h"
#include "vgx_guestmem.h"
#include "../../../sdk-gx/include/hsd_native.h"

#define XXH_INLINE_ALL
#include <xxhash.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <unordered_map>
#include <utility>
#include <vector>

extern "C" int port_vgx_efb_samples(void) __attribute__((weak));
// (hsfdirect) packets the front end could not do as asked: the game stops sending them when this moves (hsfdraw.c)
extern "C" { volatile int vgx_hsdn_bad = 0; volatile unsigned vgx_hsdn_verified = 0, vgx_hsdn_differ = 0;
// (hsfdirect) by handle: hdr.flags of the last capture / list that went well. The game draws a template only after it saw them.
volatile uint8_t vgx_hsdn_mat_ok[4096], vgx_hsdn_buf_ok[4096]; }

namespace vgx {
uint32_t DlBorrowBufId();        // vgx_dlcache.cpp
void DlReturnBufId(uint32_t id);
namespace hsdn_bridge {
void ResolveFromSnapshotTexSize(const MobjSnapshot& snap, uint16_t vcdMtxMask, uint8_t palCls, uint8_t fogOverride,
                                const uint16_t texW[8], const uint16_t texH[8],
                                uint16_t& outFsId, uint16_t& outVsId, FsKey& outFsKey, VsKey& outVsKey,
                                RenderState& outRs, float outTev[128], float outTexm[192], uint32_t& outTexmLen);
void FillLodSamplerFromSnapshot(const MobjSnapshot& snap, const FsKey& fs, TexBind tex[8]);
uint64_t UniEpoch();
uint32_t LiveLightMeta(const VsKey& vs, uint32_t& outNvec);
const uint32_t* LiveLightWordsPtr(int i);
void BuildLightBlockMeta(uint32_t meta, const uint32_t* xfChan4, const uint32_t* lightWords13, uint32_t& outOff);
void BuildMtxBlocksFromGWithId(uint16_t vsId, const VsKey& vs, uint32_t& outMvOff, uint32_t& outTexmOff, uint32_t& outPalOff);
void BuildLocalHsdnMtx(split::HsdnMtxState& st,
                       uint32_t k, bool hasNrm, const float* posPtr, const float* nrmPtr,
                       bool needPal, uint8_t posRows, uint8_t nrmRows, bool nrmTexOn,
                       const float* directTexmBase, uint32_t texmLen, uint64_t texmDynPlan,
                       uint32_t& outMvOff, uint32_t& outTexmOff, uint32_t& outPalOff);
bool EmitPreResolvedDrawFast(uint16_t vsId, uint16_t fsId, uint8_t texMask, uint32_t layoutMask, uint32_t vbuf,
                             const RenderState& rs, const TexBind tex[8], const uint32_t ublock[UB_COUNT],
                             const FsKey* fsForDiag, const VsKey* vsForDiag,
                             const Chunk* chunks, uint32_t nChunks,
                             const void* rowBoxes, uint32_t nRowBoxes, bool skipNote,
                             const float* posPtr, uint32_t posMatCount, bool mtxFromG);
void RebuildTevColorsFromSnapshot(const MobjSnapshot& snap, const FsKey& fs, float tb[128]);
void PatchAtFastTev(const FsKey& fs, float* tb);
} // namespace hsdn_bridge

namespace hsdn_tex {
struct CacheGens {
    uint32_t erase;
    uint32_t copies;
    uint32_t patch;
    bool verify;
};
CacheGens GetCacheGens();
bool EntryHasHdWait(void* entryPtr);
bool EntryHdWaitReady(void* entryPtr, bool expectedHd);
bool TouchEntryFenced(void* entryPtr, const void* data, uint32_t size, bool expectedHd, uint64_t frame, uint64_t writeEpoch, bool alreadyFenced);
void TouchCopyTexId(uint32_t texId, uint64_t frame);
bool ResolveSavedTexture(const uint32_t regs[5], bool isCi, uint32_t tlut64, uint32_t tlut65,
                         TexBind& outBind, uint16_t& outW, uint16_t& outH,
                         void*& outEntry, const void*& outData, uint32_t& outSize,
                         bool& outHd, bool& outIsCopy,
                         const void*& outTlutData, uint32_t& outTlutBytes);
} // namespace hsdn_tex

namespace hsdn {

namespace {


uint8_t* g_seg[2] = {nullptr, nullptr};
uint32_t g_copyEpoch = 1;
uint32_t g_newCopyAddrEpoch = 1;
std::vector<uint32_t> g_copyAddrs;

// Buffer ids come from the list cache's number space (its entries can be more than any fixed base).
std::deque<std::pair<uint64_t, uint32_t>> g_quarBufIds;

inline uint32_t AllocHsdnBufId() {
    const uint64_t curFrame = hsdn_bridge::CurrentFrame();
    while (!g_quarBufIds.empty() && curFrame >= g_quarBufIds.front().first + 4u) {
        DlReturnBufId(g_quarBufIds.front().second);
        g_quarBufIds.pop_front();
    }
    return DlBorrowBufId();
}

inline void FreeHsdnBufId(uint32_t id) {
    if (id) g_quarBufIds.emplace_back(hsdn_bridge::CurrentFrame(), id);
}

inline uint16_t be16(const uint8_t* p) {
    return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8) | p[1]);
}

// ---- Static PObj buffers (decoded once from .dat, indexed by buf_handle) ----
struct PobjEntry {
    bool valid = false;
    uint32_t vgxBufId = 0;
    uint32_t layoutMask = 0;
    uint16_t vcdMtxMask = 0;
    uint8_t  maxMtxRow = 0;
    std::vector<hsdn_bridge::Chunk> chunks;
    std::vector<RowBox> rowBoxes;
    struct Seg { uint16_t part, chunk; uint32_t idx, n; };
    std::vector<Seg> segs; // (hsfdirect) the indices of each part, in order
};

std::vector<PobjEntry> g_pobjs;
PlanCache g_planCache;
bool g_planDirty = true;

// ---- Resolved MObj materials (hot/cold split, indexed by mobj_handle) ----
struct MobjVariantCold {
    FsKey fsKey{};
    VsKey vsKey{};
    float tevBlock[128] = {};
    float texmBlock[192] = {};
};

struct MobjVariant {
    RenderState baseRs{};
    uint64_t tevFrame = 0;
    uint64_t texmFrame = 0;
    uint64_t lightFrame = 0;
    uint64_t lightSig = 0;
    uint32_t notedLayoutMask = 0;
    uint32_t tevLen = 0;
    uint32_t texmLen = 0;
    uint32_t tevOff = kNoBlock;
    uint32_t fogHash = 0;
    uint32_t fogGen = 0;
    uint32_t texmOff = kNoBlock;
    uint32_t lightGen = 0;
    uint32_t lightOff = kNoBlock;
    uint32_t lightMeta = 0;
    uint32_t persistTevId = kNoBlock;
    uint32_t persistTexmId = kNoBlock;
    uint16_t vcdMtxMask = 0;
    uint16_t ltTrim = 0;
    uint16_t fsId = 0;
    uint16_t vsId = 0;
    uint16_t solidFs = 0xFFFFu;  // fsId without its alpha test where the capture proved that it passes (GetOrResolveVariant)
    uint16_t resolvedFs[4] = {0xFFFFu, 0xFFFFu, 0xFFFFu, 0xFFFFu};
    uint8_t  palCls = 0;
    uint8_t  fogBits = 0;
    uint8_t  texMask = 0;
    uint8_t  ciMask = 0;
    uint8_t  palPosRows = 0;
    uint8_t  palNrmRows = 0;
    uint8_t  notedCullMask[4] = {};
    bool     texMaskReady = false;
    bool     fsHasFog = false;
    bool     fsHasInd = false;
    bool     fsIndPre = false;
    bool     needPal = false;
    bool     lightHasVecs = false;
    bool     tevSlotValid = false;
    bool     texmSlotValid = false;
    bool     indSizeDirty = false;
    bool     drop = false;       // (hsfdirect) proven to leave every value as it is: not drawn
};
static_assert(sizeof(MobjVariant) <= 256, "hot MobjVariant must stay <= 256 B");

struct MobjCold {
    hsdn_bridge::MobjSnapshot snap{};
    uint16_t texW[8] = {};
    uint16_t texH[8] = {};
    void*    texEntry[8] = {};
    const void* texData[8] = {};
    uint32_t texSize[8] = {};
    const void* tlutData[8] = {};
    uint32_t tlutBytes[8] = {};
    uint64_t tlutWriteGen[8] = {~0ull, ~0ull, ~0ull, ~0ull, ~0ull, ~0ull, ~0ull, ~0ull};
    uint64_t tlutCheckedEpoch = ~0ull;
    uint8_t  texHdMask = 0;
    uint8_t  texHdWaitMask = 0;
    uint8_t  texIsCopyMask = 0;
    std::vector<MobjVariantCold> variantsCold;
};

struct MobjEntry {
    TexBind  tex[8];
    std::vector<MobjVariant> variants;
    uint64_t texFrame = 0;
    uint64_t texWriteEpoch = ~0ull;
    uint32_t xfChan[4] = {};
    uint32_t copiesGen = 0;
    uint32_t copyAddrScanEpoch = 0;
    uint32_t texCacheEraseGen = 0;
    uint32_t texCacheCopiesGen = 0;
    uint32_t texPatchGen = 0;
    uint32_t tlutGen = 0;
    uint16_t lastVarIdx = 0;
    uint8_t  numTexGens = 0;
    uint8_t  texMask = 0;
    uint8_t  ciMask = 0;
    uint8_t  texIsCiMask = 0;
    uint8_t  texmDynCode[8] = {};
    bool     valid = false;
    bool     texResolved = false;
    bool     usesCopyTex = false;
    bool     usesGlobalTlut = false;
    bool     tevDirty = true;
    bool     texmDirty = true;
    bool     lightDirty = true;
    bool     texmHasDyn = false;
    bool     solidBlend = false, solidTest = false; // (hsfdirect) proven at the capture: the blend overwrites, the alpha test passes; until something that carries alpha is patched
};
static_assert(sizeof(MobjEntry) <= 512, "hot MobjEntry must stay <= 512 B");

std::vector<MobjEntry> g_mobjs;
std::vector<MobjCold> g_mobjCold;

uint32_t g_nextPersistTevId = 0;
std::vector<uint32_t> g_freePersistTevIds;
uint32_t g_nextPersistTexmId = 0;
std::vector<uint32_t> g_freePersistTexmIds;
uint32_t g_liveMobjCount = 0;

inline uint32_t AllocPersistTevId() {
    if (!g_freePersistTevIds.empty()) {
        const uint32_t id = g_freePersistTevIds.back();
        g_freePersistTevIds.pop_back();
        return id;
    }
    return g_nextPersistTevId++;
}
inline void FreePersistTevId(uint32_t id) {
    if (id != kNoBlock) g_freePersistTevIds.push_back(id);
}
inline uint32_t AllocPersistTexmId() {
    if (!g_freePersistTexmIds.empty()) {
        const uint32_t id = g_freePersistTexmIds.back();
        g_freePersistTexmIds.pop_back();
        return id;
    }
    return g_nextPersistTexmId++;
}
inline void FreePersistTexmId(uint32_t id) {
    if (id != kNoBlock) g_freePersistTexmIds.push_back(id);
}
inline void ReleaseMobjPersistSlots(MobjEntry& me) {
    for (MobjVariant& v : me.variants) {
        FreePersistTevId(v.persistTevId);
        v.persistTevId = kNoBlock;
        FreePersistTexmId(v.persistTexmId);
        v.persistTexmId = kNoBlock;
    }
}
inline void ResetAllPersistPools() {
    g_freePersistTevIds.clear();
    g_nextPersistTevId = 0;
    g_freePersistTexmIds.clear();
    g_nextPersistTexmId = 0;
    split::PreResetPersist();
}

// ---- Frame-level caches for live state shared across native draws ----
uint64_t g_projFrame = 0;
uint32_t g_projGen = 0;
uint32_t g_projOff = kNoBlock;

uint64_t g_vpScFrame = 0;
uint32_t g_vpScGen = 0;
RenderState g_liveVpSc{};
bool g_liveEfbAlpha = false;

uint64_t g_lastTevEpoch = 0;
uint32_t g_lastTevLen = 0;
float g_lastTevWords[128] = {};
uint32_t g_lastTevOff = kNoBlock;

uint64_t g_localMtxEpoch = 0;
split::HsdnMtxState g_localMtxState;

uint64_t g_lastLightEpoch = 0;
uint32_t g_lastLightGen = 0;
uint32_t g_lastLightMeta = 0;
uint32_t g_lastLightChan[4] = {};
uint32_t g_lastLightWords[8 * 13] = {};
uint32_t g_lastLightOff = kNoBlock;
uint64_t g_lastLightSig = 0;
uint32_t g_lastLightSigNL = 0;

struct EpochLightCacheEntry {
    uint64_t epoch = 0;
    uint32_t lightGen = 0;
    uint32_t lightMeta = 0;
    uint32_t chan[4] = {};
    uint32_t lightOff = kNoBlock;
    uint64_t lightSig = 0;
};
EpochLightCacheEntry g_epochLightCache[64];

struct LightSigCacheEntry {
    uint32_t gen = 0;
    uint64_t sig = 0;
};
LightSigCacheEntry g_lightSigCache[9];

inline uint32_t HashLightKey(uint32_t meta, const uint32_t chan[4]) {
    uint32_t h = meta * 2654435761u;
    h ^= chan[0] * 2246822519u;
    h ^= chan[1] * 3266489917u;
    h ^= chan[2] * 668265263u;
    h ^= chan[3] * 374761393u;
    return h ^ (h >> 16);
}

MobjEntry* GetMobj(uint32_t h) {
    return (h < g_mobjs.size() && g_mobjs[h].valid) ? &g_mobjs[h] : nullptr;
}
PobjEntry* GetPobj(uint32_t h) {
    return (h < g_pobjs.size() && g_pobjs[h].valid) ? &g_pobjs[h] : nullptr;
}

void NoteBad(const char* what, uint32_t a, uint32_t b) {
    if (vgx_hsdn_bad < 16) {
        char line[160];
        std::snprintf(line, sizeof line, "hsfdirect: front end: %s (%u, %u)", what, static_cast<unsigned>(a), static_cast<unsigned>(b));
        std::fprintf(stderr, "%s\n", line);
    }
    vgx_hsdn_bad = vgx_hsdn_bad + 1;
}

bool DecodePobjGeometry(const HsdNativeBufUploadPkt* pkt, const HsdNativeAttrDesc* attrs,
                        NoInitBytes& outVtx, std::vector<uint16_t>& outIdx, PobjEntry& pe) {
    const uint8_t* dl = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(pkt->dl_ptr));
    const uint32_t dlBytes = pkt->dl_bytes;
    if (!dl || !dlBytes) return false;

    uint8_t vcd[26] = {};
    VtxAttrFmt vat[8][26] = {};
    ArrayRef savedArrays[26];
    std::memcpy(savedArrays, g.arrays, sizeof savedArrays);

    for (uint32_t i = 0; i < pkt->n_attrs; ++i) {
        const HsdNativeAttrDesc& a = attrs[i];
        int slot = a.attr;
        if (slot == 25) slot = 10; // GX_VA_NBT folds into A_NRM (10)
        if (slot < 0 || slot > 20) continue;
        vcd[slot] = a.attr_type;
        if (slot >= 9) {
            vat[0][slot] = VtxAttrFmt{a.comp_cnt, a.comp_type, a.frac};
            if (a.attr_type != 1 /* GX_DIRECT */) {
                const uint8_t* base = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(a.data_ptr));
                if (!base) {
                    std::memcpy(g.arrays, savedArrays, sizeof savedArrays);
                    return false;
                }
                const uint32_t bytes = a.array_bytes ? a.array_bytes : 0x7FFFFFFFu;
                g.arrays[slot] = ArrayRef{base, bytes, a.stride, a.is_le != 0};
            }
        }
    }

    g_planDirty = true;
    const Plan& plan = GetPlanIn(g_planCache, g_planDirty, vcd, vat, 0, false);
    if (!plan.valid || plan.streamSize == 0 || plan.layout.stride == 0) {
        std::memcpy(g.arrays, savedArrays, sizeof savedArrays);
        return false;
    }

    const uint32_t stride = plan.layout.stride;
    pe.layoutMask = plan.layoutMask;
    pe.vcdMtxMask = pkt->vcd_mtx_mask;
    pe.chunks.clear();
    pe.rowBoxes.clear();

    RowBounds rowBounds(pe.rowBoxes, (pkt->vcd_mtx_mask & 1u) == 0);
    std::vector<uint8_t> tmpVtx;
    std::vector<uint16_t> tmpIdx;
    uint8_t maxRow = pkt->max_mtx_row;

    // Weld vertices per <= 65535-vertex chunk using an open-addressed hash table on vertex bytes.
    struct WeldTable {
        uint32_t stride = 0;
        std::vector<uint8_t> vtx;
        std::vector<uint32_t> buckets;
        std::vector<uint32_t> next;
        std::vector<uint64_t> hashes;

        void Reset(uint32_t s) {
            stride = s;
            vtx.clear();
            buckets.assign(1024, ~0u);
            next.clear();
            hashes.clear();
        }
        uint32_t Count() const { return static_cast<uint32_t>(hashes.size()); }
        void Rehash(uint32_t newCap) {
            buckets.assign(newCap, ~0u);
            const uint32_t mask = newCap - 1u;
            for (uint32_t i = 0; i < hashes.size(); ++i) {
                const uint32_t b = static_cast<uint32_t>(hashes[i]) & mask;
                next[i] = buckets[b];
                buckets[b] = i;
            }
        }
        uint16_t Insert(const uint8_t* v) {
            const uint64_t h = XXH3_64bits(v, stride);
            if (hashes.size() * 2u >= buckets.size()) {
                Rehash(static_cast<uint32_t>(buckets.size()) * 2u);
            }
            const uint32_t mask = static_cast<uint32_t>(buckets.size()) - 1u;
            const uint32_t b = static_cast<uint32_t>(h) & mask;
            for (uint32_t idx = buckets[b]; idx != ~0u; idx = next[idx]) {
                if (hashes[idx] == h && std::memcmp(vtx.data() + static_cast<size_t>(idx) * stride, v, stride) == 0) {
                    return static_cast<uint16_t>(idx);
                }
            }
            const uint32_t id = static_cast<uint32_t>(hashes.size());
            const size_t off = vtx.size();
            vtx.resize(off + stride);
            std::memcpy(vtx.data() + off, v, stride);
            hashes.push_back(h);
            next.push_back(buckets[b]);
            buckets[b] = id;
            return static_cast<uint16_t>(id);
        }
    } weld;
    weld.Reset(stride);

    std::vector<uint16_t> chunkIdx;
    const uint32_t* const partEnd = reinterpret_cast<const uint32_t*>(attrs + pkt->n_attrs);
    uint32_t part = 0;
    auto NotePart = [&](size_t before) { // (indices from `before` on in the open chunk belong to the current part)
        if (!pkt->n_parts || chunkIdx.size() == before) return;
        const PobjEntry::Seg s{static_cast<uint16_t>(part), static_cast<uint16_t>(pe.chunks.size()),
                               static_cast<uint32_t>(outIdx.size() + before), static_cast<uint32_t>(chunkIdx.size() - before)};
        if (!pe.segs.empty() && pe.segs.back().part == s.part && pe.segs.back().chunk == s.chunk) pe.segs.back().n += s.n;
        else pe.segs.push_back(s);
    };
    auto FlushChunk = [&]() {
        if (chunkIdx.empty() || weld.Count() == 0) return;
        const size_t vOff = outVtx.size();
        const size_t iOff = outIdx.size();
        outVtx.resize(vOff + weld.vtx.size());
        std::memcpy(outVtx.data() + vOff, weld.vtx.data(), weld.vtx.size());
        outIdx.insert(outIdx.end(), chunkIdx.begin(), chunkIdx.end());
        pe.chunks.push_back(hsdn_bridge::Chunk{static_cast<uint32_t>(vOff), weld.Count(),
                                               static_cast<uint32_t>(iOff), static_cast<uint32_t>(chunkIdx.size())});
        weld.Reset(stride);
        chunkIdx.clear();
    };

    for (uint32_t pos = 0; pos < dlBytes;) {
        while (part + 1u < pkt->n_parts && pos >= partEnd[part]) ++part;
        const uint8_t op = dl[pos++];
        if (op == 0x00) continue;
        if (op < 0x80 || (op & 7u) != 0) {
            std::memcpy(g.arrays, savedArrays, sizeof savedArrays);
            return false;
        }
        if (dlBytes - pos < 2) break;
        const uint32_t cnt = be16(dl + pos);
        pos += 2;
        const uint32_t needBytes = cnt * plan.streamSize;
        if (dlBytes - pos < needBytes) break;
        if (cnt > 0) {
            const uint32_t nIdx = PrimIndices(op & 0xF8u, cnt, 0, nullptr);
            if (nIdx > 0) {
                tmpVtx.resize(static_cast<size_t>(cnt) * stride);
                std::memset(tmpVtx.data(), 0, tmpVtx.size());
                DecodeVertices(plan, dl + pos, cnt, tmpVtx.data(), nullptr);
                const uint32_t decMax = (pkt->vcd_mtx_mask & 1u) ? LastDecodedPosMtxMax() : 0u;
                if (decMax > maxRow) maxRow = static_cast<uint8_t>(std::min<uint32_t>(decMax, 63u));
                rowBounds.Add(tmpVtx.data(), cnt, stride);

                tmpIdx.resize(nIdx);
                PrimIndices(op & 0xF8u, cnt, 0, tmpIdx.data());

                if (weld.Count() + cnt > 65535u) {
                    FlushChunk();
                }
                std::vector<uint16_t> remap(cnt);
                for (uint32_t v = 0; v < cnt; ++v) {
                    remap[v] = weld.Insert(tmpVtx.data() + static_cast<size_t>(v) * stride);
                }
                chunkIdx.reserve(chunkIdx.size() + nIdx);
                const size_t before = chunkIdx.size();
                for (uint32_t k = 0; k < nIdx; ++k) {
                    chunkIdx.push_back(remap[tmpIdx[k]]);
                }
                NotePart(before);
            }
        }
        pos += needBytes;
    }
    FlushChunk();
    rowBounds.Finish();
    pe.maxMtxRow = maxRow;

    std::memcpy(g.arrays, savedArrays, sizeof savedArrays);
    return !pe.chunks.empty();
}

void EnsureMobjTextures(MobjEntry& me, MobjCold& mc, MobjVariant& v, const MobjVariantCold& vc) {
    if (!v.texMaskReady) {
        const FsKey& fs = vc.fsKey;
        uint8_t mask = 0;
        for (int s = 0; s < fs.numStages; ++s) {
            if (fs.stage[s].texEnable) mask |= static_cast<uint8_t>(1u << (fs.stage[s].texMap & 7));
        }
        for (int i = 0; i < fs.numIndStages; ++i) {
            mask |= static_cast<uint8_t>(1u << (fs.ind[i].texMap & 7));
        }
        v.texMask = mask;
        v.ciMask = static_cast<uint8_t>(mask & me.texIsCiMask);
        v.texMaskReady = true;
    }
    if (!g_copyAddrs.empty() && me.copyAddrScanEpoch != g_newCopyAddrEpoch) {
        bool uses = false;
        for (int m = 0; m < 8 && !uses; ++m) {
            const uint32_t addr3 = mc.snap.texRegs[m][3];
            if (!addr3) continue;
            for (uint32_t ca : g_copyAddrs) {
                if (ca == addr3) { uses = true; break; }
            }
        }
        me.usesCopyTex = uses;
        me.copyAddrScanEpoch = g_newCopyAddrEpoch;
    }
    const uint8_t mask = v.texMask;
    const uint8_t ci = v.ciMask;
    const uint64_t frame = hsdn_bridge::CurrentFrame();
    const hsdn_tex::CacheGens cg = hsdn_tex::GetCacheGens();
    const bool haveGuest = HaveGuestRam();
    const bool fastCacheOk = me.texResolved && me.texMask == mask &&
                             (!me.usesCopyTex || me.copiesGen == g_copyEpoch) &&
                             me.texCacheEraseGen == cg.erase &&
                             me.texCacheCopiesGen == cg.copies &&
                             me.texPatchGen == cg.patch &&
                             !cg.verify;
    if (fastCacheOk && me.texFrame == frame && haveGuest) {
        const uint64_t ep = GuestWriteEpochFe();
        if (ep != ~0ull && ep == me.texWriteEpoch) {
            bool hdReady = false;
            if (mc.texHdWaitMask & mask) {
                for (uint8_t bits = static_cast<uint8_t>(mc.texHdWaitMask & mask); bits != 0; bits &= static_cast<uint8_t>(bits - 1u)) {
                    const int m = __builtin_ctz(bits);
                    if (hsdn_tex::EntryHdWaitReady(mc.texEntry[m], (mc.texHdMask & (1u << m)) != 0)) {
                        hdReady = true;
                        break;
                    }
                }
            }
            if (!hdReady) {
                if (!ci) return;
                if (!me.usesGlobalTlut || hsdn_bridge::TlutLoadGen() == me.tlutGen) {
                    GuestFenceAfterEpoch();
                    bool tlutOk = true;
                    for (uint8_t bits = ci; bits != 0; bits &= static_cast<uint8_t>(bits - 1u)) {
                        const int m = __builtin_ctz(bits);
                        if (mc.snap.tlut65[m] != 0) {
                            if (!mc.tlutData[m]) { tlutOk = false; break; }
                            const uint64_t tg = GuestWriteGenerationFe(mc.tlutData[m], mc.tlutBytes[m]);
                            if (tg == ~0ull || tg != mc.tlutWriteGen[m]) { tlutOk = false; break; }
                        }
                    }
                    if (tlutOk) {
                        mc.tlutCheckedEpoch = ep;
                        return;
                    }
                }
            }
        }
    }

    uint8_t validMask = 0;
    if (fastCacheOk) {
        const uint64_t writeEpoch = haveGuest ? GuestWriteEpochFe() : ~0ull;
        const bool epochSame = (writeEpoch != ~0ull && me.texWriteEpoch == writeEpoch);
        const bool globalTlutOk = (!me.usesGlobalTlut || hsdn_bridge::TlutLoadGen() == me.tlutGen);
        const bool didFence = (!epochSame && haveGuest);
        if (didFence) GuestFenceAfterEpoch();
        bool allOk = true;
        for (uint8_t bits = mask; bits != 0; bits &= static_cast<uint8_t>(bits - 1u)) {
            const int m = __builtin_ctz(bits);
            if (mc.texEntry[m]) {
                if (me.texIsCiMask & (1u << m)) {
                    if (mc.snap.tlut65[m] == 0) {
                        if (!globalTlutOk) { allOk = false; continue; }
                    } else if (!epochSame || mc.tlutCheckedEpoch != writeEpoch) {
                        if (!mc.tlutData[m]) { allOk = false; continue; }
                        const uint64_t tGen = GuestWriteGenerationFe(mc.tlutData[m], mc.tlutBytes[m]);
                        if (tGen == ~0ull || tGen != mc.tlutWriteGen[m]) { allOk = false; continue; }
                    }
                }
                if (hsdn_tex::TouchEntryFenced(mc.texEntry[m], mc.texData[m], mc.texSize[m],
                                               (mc.texHdMask & (1u << m)) != 0, frame, writeEpoch, didFence)) {
                    validMask |= static_cast<uint8_t>(1u << m);
                    continue;
                }
            } else if (mc.texIsCopyMask & (1u << m)) {
                hsdn_tex::TouchCopyTexId(me.tex[m].texId, frame);
                validMask |= static_cast<uint8_t>(1u << m);
                continue;
            }
            allOk = false;
        }
        if (allOk) {
            me.texFrame = frame;
            me.texWriteEpoch = writeEpoch;
            mc.tlutCheckedEpoch = writeEpoch;
            return;
        }
    }

    bool sizeChanged = false;
    bool anyResolved = false;
    const bool maskChanged = (!me.texResolved || me.texMask != mask);
    if (maskChanged) {
        for (int m = 0; m < 8; ++m) {
            if (!(mask & (1u << m))) {
                me.tex[m] = TexBind{};
                mc.texW[m] = mc.texH[m] = 0;
                mc.texEntry[m] = nullptr;
                mc.texData[m] = nullptr;
                mc.texSize[m] = 0;
                mc.texHdMask &= static_cast<uint8_t>(~(1u << m));
                mc.texHdWaitMask &= static_cast<uint8_t>(~(1u << m));
                mc.texIsCopyMask &= static_cast<uint8_t>(~(1u << m));
                mc.tlutData[m] = nullptr;
                mc.tlutBytes[m] = 0;
                mc.tlutWriteGen[m] = ~0ull;
            }
        }
    }
    const uint64_t preResolveEpoch = haveGuest ? GuestWriteEpochFe() : ~0ull;
    if (haveGuest) GuestFenceAfterEpoch();
    for (uint8_t bits = mask; bits != 0; bits &= static_cast<uint8_t>(bits - 1u)) {
        const int m = __builtin_ctz(bits);
        if (!maskChanged && (validMask & (1u << m))) continue;
        mc.texEntry[m] = nullptr;
        mc.texData[m] = nullptr;
        mc.texSize[m] = 0;
        mc.texHdMask &= static_cast<uint8_t>(~(1u << m));
        mc.texHdWaitMask &= static_cast<uint8_t>(~(1u << m));
        mc.texIsCopyMask &= static_cast<uint8_t>(~(1u << m));
        mc.tlutData[m] = nullptr;
        mc.tlutBytes[m] = 0;
        mc.tlutWriteGen[m] = ~0ull;

        const uint16_t prevW = mc.texW[m], prevH = mc.texH[m];
        bool isHd = false, isCopy = false;
        const void* tlutData = nullptr;
        uint32_t tlutBytes = 0;
        hsdn_tex::ResolveSavedTexture(mc.snap.texRegs[m], (me.texIsCiMask & (1u << m)) != 0,
                                      mc.snap.tlut64[m], mc.snap.tlut65[m],
                                      me.tex[m], mc.texW[m], mc.texH[m],
                                      mc.texEntry[m], mc.texData[m], mc.texSize[m],
                                      isHd, isCopy, tlutData, tlutBytes);
        if (isHd) mc.texHdMask |= static_cast<uint8_t>(1u << m);
        if (hsdn_tex::EntryHasHdWait(mc.texEntry[m])) mc.texHdWaitMask |= static_cast<uint8_t>(1u << m);
        if (isCopy) mc.texIsCopyMask |= static_cast<uint8_t>(1u << m);
        if (tlutData && tlutBytes > 0) {
            mc.tlutData[m] = tlutData;
            mc.tlutBytes[m] = tlutBytes;
            mc.tlutWriteGen[m] = haveGuest ? GuestWriteGenerationFe(tlutData, tlutBytes) : ~0ull;
        }
        anyResolved = true;
        if (mc.texW[m] != prevW || mc.texH[m] != prevH) sizeChanged = true;
    }
    bool usesGlobal = false;
    for (uint8_t bits = ci; bits != 0; bits &= static_cast<uint8_t>(bits - 1u)) {
        const int m = __builtin_ctz(bits);
        if (mc.snap.tlut65[m] == 0) { usesGlobal = true; break; }
    }
    me.usesGlobalTlut = usesGlobal;
    if (sizeChanged) {
        bool anyInd = false;
        for (MobjVariant& mv : me.variants) {
            if (mv.fsHasInd) {
                mv.tevFrame = 0;
                mv.tevSlotValid = false;
                mv.indSizeDirty = true;
                anyInd = true;
            }
        }
        if (anyInd) me.tevDirty = true;
    }
    if ((anyResolved || maskChanged) && LodSamplerMode() != 0) {
        hsdn_bridge::FillLodSamplerFromSnapshot(mc.snap, vc.fsKey, me.tex);
    }
    const hsdn_tex::CacheGens cgAfter = hsdn_tex::GetCacheGens();
    me.texResolved = true;
    me.texMask = mask;
    me.ciMask = ci;
    me.texFrame = frame;
    me.texWriteEpoch = preResolveEpoch;
    mc.tlutCheckedEpoch = preResolveEpoch;
    me.copiesGen = g_copyEpoch;
    me.texCacheEraseGen = cgAfter.erase;
    me.texCacheCopiesGen = cgAfter.copies;
    me.texPatchGen = cgAfter.patch;
    me.tlutGen = usesGlobal ? hsdn_bridge::TlutLoadGen() : 0u;
}

inline void RefreshTexmDynPlan(MobjEntry& me, const hsdn_bridge::MobjSnapshot& snap) {
    bool any = false;
    for (int i = 0; i < 8; ++i) {
        me.texmDynCode[i] = 0;
        if (i < snap.numTexGens) {
            const uint8_t ti = snap.tgTi[i];
            if (ti < 30u && (ti % 3u) == 0 && (ti / 3u) < HSDN_MAX_PAL_MTX) {
                me.texmDynCode[i] = static_cast<uint8_t>(1u + (ti / 3u));
                any = true;
            } else if (ti >= 30u && ti < 60u && ((ti - 30u) % 3u) == 0 && ((ti - 30u) / 3u) < HSDN_MAX_PAL_MTX) {
                me.texmDynCode[i] = static_cast<uint8_t>(11u + ((ti - 30u) / 3u));
                any = true;
            }
        }
    }
    me.texmHasDyn = any;
}

inline void PopulateVariantHotMeta(MobjVariant& v, const MobjVariantCold& vc) {
    v.fsHasFog = (vc.fsKey.fog != 0);
    v.fsHasInd = (vc.fsKey.numIndStages > 0);
    v.fsIndPre = vc.fsKey.indPre();
    uint32_t lightVecs = 0;
    v.lightMeta = hsdn_bridge::LiveLightMeta(vc.vsKey, lightVecs);
    v.lightHasVecs = (lightVecs > 0);
    bool needPal = vc.vsKey.perVtxPos != 0 && !IsHsfSkin(vc.vsKey.perVtxPos); // (an HSF skin brings its bones: HandleBones)
    for (int i = 0; i < vc.vsKey.numTexGens; ++i) needPal |= (vc.vsKey.tg[i].perVtxMtx != 0);
    v.needPal = needPal;
    if (needPal) {
        uint32_t pr = 64, nr = 32;
        hsdn_bridge::PalDimsOf(vc.vsKey, pr, nr);
        v.palPosRows = static_cast<uint8_t>(pr);
        v.palNrmRows = static_cast<uint8_t>(nr);
    } else {
        v.palPosRows = 0;
        v.palNrmRows = 0;
    }
}

inline void RefreshIndTexSizeIfDirty(const MobjCold& mc, MobjVariant& v, MobjVariantCold& vc) {
    if (!(v.fsHasInd && v.indSizeDirty)) return;
    if (v.fsIndPre) {
        uint16_t fsId2 = 0, vsId2 = 0;
        FsKey fs2{}; VsKey vs2{}; RenderState rs2{};
        float texm2[192]; uint32_t tmLen2 = 0;
        hsdn_bridge::ResolveFromSnapshotTexSize(mc.snap, v.vcdMtxMask, v.palCls, v.fogBits,
                                                mc.texW, mc.texH,
                                                fsId2, vsId2, fs2, vs2, rs2, vc.tevBlock, texm2, tmLen2);
    } else {
        for (int m = 0; m < 8; ++m) {
            vc.tevBlock[TEV_TEXSIZE + m * 2]     = mc.texW[m] ? static_cast<float>(mc.texW[m]) : 1.0f;
            vc.tevBlock[TEV_TEXSIZE + m * 2 + 1] = mc.texH[m] ? static_cast<float>(mc.texH[m]) : 1.0f;
        }
    }
    v.indSizeDirty = false;
}

uint32_t GetOrResolveVariant(MobjEntry& me, MobjCold& mc, uint16_t vcdMtxMask, uint8_t palCls, uint8_t fogBits) {
    const uint16_t liveTrim = VsTrimTracked()
        ? static_cast<uint16_t>((static_cast<uint16_t>(g.ltCos1) << 8) | g.ltDist1)
        : 0u;
    if (me.lastVarIdx < me.variants.size()) {
        const MobjVariant& v = me.variants[me.lastVarIdx];
        if (v.vcdMtxMask == vcdMtxMask && v.palCls == palCls && v.fogBits == fogBits && v.ltTrim == liveTrim) {
            return me.lastVarIdx;
        }
    }
    for (size_t i = 0; i < me.variants.size(); ++i) {
        const MobjVariant& v = me.variants[i];
        if (v.vcdMtxMask == vcdMtxMask && v.palCls == palCls && v.fogBits == fogBits && v.ltTrim == liveTrim) {
            me.lastVarIdx = static_cast<uint16_t>(i);
            return static_cast<uint32_t>(i);
        }
    }
    const uint32_t varIdx = static_cast<uint32_t>(me.variants.size());
    me.lastVarIdx = static_cast<uint16_t>(varIdx);
    me.variants.emplace_back();
    mc.variantsCold.emplace_back();
    MobjVariant& v = me.variants.back();
    MobjVariantCold& vc = mc.variantsCold.back();
    v.vcdMtxMask = vcdMtxMask;
    v.palCls = palCls;
    v.fogBits = fogBits;
    v.ltTrim = liveTrim;
    v.persistTevId = AllocPersistTevId();
    hsdn_bridge::ResolveFromSnapshot(mc.snap, vcdMtxMask, palCls, fogBits,
                                     v.fsId, v.vsId, vc.fsKey, vc.vsKey,
                                     v.baseRs, vc.tevBlock, vc.texmBlock, v.texmLen);
    if (me.solidBlend || me.solidTest) v.solidFs = hsdn_bridge::ProvenSolid(v.fsId, me.solidBlend, me.solidTest, v.baseRs);
    v.tevLen = static_cast<uint32_t>(FsTevCount(vc.fsKey)) * 4u;
    if (v.texmLen > 0) v.persistTexmId = AllocPersistTexmId();
    PopulateVariantHotMeta(v, vc);
    EnsureMobjTextures(me, mc, v, vc);
    if (v.fsHasInd) {
        v.indSizeDirty = true;
        RefreshIndTexSizeIfDirty(mc, v, vc);
    }
    return varIdx;
}

// (hsfdirect) The packet says how the game believes the lists are to be read. They were called just before it, so what they were really read with is still in the
// registers: the formats, addresses, strides and byte order of every attribute must be the same, or the object stays on the old path.
bool ReadAsDrawn(const HsdNativeBufUploadPkt* pkt, const HsdNativeAttrDesc* attrs) {
    SyncVertexArraysSlow();
    const char* what = nullptr;
    int at = -1;
    for (int slot = 0; slot <= 20 && !what; ++slot) {
        const HsdNativeAttrDesc* a = nullptr;
        for (uint32_t i = 0; i < pkt->n_attrs; ++i)
            if (attrs[i].attr == slot) a = &attrs[i];
        at = slot;
        if (g.vcd[slot] != (a ? a->attr_type : 0)) { what = "descriptor"; break; }
        if (!a) continue;
        const VtxAttrFmt& f = g.vat[0][slot];
        const ArrayRef& r = g.arrays[slot];
        // (an RGBA8 colour and a normal have no fraction of their own)
        if (f.cnt != a->comp_cnt || f.type != a->comp_type || (slot != 10 && slot != 11 && slot != 12 && f.frac != a->frac)) what = "format";
        else if (r.data != reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(a->data_ptr))) what = "address";
        else if (r.stride != a->stride) what = "stride";
        else if (r.le != (a->is_le != 0)) what = "byte order";
    }
    if (!what) return true;
    static int said = 0;
    if (said < 12) {
        ++said;
        std::fprintf(stderr, "hsfdirect: lists stay on the old path: %s of attribute %d differs from how they were drawn\n", what, at);
    }
    return false;
}

void HandleBufUpload(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeBufUploadPkt*>(pktBytes);
    const auto* attrs = reinterpret_cast<const HsdNativeAttrDesc*>(pkt + 1);
    const uint32_t h = pkt->buf_handle;
    if (h == 0) return;
    if (h >= g_pobjs.size()) g_pobjs.resize(h + 1);
    PobjEntry& pe = g_pobjs[h];
    if (pe.valid && pe.vgxBufId) {
        hsdn_bridge::EmitStaticBufFree(pe.vgxBufId);
        FreeHsdnBufId(pe.vgxBufId);
    }
    pe = PobjEntry{};
    if (pkt->n_parts && !ReadAsDrawn(pkt, attrs)) return;
    const uint32_t newBufId = AllocHsdnBufId();

    NoInitBytes vtx;
    std::vector<uint16_t> idx;
    if (!DecodePobjGeometry(pkt, attrs, vtx, idx, pe)) {
        pe.valid = false;
        FreeHsdnBufId(newBufId);
        return;
    }
    pe.vgxBufId = newBufId;
    pe.valid = true;
    for (uint32_t i = 0; i < pkt->n_attrs; ++i)
        if (attrs[i].attr == 20) pe.rowBoxes.clear(); // (HSF skin: these are the bind pose, nobody here knows where they end up)
    hsdn_bridge::EmitStaticBufUpload(pe.vgxBufId, std::move(vtx), std::move(idx), h < 4096u ? &vgx_hsdn_buf_ok[h] : nullptr);
    if (h < 4096u) __atomic_store_n(&vgx_hsdn_buf_ok[h], pkt->hdr.flags, __ATOMIC_RELEASE);
}

void HandleBufFree(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeBufFreePkt*>(pktBytes);
    if (PobjEntry* pe = GetPobj(pkt->buf_handle)) {
        if (pe->vgxBufId) {
            hsdn_bridge::EmitStaticBufFree(pe->vgxBufId);
            FreeHsdnBufId(pe->vgxBufId);
        }
        *pe = PobjEntry{};
    }
}

void SyncMobjHotSummary(MobjEntry& me, const hsdn_bridge::MobjSnapshot& snap) {
    std::memcpy(me.xfChan, &snap.xfReg[0x0A], 4u * sizeof(uint32_t));
    me.numTexGens = snap.numTexGens;
    uint8_t ciBits = 0;
    for (int m = 0; m < 8; ++m) {
        if (snap.texIsCi[m]) ciBits |= static_cast<uint8_t>(1u << m);
    }
    me.texIsCiMask = ciBits;
}

void HandleMobjReg(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeMobjRegPkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    if (h == 0) return;
    if (h >= g_mobjs.size()) {
        g_mobjs.resize(h + 1);
        g_mobjCold.resize(h + 1);
    }
    MobjEntry& me = g_mobjs[h];
    MobjCold& mc = g_mobjCold[h];
    const bool wasValid = me.valid;
    ReleaseMobjPersistSlots(me);
    me = MobjEntry{};
    mc = MobjCold{};

    const uint8_t* p = reinterpret_cast<const uint8_t*>(pkt + 1);
    const uint32_t metaBytes = (static_cast<uint32_t>(pkt->n_tobj) * 2u + 3u) & ~3u;
    const uint8_t* scratch = p + metaBytes;
    if (!hsdn_bridge::CaptureMobjSnapshot(scratch, pkt->scratch_bytes, mc.snap)) {
        me.valid = false;
        if (wasValid && g_liveMobjCount > 0 && --g_liveMobjCount == 0) ResetAllPersistPools();
        return;
    }
    SyncMobjHotSummary(me, mc.snap);
    RefreshTexmDynPlan(me, mc.snap);
    me.valid = true;
    if (!wasValid) ++g_liveMobjCount;
}

void SceneReset() {
    for (PobjEntry& pe : g_pobjs) {
        if (pe.valid && pe.vgxBufId) {
            hsdn_bridge::EmitStaticBufFree(pe.vgxBufId);
            FreeHsdnBufId(pe.vgxBufId);
        }
    }
    std::vector<PobjEntry>().swap(g_pobjs);
    for (MobjEntry& me : g_mobjs) {
        if (me.valid) {
            ReleaseMobjPersistSlots(me);
        }
    }
    std::vector<MobjEntry>().swap(g_mobjs);
    std::vector<MobjCold>().swap(g_mobjCold);
    g_liveMobjCount = 0;
    ResetAllPersistPools();
    g_copyAddrs.clear();
    ++g_copyEpoch;
    ++g_newCopyAddrEpoch;
    g_projFrame = 0;
    g_projGen = 0;
    g_projOff = kNoBlock;
    g_vpScFrame = 0;
    g_vpScGen = 0;
    g_lastTevEpoch = 0;
    g_lastTevLen = 0;
    g_lastTevOff = kNoBlock;
    g_localMtxEpoch = 0;
    g_localMtxState.Reset();
    g_lastLightEpoch = 0;
    g_lastLightGen = 0;
    g_lastLightOff = kNoBlock;
    for (EpochLightCacheEntry& e : g_epochLightCache) e = EpochLightCacheEntry{};
    for (LightSigCacheEntry& s : g_lightSigCache) s = LightSigCacheEntry{};
}

void HandleMobjFree(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeMobjFreePkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    if (h == 0 && (pkt->hdr.flags & 1u)) {
        SceneReset();
        return;
    }
    if (MobjEntry* me = GetMobj(h)) {
        ReleaseMobjPersistSlots(*me);
        *me = MobjEntry{};
        g_mobjCold[h] = MobjCold{};
        if (g_liveMobjCount > 0 && --g_liveMobjCount == 0) ResetAllPersistPools();
    }
}

void HandleMobjPatch(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeMobjPatchPkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    MobjEntry* me = GetMobj(h);
    if (!me) return;
    MobjCold& mc = g_mobjCold[h];
    const uint8_t flags = pkt->hdr.flags;
    if (flags & HSDN_PATCH_MAT_COL) {
        if ((mc.snap.xfReg[0x0C] ^ pkt->mat_rgba) & 0xFFu) me->solidBlend = me->solidTest = false;
        mc.snap.xfReg[0x0C] = pkt->mat_rgba;
        me->xfChan[2] = pkt->mat_rgba;
        me->lightDirty = true;
        for (MobjVariant& v : me->variants) v.lightFrame = 0;
    }
    if (flags & HSDN_PATCH_AMB_COL) {
        mc.snap.xfReg[0x0A] = pkt->amb_rgba;
        me->xfChan[0] = pkt->amb_rgba;
        me->lightDirty = true;
        for (MobjVariant& v : me->variants) v.lightFrame = 0;
    }
    if (flags & HSDN_PATCH_PE_MISC) {
        const uint32_t prevAc = mc.snap.bp[0xF3];
        const uint32_t c0 = (prevAc >> 16) & 7u;
        const uint32_t c1 = (prevAc >> 19) & 7u;
        const uint32_t op = (prevAc >> 22) & 3u;
        const bool wasAtAlways = AlphaTestAlwaysPasses(
            c0, static_cast<int>(prevAc & 0xFFu), op, c1, static_cast<int>((prevAc >> 8) & 0xFFu));
        const bool nowAtAlways = AlphaTestAlwaysPasses(
            c0, static_cast<int>(pkt->ref0), op, c1, static_cast<int>(pkt->ref1));
        const uint32_t prevDst = mc.snap.bp[0x42];
        const bool wasDstZero = (prevDst & 0xFFu) == 0;
        const bool nowDstZero = pkt->dst_alpha == 0;
        mc.snap.bp[0xF3] = (prevAc & ~0xFFFFu) |
                           static_cast<uint32_t>(pkt->ref0) |
                           (static_cast<uint32_t>(pkt->ref1) << 8);
        mc.snap.bp[0x42] = (prevDst & ~0xFFu) | static_cast<uint32_t>(pkt->dst_alpha);
        if (wasDstZero != nowDstZero || wasAtAlways != nowAtAlways) {
            ReleaseMobjPersistSlots(*me);
            me->variants.clear(); me->solidBlend = me->solidTest = false;
            mc.variantsCold.clear();
            me->lastVarIdx = 0;
        } else {
            for (size_t i = 0; i < me->variants.size(); ++i) {
                MobjVariant& v = me->variants[i];
                MobjVariantCold& vc = mc.variantsCold[i];
                vc.tevBlock[TEV_MISC + 0] = static_cast<float>(pkt->ref0);
                vc.tevBlock[TEV_MISC + 1] = static_cast<float>(pkt->ref1);
                vc.tevBlock[TEV_MISC + 2] = static_cast<float>(pkt->dst_alpha) / 255.0f;
                hsdn_bridge::PatchAtFastTev(vc.fsKey, vc.tevBlock);
                v.tevFrame = 0;
                v.tevSlotValid = false;
            }
        }
        me->tevDirty = true;
    }
    if ((flags & HSDN_PATCH_TEXMTX) && pkt->n_texmtx > 0) {
        const auto* tm = reinterpret_cast<const HsdNativeMobjPatchTexMtx*>(pkt + 1);
        for (uint32_t i = 0; i < pkt->n_texmtx; ++i) {
            if (tm[i].is_post) {
                const uint32_t row = (tm[i].mtx_id >= 64u) ? (tm[i].mtx_id - 64u) : 0u;
                for (int r = 0; r < 3 && row + r < 64u; ++r) {
                    std::memcpy(mc.snap.xfPost[row + r], &tm[i].mtx[r * 4], 16);
                }
            } else {
                const uint32_t row = tm[i].mtx_id;
                for (int r = 0; r < 3 && row + r < 64u; ++r) {
                    std::memcpy(mc.snap.xfPos[row + r], &tm[i].mtx[r * 4], 16);
                }
            }
        }
        for (size_t i = 0; i < me->variants.size(); ++i) {
            MobjVariant& v = me->variants[i];
            MobjVariantCold& vc = mc.variantsCold[i];
            if (v.texmLen > 0) {
                for (int j = 0; j < mc.snap.numTexGens && j < 8; ++j) {
                    const uint32_t ti = mc.snap.tgTi[j];
                    const uint32_t po = mc.snap.tgPo[j];
                    for (int r = 0; r < 3; ++r) {
                        std::memcpy(&vc.texmBlock[j * 12 + r * 4], mc.snap.xfPos[ti + r < 64 ? ti + r : 63], 16);
                        if (v.texmLen > 96u) {
                            std::memcpy(&vc.texmBlock[96 + j * 12 + r * 4], mc.snap.xfPost[po + r < 64 ? po + r : 63], 16);
                        }
                    }
                }
                v.texmFrame = 0;
                v.texmSlotValid = false;
            }
        }
        me->texmDirty = true;
    }
}

void HandleMobjPatchScratch(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeMobjPatchScratchPkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    MobjEntry* me = GetMobj(h);
    if (!me) return;
    MobjCold& mc = g_mobjCold[h];
    const uint8_t* scratch = reinterpret_cast<const uint8_t*>(pkt + 1);
    uint32_t flags = 0;
    if (!hsdn_bridge::PatchMobjSnapshotFromScratch(scratch, pkt->scratch_bytes, mc.snap, flags)) {
        return;
    }
    SyncMobjHotSummary(*me, mc.snap);
    RefreshTexmDynPlan(*me, mc.snap);
    const bool oorChanged = (flags & hsdn_bridge::kPatchOorChanged) != 0;
    const bool texChanged = (flags & hsdn_bridge::kPatchTexChanged) != 0;
    const bool fullChanged = (flags & hsdn_bridge::kPatchFullChanged) != 0;
    const bool tevColChanged = (flags & hsdn_bridge::kPatchTevColChanged) != 0;
    const bool lightChanged = (flags & hsdn_bridge::kPatchLightChanged) != 0;
    if (flags) me->solidBlend = me->solidTest = false;
    if (oorChanged) {
        ReleaseMobjPersistSlots(*me);
        me->variants.clear(); me->solidBlend = me->solidTest = false;
        mc.variantsCold.clear();
        me->lastVarIdx = 0;
    } else if (!texChanged && !fullChanged) {
        for (size_t i = 0; i < me->variants.size(); ++i) {
            MobjVariant& v = me->variants[i];
            MobjVariantCold& vc = mc.variantsCold[i];
            if (tevColChanged) {
                hsdn_bridge::RebuildTevColorsFromSnapshot(mc.snap, vc.fsKey, vc.tevBlock);
                v.tevFrame = 0;
                v.fogGen = 0;
                v.tevSlotValid = false;
            }
            if (lightChanged) {
                v.lightFrame = 0;
            }
        }
    } else {
        for (size_t i = 0; i < me->variants.size(); ++i) {
            MobjVariant& v = me->variants[i];
            MobjVariantCold& vc = mc.variantsCold[i];
            uint16_t dummyW[8] = {1, 1, 1, 1, 1, 1, 1, 1};
            uint16_t dummyH[8] = {1, 1, 1, 1, 1, 1, 1, 1};
            if (me->texResolved) {
                for (int m = 0; m < 8; ++m) {
                    if (mc.texW[m]) dummyW[m] = mc.texW[m];
                    if (mc.texH[m]) dummyH[m] = mc.texH[m];
                }
            }
            uint16_t fsId = 0, vsId = 0;
            FsKey fs{}; VsKey vs{}; RenderState rs{};
            float tev[128], texm[192]; uint32_t tmLen = 0;
            hsdn_bridge::ResolveFromSnapshotTexSize(mc.snap, v.vcdMtxMask, v.palCls, v.fogBits,
                                                    dummyW, dummyH,
                                                    fsId, vsId, fs, vs, rs, tev, texm, tmLen);
            std::memcpy(vc.tevBlock, tev, sizeof vc.tevBlock);
            std::memcpy(vc.texmBlock, texm, sizeof vc.texmBlock);
            v.texmLen = tmLen;
            if (v.texmLen > 0 && v.persistTexmId == kNoBlock) {
                v.persistTexmId = AllocPersistTexmId();
            }
            v.baseRs = rs;
            v.fsId = fsId;
            v.solidFs = 0xFFFFu;
            v.vsId = vsId;
            vc.fsKey = fs;
            vc.vsKey = vs;
            v.tevLen = static_cast<uint32_t>(FsTevCount(vc.fsKey)) * 4u;
            PopulateVariantHotMeta(v, vc);
            v.resolvedFs[0] = v.resolvedFs[1] = v.resolvedFs[2] = v.resolvedFs[3] = 0xFFFFu;
            v.texMaskReady = false;
            v.tevFrame = 0;
            v.fogGen = 0;
            v.tevSlotValid = false;
            v.texmFrame = 0;
            v.texmSlotValid = false;
            v.lightFrame = 0;
            v.lightGen = 0;
            v.notedCullMask[0] = v.notedCullMask[1] = v.notedCullMask[2] = v.notedCullMask[3] = 0;
            v.notedLayoutMask = 0;
            v.indSizeDirty = false;
        }
    }
    if (texChanged) {
        me->texResolved = false;
        me->texWriteEpoch = ~0ull;
        mc.tlutCheckedEpoch = ~0ull;
        me->copyAddrScanEpoch = 0;
    }
    if (oorChanged || fullChanged || texChanged || tevColChanged) me->tevDirty = true;
    if (oorChanged || fullChanged || texChanged || lightChanged) me->lightDirty = true;
}

void HandleMobjPatchTev(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeMobjPatchTevPkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    MobjEntry* me = GetMobj(h);
    if (!me) return;
    MobjCold& mc = g_mobjCold[h];
    bool anyChanged = false;
    uint8_t mask = pkt->reg_mask & 0x7Fu;
    while (mask) {
        const int slot = __builtin_ctz(mask);
        mask &= static_cast<uint8_t>(mask - 1u);
        const uint32_t c = pkt->rgba[slot];
        const int r = static_cast<int>((c >> 24) & 0xFFu);
        const int g = static_cast<int>((c >> 16) & 0xFFu);
        const int b = static_cast<int>((c >> 8) & 0xFFu);
        const int a = static_cast<int>(c & 0xFFu);
        if (slot < 4) {
            int* d = mc.snap.tevKonst[slot];
            if (d[0] != r || d[1] != g || d[2] != b || d[3] != a) {
                if (d[3] != a) me->solidBlend = me->solidTest = false;
                d[0] = r;
                d[1] = g;
                d[2] = b;
                d[3] = a;
                anyChanged = true;
            }
            const int bpBase = 0xE0 + slot * 2;
            mc.snap.bp[bpBase + 0] = 0x800000u | (static_cast<uint32_t>(a) << 12) | static_cast<uint32_t>(r);
            mc.snap.bp[bpBase + 1] = 0x800000u | (static_cast<uint32_t>(g) << 12) | static_cast<uint32_t>(b);
        } else {
            const int regIdx = slot - 3;
            int* d = mc.snap.tevReg[regIdx];
            if (d[0] != r || d[1] != g || d[2] != b || d[3] != a) {
                if (d[3] != a) me->solidBlend = me->solidTest = false;
                d[0] = r;
                d[1] = g;
                d[2] = b;
                d[3] = a;
                anyChanged = true;
            }
            const int bpBase = 0xE0 + regIdx * 2;
            mc.snap.bp[bpBase + 0] = (static_cast<uint32_t>(a) << 12) | static_cast<uint32_t>(r);
            mc.snap.bp[bpBase + 1] = (static_cast<uint32_t>(g) << 12) | static_cast<uint32_t>(b);
        }
    }
    if (!anyChanged) return;
    if (mc.snap.tevOor) {
        uint8_t newOor = 0;
        for (int i = 0; i < 4; ++i) {
            for (int c = 0; c < 4; ++c) {
                if (static_cast<unsigned>(mc.snap.tevReg[i][c]) > 255u) newOor = 1;
            }
        }
        if (newOor != mc.snap.tevOor) {
            mc.snap.tevOor = newOor;
            ReleaseMobjPersistSlots(*me);
            me->variants.clear(); me->solidBlend = me->solidTest = false;
            mc.variantsCold.clear();
            me->lastVarIdx = 0;
            me->tevDirty = true;
            return;
        }
    }
    for (size_t i = 0; i < me->variants.size(); ++i) {
        MobjVariant& v = me->variants[i];
        MobjVariantCold& vc = mc.variantsCold[i];
        hsdn_bridge::RebuildTevColorsFromSnapshot(mc.snap, vc.fsKey, vc.tevBlock);
        v.tevFrame = 0;
        v.fogGen = 0;
        v.tevSlotValid = false;
    }
    me->tevDirty = true;
}

// (hsfdirect) Poses for the vertex shader. The uniform block is made at the first draw of a picture that uses one, once for each of the shaders' three sizes.
struct BoneBank {
    float m[kHsfSkinBones * 12] = {};
    uint64_t epoch[3] = {};
    uint32_t off[3] = {kNoBlock, kNoBlock, kNoBlock};
};
std::vector<BoneBank> g_bones;
void HandleBones(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeBonesPkt*>(pktBytes);
    if (pkt->bank >= 64u || pkt->n_bones > kHsfSkinBones) return;
    if (g_bones.empty()) g_bones.resize(64);
    BoneBank& b = g_bones[pkt->bank];
    std::memcpy(b.m, pkt + 1, pkt->n_bones * 48u);
    for (uint64_t& e : b.epoch) e = 0;
}
uint32_t BonesBlock(uint32_t bank, int perVtxPos, uint64_t epoch) {
    if (bank >= g_bones.size()) return kNoBlock;
    BoneBank& b = g_bones[bank];
    const int c = perVtxPos <= 10 ? 0 : perVtxPos <= 12 ? 2 : 1;
    if (b.epoch[c] != epoch || b.off[c] == kNoBlock) {
        b.off[c] = hsdn_bridge::PushUniBlock(UB_PAL, b.m, static_cast<uint32_t>(HsfSkinRows(perVtxPos)) * 4u);
        b.epoch[c] = epoch;
    }
    return b.off[c];
}

// (hsfdirect) The material of the draw just before the packet becomes template `mobj_handle`.
void HandleMobjCapture(const uint8_t* pktBytes) {
    static hsdn_bridge::LiveMaterial lm;
    const auto* pkt = reinterpret_cast<const HsdNativeMobjCapturePkt*>(pktBytes);
    const uint32_t h = pkt->mobj_handle;
    if (h == 0) return;
    const char* why = nullptr;
    if (vgx_skip_draws || !hsdn_bridge::CaptureLive(lm, &why)) {
        static int said = 0;
        if (said < 12) {
            char line[120];
            ++said;
            std::snprintf(line, sizeof line, "hsfdirect: a material stays on the old path: %s", why ? why : "undrawn step");
            std::fprintf(stderr, "%s\n", line);
        }
        return;
    }
    if (h >= g_mobjs.size()) {
        g_mobjs.resize(h + 64);
        g_mobjCold.resize(h + 64);
    }
    MobjEntry& me = g_mobjs[h];
    MobjCold& mc = g_mobjCold[h];
    if (!me.valid) ++g_liveMobjCount;
    ReleaseMobjPersistSlots(me);
    me = MobjEntry{};
    mc = MobjCold{};
    mc.snap = lm.snap;
    SyncMobjHotSummary(me, mc.snap);
    RefreshTexmDynPlan(me, mc.snap);
    me.valid = true;
    me.variants.emplace_back();
    mc.variantsCold.emplace_back();
    MobjVariant& v = me.variants.back();
    MobjVariantCold& vc = mc.variantsCold.back();
    v.vcdMtxMask = 0;
    v.palCls = hsdn_bridge::PalClassOf(0, false);
    v.fogBits = hsdn_bridge::LiveFogBits();
    v.ltTrim = VsTrimTracked() ? static_cast<uint16_t>((static_cast<uint16_t>(g.ltCos1) << 8) | g.ltDist1) : 0u;
    v.fsId = lm.fsId;
    v.vsId = lm.vsId;
    vc.fsKey = lm.fs;
    vc.vsKey = lm.vs;
    v.baseRs = lm.rs;
    v.drop = lm.drop != 0;
    me.solidBlend = lm.blendOff != 0; me.solidTest = lm.atPass != 0;
    std::memcpy(vc.tevBlock, lm.tev, sizeof vc.tevBlock);
    std::memcpy(vc.texmBlock, lm.texm, sizeof vc.texmBlock);
    v.texmLen = lm.texmLen;
    v.tevLen = static_cast<uint32_t>(FsTevCount(vc.fsKey)) * 4u;
    v.persistTevId = AllocPersistTevId();
    if (v.texmLen > 0) v.persistTexmId = AllocPersistTexmId();
    PopulateVariantHotMeta(v, vc);
    const bool msaa2 = (port_vgx_efb_samples && port_vgx_efb_samples() >= 2);
    // (the shader as the draw's own proofs chose it: opaque, alpha test that always passes, ...)
    v.resolvedFs[static_cast<uint8_t>((lm.efbAlpha ? 1u : 0u) | (msaa2 ? 2u : 0u))] = lm.useFs;
    EnsureMobjTextures(me, mc, v, vc);
    if (h < 4096u) __atomic_store_n(&vgx_hsdn_mat_ok[h], pkt->hdr.flags, __ATOMIC_RELEASE);
}

// Which of the 32 floats of the TEV registers and constants the shader's stages name (bit = register * 4 + component; constants from 16).
uint32_t TevFloatsRead(const FsKey& fs) {
    uint32_t m = 0xFu; // (the previous-stage register: always looked at)
    auto konst = [&m](uint32_t sel) {
        if (sel >= 16u) m |= 1u << (16u + ((sel - 16u) & 3u) * 4u + ((sel - 16u) >> 2));
        else if (sel >= 12u) m |= 0x7u << (16u + (sel - 12u) * 4u);
    };
    for (int s = 0; s < fs.numStages && s < 16; ++s) {
        for (int i = 0; i < 4; ++i) {
            const uint32_t c = (fs.stage[s].color >> (i * 4)) & 15u, a = (fs.stage[s].alpha >> (4 + i * 3)) & 7u;
            if (c < 8u) m |= (c & 1u) ? 8u << ((c >> 1) * 4u) : 7u << ((c >> 1) * 4u);
            else if (c == 14u) konst(fs.stage[s].kcsel);
            if (a < 4u) m |= 8u << (a * 4u);
            else if (a == 6u) konst(fs.stage[s].kasel);
        }
    }
    return m;
}

// (hsfdirect, MP5_HSF_DIRECT=2) The template and the patch data of a draw packet against the list call just before it.
void VerifyDraw(const HsdNativeDrawPobjPkt* pkt, const MobjEntry& me, const MobjVariant& v, const MobjVariantCold& vc, const RenderState& rs, uint16_t useFs) {
    static hsdn_bridge::LiveMaterial lm;
    const char* why = nullptr;
    if (vgx_skip_draws) return;
    if (!hsdn_bridge::CaptureLive(lm, &why)) { NoteBad(why, pkt->mobj_handle, 0); return; }
    uint32_t bad = 0;
    int at = -1;
    if (lm.vsId != v.vsId) bad |= 1u;
    if (lm.useFs != useFs) bad |= 2u;
    if (std::memcmp(&lm.rs, &rs, sizeof rs) != 0) bad |= 4u;
    if (lm.texMask != me.texMask) bad |= 8u;
    for (int m = 0; m < 8; ++m)
        if ((lm.texMask & (1u << m)) && std::memcmp(&lm.tex[m], &me.tex[m], sizeof(TexBind)) != 0) { bad |= 16u; at = m; }
    const uint32_t tevRead = TevFloatsRead(vc.fsKey);
    for (uint32_t i = 0; i < v.tevLen && i < 128u; ++i)
        if ((i >= 32u || ((tevRead >> i) & 1u)) && !(i >= 36u && i < 44u && v.fsHasFog) /* (the fog in force is put in at the draw) */ && std::memcmp(&lm.tev[i], &vc.tevBlock[i], 4) != 0) { bad |= 32u; if (at < 0) at = static_cast<int>(i); }
    if (lm.texmLen != v.texmLen) bad |= 64u;
    for (uint32_t i = 0; i < v.texmLen && i < 192u; ++i) {
        const uint32_t tg = (i % 96u) / 12u;
        if ((i % 12u) >= 8u && !vc.vsKey.tg[tg].proj && !vc.vsKey.tg[tg].post) continue; // (a 2x4 matrix: the third row is not read)
        if (std::memcmp(&lm.texm[i], &vc.texmBlock[i], 4) != 0) { bad |= 64u; if (at < 0) at = static_cast<int>(i); }
    }
    if (std::memcmp(&lm.snap.xfReg[0x0A], me.xfChan, sizeof me.xfChan) != 0) bad |= 128u;
    const float* m = reinterpret_cast<const float*>(pkt + 1);
    if (std::memcmp(lm.pos, m, 48) != 0) bad |= 256u;
    if (v.lightHasVecs)
        for (int i = 0; i < 9; ++i)
            if (std::memcmp(&lm.nrm[i], &m[12 + i], 4) != 0) bad |= 512u;
    if ((lm.drop != 0) != v.drop) bad |= 1024u;
    vgx_hsdn_verified = vgx_hsdn_verified + 1;
    if (bad) {
        vgx_hsdn_differ = vgx_hsdn_differ + 1;
        if (vgx_hsdn_differ <= 60) {
            char line[200];
            std::snprintf(line, sizeof line, "hsfdirect: DIFFER %03X at %d: material %u list %u, vs %u/%u fs %u/%u blend %u/%u cull %u/%u zwrite %u/%u", bad, at,
                          static_cast<unsigned>(pkt->mobj_handle), static_cast<unsigned>(pkt->buf_handle), lm.vsId, v.vsId, lm.useFs, useFs, lm.rs.blend, rs.blend,
                          lm.rs.cull, rs.cull, lm.rs.depthWrite, rs.depthWrite);
            std::fprintf(stderr, "%s\n", line);
        }
    }
}

void HandleDrawPobj(const uint8_t* pktBytes, bool verify = false) {
    const auto* pkt = reinterpret_cast<const HsdNativeDrawPobjPkt*>(pktBytes);
    const uint32_t mh = pkt->mobj_handle;
    if (vgx_skip_draws) return; // (MP5 undrawn step)
    MobjEntry* me = GetMobj(mh);
    PobjEntry* pe = GetPobj(pkt->buf_handle);
    if (!me || !pe) { NoteBad(me ? "a draw of a list that was not decoded" : "a draw of a material that was not captured", mh, pkt->buf_handle); return; }
    MobjCold& mc = g_mobjCold[mh];

    const uint8_t palCls = (pe->vcdMtxMask & ~1u) ? 0 : hsdn_bridge::PalClassOf(pe->maxMtxRow, (pe->vcdMtxMask & 1u) != 0);
    const uint8_t fogBits = hsdn_bridge::LiveFogBits();
    const uint32_t varIdx = GetOrResolveVariant(*me, mc, pe->vcdMtxMask, palCls, fogBits);
    MobjVariant& v = me->variants[varIdx];
    MobjVariantCold& vc = mc.variantsCold[varIdx];

    const uint64_t frame = hsdn_bridge::CurrentFrame();
    const uint64_t epoch = hsdn_bridge::UniEpoch();
    EnsureMobjTextures(*me, mc, v, vc);

    // 1. Live viewport / scissor / EFB format
    const uint32_t curVpScGen = g.vpScGen;
    if (g_vpScFrame != frame || g_vpScGen != curVpScGen) {
        hsdn_bridge::BuildLiveVpSc(g_liveVpSc, g_liveEfbAlpha);
        g_vpScFrame = frame;
        g_vpScGen = curVpScGen;
    }
    RenderState rs = v.baseRs;
    rs.scX = g_liveVpSc.scX; rs.scY = g_liveVpSc.scY; rs.scW = g_liveVpSc.scW; rs.scH = g_liveVpSc.scH;
    rs.vpX = g_liveVpSc.vpX; rs.vpY = g_liveVpSc.vpY; rs.vpW = g_liveVpSc.vpW; rs.vpH = g_liveVpSc.vpH;
    rs.zNear = g_liveVpSc.zNear; rs.zFar = g_liveVpSc.zFar;
    if (!g_liveEfbAlpha) rs.alphaWrite = 0;
    static constexpr uint8_t kCullMap[4] = {CULL_NONE, CULL_FRONT, CULL_BACK, CULL_ALL};
    const uint8_t cullVal = pkt->cull & 3u;
    rs.cull = kCullMap[cullVal];
    if (rs.cull == CULL_ALL) return;

    const bool msaa2 = (port_vgx_efb_samples && port_vgx_efb_samples() >= 2);
    const uint8_t fsSlot = static_cast<uint8_t>((g_liveEfbAlpha ? 1u : 0u) | (msaa2 ? 2u : 0u));
    uint16_t useFs = v.resolvedFs[fsSlot];
    if (useFs == 0xFFFFu) {
        useFs = hsdn_bridge::ResolveVariantFs(v.solidFs != 0xFFFFu ? v.solidFs : v.fsId, rs);
        v.resolvedFs[fsSlot] = useFs;
    }
    if (__builtin_expect(verify, 0)) { VerifyDraw(pkt, *me, v, vc, rs, useFs); return; }
    if (v.drop) return;
    if (v.fsHasFog && pkt->mtx_mode == HSDN_MTX_RIGID && !pe->rowBoxes.empty())
        useFs = hsdn_bridge::FogCutRigid(useFs, reinterpret_cast<const float*>(pkt + 1), pe->rowBoxes.data(), static_cast<uint32_t>(pe->rowBoxes.size()));

    // 2. UB_PROJ
    const uint32_t curProjGen = g.projGen;
    if (g_projFrame != epoch || g_projOff == kNoBlock || g_projGen != curProjGen) {
        hsdn_bridge::BuildProjBlock(g_projOff);
        g_projFrame = epoch;
        g_projGen = curProjGen;
    }

    // 3. UB_TEV (persistent Core 3 slot when split::g_on; only re-sent when tevBlock changes)
    bool fogChanged = false;
    uint32_t curFogHash = v.fogHash;
    const uint32_t curFogGen = g.fogGen;
    if (v.fsHasFog && v.fogGen != curFogGen) {
        curFogHash = hsdn_bridge::LiveFogHash();
        if (curFogHash != v.fogHash) fogChanged = true;
        else v.fogGen = curFogGen;
    }
    if (split::g_on) {
        if (!v.tevSlotValid || fogChanged || v.indSizeDirty) {
            if ((v.fsHasInd && v.indSizeDirty) || !v.tevSlotValid) {
                RefreshIndTexSizeIfDirty(mc, v, vc);
            }
            if (v.fsHasFog && (fogChanged || !v.tevSlotValid)) {
                hsdn_bridge::PatchLiveFogTev(vc.fsKey, vc.tevBlock);
                v.fogHash = curFogHash;
                v.fogGen = curFogGen;
            }
            split::PreSetTevSlot(v.persistTevId, vc.tevBlock, v.tevLen);
            v.tevSlotValid = true;
            v.tevFrame = 0;
        }
        if (me->tevDirty || v.tevFrame != epoch || v.tevOff == kNoBlock) {
            v.tevOff = split::PreUseTevSlot(v.persistTevId);
            v.tevFrame = epoch;
            me->tevDirty = false;
        }
    } else {
        const bool needTev = me->tevDirty || v.tevFrame != epoch || v.tevOff == kNoBlock || fogChanged || v.indSizeDirty;
        if (needTev) {
            RefreshIndTexSizeIfDirty(mc, v, vc);
            if (v.fsHasFog) {
                hsdn_bridge::PatchLiveFogTev(vc.fsKey, vc.tevBlock);
                v.fogHash = curFogHash;
                v.fogGen = curFogGen;
            }
            if (g_lastTevEpoch == epoch && g_lastTevOff != kNoBlock &&
                g_lastTevLen == v.tevLen && SameWords(g_lastTevWords, vc.tevBlock, v.tevLen)) {
                v.tevOff = g_lastTevOff;
            } else {
                v.tevOff = hsdn_bridge::PushUniBlock(UB_TEV, vc.tevBlock, v.tevLen);
                CopyWords(g_lastTevWords, vc.tevBlock, v.tevLen);
                g_lastTevLen = v.tevLen;
                g_lastTevOff = v.tevOff;
                g_lastTevEpoch = epoch;
            }
            v.tevFrame = epoch;
            me->tevDirty = false;
        }
    }

    // 4. UB_LIGHT (epoch cache + cached LiveLightSig)
    const uint32_t lightMeta = v.lightMeta;
    const uint32_t nLights = lightMeta & 0xFFu;
    uint32_t lightOff = kNoBlock;
    if (v.lightHasVecs) {
        const uint32_t curLightGen = g.lightGen;
        if (!me->lightDirty && v.lightFrame == epoch && v.lightOff != kNoBlock && v.lightGen == curLightGen) {
            lightOff = v.lightOff;
        } else {
            const uint32_t lcIdx = HashLightKey(lightMeta, me->xfChan) & 63u;
            EpochLightCacheEntry& lc = g_epochLightCache[lcIdx];
            if (lc.epoch == epoch && lc.lightGen == curLightGen && lc.lightMeta == lightMeta &&
                SameWords(lc.chan, me->xfChan, 4)) {
                lightOff = lc.lightOff;
                v.lightOff = lightOff;
                v.lightFrame = epoch;
                v.lightSig = lc.lightSig;
                v.lightGen = curLightGen;
                me->lightDirty = false;
            } else {
                uint64_t lSig;
                if (nLights == 0) {
                    lSig = 0x9E3779B97F4A7C15ull;
                } else if (nLights <= 8u && g_lightSigCache[nLights].gen == curLightGen) {
                    lSig = g_lightSigCache[nLights].sig;
                } else {
                    lSig = hsdn_bridge::LiveLightSig(vc.vsKey);
                    if (nLights <= 8u) {
                        g_lightSigCache[nLights].gen = curLightGen;
                        g_lightSigCache[nLights].sig = lSig;
                    }
                }
                if (me->lightDirty || v.lightFrame != epoch || v.lightOff == kNoBlock || v.lightSig != lSig) {
                    const bool sameLast = (g_lastLightEpoch == epoch && g_lastLightOff != kNoBlock &&
                                           g_lastLightSigNL == nLights && g_lastLightSig == lSig &&
                                           g_lastLightMeta == lightMeta &&
                                           SameWords(g_lastLightChan, me->xfChan, 4));
                    if (sameLast) {
                        lightOff = g_lastLightOff;
                    } else {
                        uint32_t lw[8 * 13];
                        for (uint32_t i = 0; i < nLights; ++i) {
                            std::memcpy(lw + i * 13u, hsdn_bridge::LiveLightWordsPtr(static_cast<int>(i)) + 3, 13u * sizeof(uint32_t));
                        }
                        hsdn_bridge::BuildLightBlockMeta(lightMeta, me->xfChan, lw, lightOff);
                        g_lastLightEpoch = epoch;
                        g_lastLightGen = curLightGen;
                        g_lastLightMeta = lightMeta;
                        g_lastLightSig = lSig;
                        g_lastLightSigNL = nLights;
                        std::memcpy(g_lastLightChan, me->xfChan, 4u * sizeof(uint32_t));
                        if (nLights > 0) std::memcpy(g_lastLightWords, lw, nLights * 13u * sizeof(uint32_t));
                        g_lastLightOff = lightOff;
                    }
                    v.lightOff = lightOff;
                    v.lightFrame = epoch;
                    v.lightSig = lSig;
                    v.lightGen = curLightGen;
                    me->lightDirty = false;
                } else {
                    v.lightGen = curLightGen;
                    lightOff = v.lightOff;
                }
                lc.epoch = epoch;
                lc.lightGen = curLightGen;
                lc.lightMeta = lightMeta;
                std::memcpy(lc.chan, me->xfChan, 4u * sizeof(uint32_t));
                lc.lightOff = lightOff;
                lc.lightSig = lSig;
            }
        }
    }

    // 5. UB_MV, UB_PAL, UB_TEXM
    uint32_t mvOff = kNoBlock, texmOff = kNoBlock, palOff = kNoBlock;
    const float* mtxData = reinterpret_cast<const float*>(pkt + 1);
    const bool hasNrm = (pkt->hdr.flags & HSDN_DRAW_FLAG_HAS_NRM) != 0;
    const bool hasNrmTex = (pkt->hdr.flags & HSDN_DRAW_FLAG_HAS_NRM_TEX) != 0;
    const bool mtxFromG = (pkt->mtx_mode == HSDN_MTX_FROM_G);
    const float* passPosPtr = nullptr;
    uint32_t passPosCnt = 0u;

    if (mtxFromG) {
        hsdn_bridge::BuildMtxBlocksFromGWithId(v.vsId, vc.vsKey, mvOff, texmOff, palOff);
    } else {
        const uint32_t k = (pkt->mtx_mode == HSDN_MTX_RIGID)
            ? 1u
            : std::min<uint32_t>(pkt->pal_count, HSDN_MAX_PAL_MTX);
        const float* posPtr = mtxData;
        const float* nrmPtr = hasNrm ? (mtxData + k * 12u) : nullptr;
        passPosPtr = posPtr;
        passPosCnt = k;
        bool needPal = false;
        uint8_t posRows = 0, nrmRows = 0;
        bool nrmTexOn = false;
        if (pkt->mtx_mode != HSDN_MTX_FROM_G && v.needPal) {
            needPal = true;
            posRows = v.palPosRows;
            nrmRows = v.palNrmRows;
            nrmTexOn = hasNrmTex && nrmPtr && (pe->vcdMtxMask & ~1u);
        }
        uint64_t texmDynPlan = 0;
        if (v.texmLen > 0 && me->texmHasDyn) {
            for (int i = 0; i < me->numTexGens && i < 8; ++i) {
                const uint8_t code = me->texmDynCode[i];
                if (!code) continue;
                if (code <= 10u) {
                    if ((code - 1u) < k) texmDynPlan |= static_cast<uint64_t>(code) << (i * 5);
                } else if (nrmPtr && hasNrmTex && k > 0 && (code - 11u) < k) {
                    texmDynPlan |= static_cast<uint64_t>(code) << (i * 5);
                }
            }
        }
        if (split::g_on) {
            if (v.texmLen > 0) {
                if (texmDynPlan == 0 && !me->texmDirty && v.texmSlotValid && v.texmFrame == epoch && v.texmOff != kNoBlock) {
                    texmOff = v.texmOff;
                    uint32_t dummyTexm = kNoBlock;
                    split::PreHsdnMtx(k, hasNrm, posPtr, nrmPtr, needPal, posRows, nrmRows, nrmTexOn,
                                      kNoBlock, 0u, 0ull, mvOff, dummyTexm, palOff);
                } else {
                    if (!v.texmSlotValid) {
                        if (v.persistTexmId == kNoBlock) v.persistTexmId = AllocPersistTexmId();
                        split::PreSetTexmSlot(v.persistTexmId, vc.texmBlock, v.texmLen);
                        v.texmSlotValid = true;
                    }
                    split::PreHsdnMtx(k, hasNrm, posPtr, nrmPtr, needPal, posRows, nrmRows, nrmTexOn,
                                      v.persistTexmId, v.texmLen, texmDynPlan, mvOff, texmOff, palOff);
                    me->texmDirty = false;
                    if (texmDynPlan == 0) {
                        v.texmOff = texmOff;
                        v.texmFrame = epoch;
                    }
                }
            } else {
                uint32_t dummyTexm = kNoBlock;
                split::PreHsdnMtx(k, hasNrm, posPtr, nrmPtr, needPal, posRows, nrmRows, nrmTexOn,
                                  kNoBlock, 0u, 0ull, mvOff, dummyTexm, palOff);
            }
        } else {
            if (g_localMtxEpoch != epoch) {
                g_localMtxState.ResetFrame();
                g_localMtxEpoch = epoch;
            }
            if (v.texmLen > 0) {
                if (texmDynPlan == 0 && !me->texmDirty && v.texmFrame == epoch && v.texmOff != kNoBlock) {
                    texmOff = v.texmOff;
                    uint32_t dummyTexm = kNoBlock;
                    hsdn_bridge::BuildLocalHsdnMtx(g_localMtxState, k, hasNrm, posPtr, nrmPtr,
                                                   needPal, posRows, nrmRows, nrmTexOn,
                                                   nullptr, 0u, 0ull, mvOff, dummyTexm, palOff);
                } else {
                    hsdn_bridge::BuildLocalHsdnMtx(g_localMtxState, k, hasNrm, posPtr, nrmPtr,
                                                   needPal, posRows, nrmRows, nrmTexOn,
                                                   vc.texmBlock, v.texmLen, texmDynPlan, mvOff, texmOff, palOff);
                    me->texmDirty = false;
                    if (texmDynPlan == 0) {
                        v.texmOff = texmOff;
                        v.texmFrame = epoch;
                    }
                }
            } else {
                uint32_t dummyTexm = kNoBlock;
                hsdn_bridge::BuildLocalHsdnMtx(g_localMtxState, k, hasNrm, posPtr, nrmPtr,
                                               needPal, posRows, nrmRows, nrmTexOn,
                                               nullptr, 0u, 0ull, mvOff, dummyTexm, palOff);
            }
        }
    }

    if (IsHsfSkin(vc.vsKey.perVtxPos)) {
        palOff = (pkt->hdr.flags & HSDN_DRAW_FLAG_HAS_BONES) ? BonesBlock(pkt->pad, vc.vsKey.perVtxPos, epoch) : kNoBlock;
        if (palOff == kNoBlock) { NoteBad("a skinned draw without its bones", mh, pkt->pad); return; }
    }
    const uint32_t ub[UB_COUNT] = {g_projOff, mvOff, texmOff, palOff, lightOff, v.tevOff};
    const uint8_t cullBit = static_cast<uint8_t>(1u << cullVal);
    const bool skipNote = (v.notedCullMask[fsSlot] & cullBit) != 0 && v.notedLayoutMask == pe->layoutMask;

    const hsdn_bridge::Chunk* chunks = pe->chunks.data();
    uint32_t nChunks = static_cast<uint32_t>(pe->chunks.size());
    if ((pkt->hdr.flags & HSDN_DRAW_FLAG_HAS_MASK) && !pe->segs.empty()) { // (lists outside the picture are left out; neighbours stay one draw)
        static std::vector<hsdn_bridge::Chunk> some;
        const uint32_t* mask = reinterpret_cast<const uint32_t*>(pkt + 1) + 21;
        some.clear();
        uint32_t chunk = ~0u;
        for (const PobjEntry::Seg& sg : pe->segs) {
            if (!((mask[sg.part >> 5] >> (sg.part & 31u)) & 1u)) continue;
            if (chunk == sg.chunk && some.back().idxOffset + some.back().idxCount == sg.idx) { some.back().idxCount += sg.n; continue; }
            some.push_back(hsdn_bridge::Chunk{chunks[sg.chunk].vtxOffset, chunks[sg.chunk].vtxCount, sg.idx, sg.n});
            chunk = sg.chunk;
        }
        chunks = some.data();
        nChunks = static_cast<uint32_t>(some.size());
        if (!nChunks) return;
    }

    const bool noted = hsdn_bridge::EmitPreResolvedDrawFast(
        v.vsId, useFs, me->texMask, pe->layoutMask, pe->vgxBufId,
        rs, me->tex, ub, &vc.fsKey, &vc.vsKey,
        chunks, nChunks,
        pe->rowBoxes.data(), static_cast<uint32_t>(pe->rowBoxes.size()),
        skipNote, passPosPtr, passPosCnt, mtxFromG);
    if (noted) {
        if (v.notedLayoutMask == 0 && v.notedCullMask[0] == 0 && v.notedCullMask[1] == 0 &&
            v.notedCullMask[2] == 0 && v.notedCullMask[3] == 0) {
            v.notedLayoutMask = pe->layoutMask;
        }
        if (v.notedLayoutMask == pe->layoutMask) {
            v.notedCullMask[fsSlot] |= cullBit;
        }
    }
}

void HandleDrawRawMat(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeDrawRawMatPkt*>(pktBytes);
    PobjEntry* pe = GetPobj(pkt->buf_handle);
    if (!pe) return;
    const uint8_t palCls = (pe->vcdMtxMask & ~1u) ? 0 : hsdn_bridge::PalClassOf(pe->maxMtxRow, (pe->vcdMtxMask & 1u) != 0);
    hsdn_bridge::ResolveRawMatDraw(pe->vgxBufId, pkt->cull, pe->vcdMtxMask, palCls, pe->layoutMask,
                                   pe->chunks.data(), static_cast<uint32_t>(pe->chunks.size()),
                                   pe->rowBoxes.data(), static_cast<uint32_t>(pe->rowBoxes.size()));
}

void HandleDrawImmLe(const uint8_t* pktBytes) {
    const auto* pkt = reinterpret_cast<const HsdNativeDrawImmLePkt*>(pktBytes);
    if (pkt->count == 0) return;
    const VtxLayout lay = MakeLayout(pkt->layout_mask);
    const uint32_t needBytes = static_cast<uint32_t>(sizeof(HsdNativeDrawImmLePkt)) +
                               static_cast<uint32_t>(pkt->count) * lay.stride;
    if (pkt->hdr.bytes < needBytes) return;
    const uint8_t* verts = reinterpret_cast<const uint8_t*>(pkt + 1);
    uint8_t savedVcd[9];
    bool vcdDirty = false;
    for (int i = 0; i < 9; ++i) {
        savedVcd[i] = g.vcd[i];
        if (g.vcd[i] != 0) vcdDirty = true;
    }
    if (vcdDirty) {
        std::memset(g.vcd, 0, 9);
        ++g.vcdGen;
    }
    DrawDecoded(pkt->prim, pkt->layout_mask, verts, pkt->count);
    if (vcdDirty) {
        std::memcpy(g.vcd, savedVcd, 9);
        ++g.vcdGen;
    }
}

} // namespace

void SetSegments(uint8_t* s0, uint8_t* s1) {
    g_seg[0] = s0;
    g_seg[1] = s1;
}

void NoteCopyTrigger(uint32_t dstAddrShr5) {
    ++g_copyEpoch;
    if (dstAddrShr5) {
        for (uint32_t a : g_copyAddrs) {
            if (a == dstAddrShr5) return;
        }
        g_copyAddrs.push_back(dstAddrShr5);
    }
    ++g_newCopyAddrEpoch;
}
uint32_t CopyEpoch() { return g_copyEpoch; }

bool Active() {
    static const int envMode = []() {
        const char* e = std::getenv("MELEE_HSD_NATIVE");
        return (e && *e) ? std::atoi(e) : 2;
    }();
    return envMode == 2;
}

void Reset() {
    g_pobjs.clear();
    g_mobjs.clear();
    g_mobjCold.clear();
    g_liveMobjCount = 0;
    g_quarBufIds.clear();
    g_freePersistTevIds.clear();
    g_nextPersistTevId = 0;
    g_freePersistTexmIds.clear();
    g_nextPersistTexmId = 0;
    split::PreResetPersist();
    g_copyAddrs.clear();
    g_copyEpoch = 1;
    g_newCopyAddrEpoch = 1;
    g_projFrame = 0;
    g_projGen = 0;
    g_projOff = kNoBlock;
    g_vpScFrame = 0;
    g_vpScGen = 0;
    g_lastTevEpoch = 0;
    g_lastTevLen = 0;
    g_lastTevOff = kNoBlock;
    g_localMtxEpoch = 0;
    g_localMtxState.Reset();
    g_lastLightEpoch = 0;
    g_lastLightGen = 0;
    g_lastLightOff = kNoBlock;
    for (EpochLightCacheEntry& e : g_epochLightCache) e = EpochLightCacheEntry{};
    for (LightSigCacheEntry& s : g_lightSigCache) s = LightSigCacheEntry{};
}

void DispatchPacket(uint32_t token) {
    const uint32_t segIdx = (token >> 31) & 1u;
    const uint32_t off = token & 0x7FFFFFFFu;
    const uint8_t* base = g_seg[segIdx];
    if (!base || off + sizeof(HsdNativePktHdr) > HSDN_NATIVE_SEG_SIZE) return;

    const uint8_t* pktBytes = base + off;
    const auto* hdr = reinterpret_cast<const HsdNativePktHdr*>(pktBytes);
    if (off + hdr->bytes > HSDN_NATIVE_SEG_SIZE) return;

    switch (hdr->tag) {
    case HSDN_BUF_UPLOAD:
        HandleBufUpload(pktBytes);
        break;
    case HSDN_BUF_FREE:
        HandleBufFree(pktBytes);
        break;
    case HSDN_MOBJ_REGISTER:
        HandleMobjReg(pktBytes);
        break;
    case HSDN_BONES:
        HandleBones(pktBytes);
        break;
    case HSDN_MOBJ_CAPTURE:
        HandleMobjCapture(pktBytes);
        break;
    case HSDN_VERIFY_POBJ:
        HandleDrawPobj(pktBytes, true);
        break;
    case HSDN_MOBJ_FREE:
        HandleMobjFree(pktBytes);
        break;
    case HSDN_MOBJ_PATCH:
        HandleMobjPatch(pktBytes);
        break;
    case HSDN_DRAW_POBJ:
        HandleDrawPobj(pktBytes);
        break;
    case HSDN_DRAW_POBJ_RAW_MAT:
        HandleDrawRawMat(pktBytes);
        break;
    case HSDN_SYNC_RAW:
        hsdn_bridge::SyncRawState();
        break;
    case HSDN_MOBJ_PATCH_SCRATCH:
        HandleMobjPatchScratch(pktBytes);
        break;
    case HSDN_MOBJ_PATCH_TEV:
        HandleMobjPatchTev(pktBytes);
        break;
    case HSDN_DRAW_IMM_LE:
        HandleDrawImmLe(pktBytes);
        break;
    default:
        break;
    }
}

} // namespace hsdn

extern "C" void vgx_hsdn_get_counts(uint32_t* outLiveMobjs, uint32_t* outMobjVecSize, uint32_t* outPobjVecSize) {
    if (outLiveMobjs) *outLiveMobjs = hsdn::g_liveMobjCount;
    if (outMobjVecSize) *outMobjVecSize = static_cast<uint32_t>(hsdn::g_mobjs.size());
    if (outPobjVecSize) *outPobjVecSize = static_cast<uint32_t>(hsdn::g_pobjs.size());
}

} // namespace vgx

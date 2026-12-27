// ---- welded lists (GXV_DL_WELD). Included in vgx_dlcache.cpp behind LiveCall.
// A rewritten (skinned) mesh is drawn from its display list in every picture: the finishing thread gathered position, normal, colour and coordinate
// of every corner of every triangle, quad and strip, and the back end copied all of it to the GPU. The list's bytes do not change, only the arrays do, and
// most corners name the same indices as another corner. So the list is taken apart once: the different index tuples (a vertex is its bytes in the stream) in
// the order of their first use, and one triangle list over them, triangles with two equal corners left out (they cover nothing). A call then is one
// draw: those vertices decoded from those bytes by the ordinary decode, and the ready indices.
// Nothing here looks at arrays, formats' scales or matrices: a weld depends on the list's bytes and the vertex sizes only, so it also serves a list whose
// arrays are elsewhere in every picture (BwStreak). The second call in a picture draws the first one's vertices under GXV_DL_SHARE's conditions.
//   GXV_DL_WELD=1 (default) on; 0 off (LiveCall as before).  GXV_DL_WELD_DEGEN=1: keeps the empty triangles (for digests).
struct WeldPart {
    uint8_t fmt = 0;
    uint32_t nv = 0;
    std::vector<uint8_t> src;  // nv vertices of the stream
    std::vector<uint16_t> idx; // triangles
};
struct Weld {
    const uint8_t* list = nullptr;
    uint32_t nbytes = 0, corners = 0, verts = 0, prims = 0;
    uint64_t genList = 0;
    uint8_t fmtMask = 0;
    uint16_t size[8] = {};     // stream bytes a vertex, per format
    bool refused = false;      // looked at, not worth it or not possible
    uint8_t rewrites = 0;
    uint32_t touched = 0;      // times its page was written without the list changing
    uint32_t smp[16] = {};     // words of the list (WeldSample)
    uint64_t hash = 0;
    std::vector<WeldPart> parts;
    Live* uses = nullptr;      // (GXV_DL_SHARE) the vertex states it was drawn with in the last pictures and where those vertices are (`at` per part)
    Weld* next = nullptr;      // the same list with another length (GXV_DL_RUNJOIN joins what follows)
};
struct WeldCtr { uint64_t calls = 0, made = 0, refused = 0, corners = 0, verts = 0, shared = 0, late = 0, rewritten = 0; } g_weld;
int WeldMode() {
    const int m = VGX_KNOB(static_cast<int>(EnvInt("GXV_DL_WELD", 1)));
    return m;
}
void WeldFree(Weld*& head) {
    if (!head) return;
    split::Settle(split::Issued()); // (operations not done yet may read the bytes and the indices)
    while (head) { Weld* n = head->next; LiveFree(head->uses); delete head; head = n; }
}
constexpr uint32_t kWeldMaxSize = 32;      // bytes of a vertex in the stream
constexpr uint32_t kWeldBudget = 8192;     // corners taken apart in one picture (a scene's start: the rest is drawn the old way until its turn)
uint64_t g_weldFrame = ~0ull;
uint32_t g_weldSpent = 0;
// Fills w from the list. False: refused.
bool WeldBuild(Weld& w) {
    static std::vector<uint32_t> table; // corner of a slot + 1 (the front end's thread only)
    static const bool keepEmpty = EnvInt("GXV_DL_WELD_DEGEN", 0) != 0;
    const uint8_t *p = w.list, *const end = p + w.nbytes;
    struct Prim { uint8_t op; uint32_t count; const uint8_t* v; };
    static std::vector<Prim> prims;
    prims.clear();
    while (p < end) { // (the parse of Build: anything else in the list refuses it)
        const uint8_t cmd = *p++;
        if (cmd == 0x00) continue;
        if (cmd < 0x80 || cmd >= 0xA8 || end - p < 2) return false; // (register loads, lines, points)
        const uint32_t count = be16(p);
        p += 2;
        const int f = cmd & 7;
        const uint32_t ss = CurrentPlan(f).streamSize;
        if (!ss || ss > kWeldMaxSize) return false;
        const uint64_t used = static_cast<uint64_t>(count) * ss;
        if (used > static_cast<uint64_t>(end - p)) return false;
        if (count) {
            w.fmtMask |= static_cast<uint8_t>(1u << f);
            w.size[f] = static_cast<uint16_t>(ss);
            prims.push_back(Prim{cmd, count, p});
            w.corners += count;
        }
        p += used;
    }
    w.prims = static_cast<uint32_t>(prims.size());
    if (w.corners > 0x40000) return false;
    uint32_t inds = 0;
    for (size_t at = 0; at < prims.size();) {
        size_t to = at;
        uint32_t corners = 0;
        while (to < prims.size() && (prims[to].op & 7) == (prims[at].op & 7)) corners += prims[to++].count;
        w.parts.emplace_back();
        WeldPart& part = w.parts.back();
        part.fmt = prims[at].op & 7;
        const uint32_t ss = w.size[part.fmt];
        uint32_t cap = 64;
        while (cap < corners * 2) cap *= 2;
        table.assign(cap, 0);
        part.src.reserve(static_cast<size_t>(corners) * ss / 2);
        const auto vertex = [&](const uint8_t* v) -> uint32_t {
            uint32_t h = 0;
            for (uint32_t i = 0; i < ss; ++i) h = (h ^ v[i]) * 16777619u;
            h ^= h >> 15;
            for (uint32_t s = h & (cap - 1);; s = (s + 1) & (cap - 1)) {
                if (!table[s]) {
                    table[s] = ++part.nv;
                    part.src.insert(part.src.end(), v, v + ss);
                    return part.nv - 1;
                }
                const uint32_t i = table[s] - 1;
                if (std::memcmp(part.src.data() + static_cast<size_t>(i) * ss, v, ss) == 0) return i;
            }
        };
        const auto tri = [&](uint32_t a, uint32_t b, uint32_t c) {
            if (!keepEmpty && (a == b || b == c || a == c)) return;
            part.idx.push_back(static_cast<uint16_t>(a));
            part.idx.push_back(static_cast<uint16_t>(b));
            part.idx.push_back(static_cast<uint16_t>(c));
        };
        // (the triangles PrimIndices makes, in its order and with its first corners)
        for (; at < to; ++at) {
            const Prim& q = prims[at];
            const uint32_t n = q.count;
            const auto V = [&](uint32_t i) { return vertex(q.v + static_cast<size_t>(i) * ss); };
            switch (q.op & 0xF8) {
            case 0x80: case 0x88:
                for (uint32_t i = 0; i + 3 < n; i += 4) {
                    const uint32_t a = V(i), b = V(i + 1), c = V(i + 2), d = V(i + 3);
                    tri(a, b, c);
                    tri(a, c, d);
                }
                break;
            case 0x90:
                for (uint32_t i = 0; i + 2 < n; i += 3) { const uint32_t a = V(i), b = V(i + 1), c = V(i + 2); tri(a, b, c); }
                break;
            case 0x98:
                if (n >= 3) {
                    uint32_t a = V(0), b = V(1);
                    for (uint32_t i = 0; i + 2 < n; ++i) {
                        const uint32_t c = V(i + 2);
                        if (i & 1) tri(b, a, c); else tri(a, b, c);
                        a = b;
                        b = c;
                    }
                }
                break;
            case 0xA0:
                if (n >= 3) {
                    const uint32_t a = V(0);
                    uint32_t b = V(1);
                    for (uint32_t i = 0; i + 2 < n; ++i) { const uint32_t c = V(i + 2); tri(a, b, c); b = c; }
                }
                break;
            default: return false;
            }
            if (part.nv > 0xFFF0) return false;
        }
        w.verts += part.nv;
        inds += static_cast<uint32_t>(part.idx.size());
        part.src.shrink_to_fit();
        part.idx.shrink_to_fit();
        // (few vertices: the CPU transform, the screen-space bounds and the register folding want the draws as they are)
        if (part.nv <= std::max<uint32_t>(16u, SoftXformLimit())) return false;
    }
    return inds != 0;
}
// A list's write generation is its 4 KiB pages': the game's heap puts a model's skinned arrays right behind its lists, so it moves in every picture although the
// list never changes. Then the bytes decide: a hash of all of them the first times and at every 16th, 16 words spread over the list in between.
void WeldSample(const uint8_t* list, uint32_t nbytes, uint32_t out[16]) {
    const uint32_t step = nbytes >= 68 ? ((nbytes - 4) / 15) & ~3u : 0;
    for (uint32_t i = 0; i < 16; ++i) std::memcpy(&out[i], list + i * step, 4);
}
bool WeldSame(Weld& w) {
    if (++w.touched <= 4 || (w.touched & 15u) == 0 || w.nbytes < 68) return XXH3_64bits(w.list, w.nbytes) == w.hash;
    uint32_t now[16];
    WeldSample(w.list, w.nbytes, now);
    return std::memcmp(now, w.smp, sizeof now) == 0;
}
void WeldMake(Weld& w, uint64_t gen) {
    w.genList = gen;
    std::atomic_thread_fence(std::memory_order_acquire); // (the generation before the bytes)
    w.hash = XXH3_64bits(w.list, w.nbytes);
    WeldSample(w.list, w.nbytes, w.smp);
    w.refused = !WeldBuild(w);
    g_weldSpent += w.corners + w.nbytes / 8;
    if (w.refused) { ++g_weld.refused; w.parts.clear(); w.parts.shrink_to_fit(); }
    else { ++g_weld.made; g_weld.corners += w.corners; g_weld.verts += w.verts; }
}
Weld* WeldFind(Weld*& head, const uint8_t* list, uint32_t nbytes, uint64_t frame) {
    if (nbytes < 64) return nullptr; // (a few vertices)
    const uint64_t gen = GuestWriteGenerationFe(list, nbytes);
    if (gen == kNotGuest) return nullptr;
    uint32_t n = 0;
    Weld* w = head;
    for (; w && w->nbytes != nbytes; w = w->next) ++n;
    if (w) {
        if (w->refused) return nullptr; // (a refused list that is rewritten into another one: looked at again when its bypass entry is made anew)
        if (w->genList != gen) {
            std::atomic_thread_fence(std::memory_order_acquire);
            if (!WeldSame(*w)) {
                ++g_weld.rewritten;
                split::Settle(split::Issued()); // (its bytes and indices may still be read)
                LiveFree(w->uses);
                w->parts.clear();
                w->corners = w->verts = 0;
                w->fmtMask = 0;
                if (++w->rewrites >= 3) { w->refused = true; return nullptr; }
                WeldMake(*w, gen);
                return w->refused ? nullptr : w;
            }
            w->genList = gen;
        }
        for (uint32_t m = w->fmtMask; m; m &= m - 1)
            if (CurrentPlan(__builtin_ctz(m)).streamSize != w->size[__builtin_ctz(m)]) return nullptr;
        return w;
    }
    if (n >= 6) return nullptr;
    if (g_weldFrame != frame) { g_weldFrame = frame; g_weldSpent = 0; }
    if (g_weldSpent >= kWeldBudget) { ++g_weld.late; return nullptr; }
    w = new Weld();
    w->list = list;
    w->nbytes = nbytes;
    WeldMake(*w, gen);
    w->next = head;
    head = w;
    return w->refused ? nullptr : w;
}
// (GXV_DL_SHARE) The use of the weld with the vertex state bound now, made or taken over from an older picture. Null: this state cannot be told apart safely.
Live* WeldUse(Weld& w, uint64_t frame) {
    Live *oldest = nullptr;
    uint32_t n = 0;
    for (Live* v = w.uses; v; v = v->next, ++n) {
        if (SameState(v->e)) return v;
        if (v->frame != frame && (!oldest || v->frame < oldest->frame)) oldest = v;
    }
    Live* v = oldest;
    if (n < 2 || !v) { // (two: a list's arrays often alternate between two buffers)
        if (n >= 8) return nullptr;
        v = new Live();
        v->at.resize(w.parts.size());
        v->next = w.uses;
        w.uses = v;
    }
    Entry& e = v->e;
    v->frame = ~0ull;
    // (another array of the same shape: the ranges its indices reach are the same)
    bool shape = e.fmtMask == w.fmtMask && std::memcmp(e.vcd, g.vcd, 21) == 0;
    for (uint32_t m = e.fmtMask; m && shape; m &= m - 1) { const int f = __builtin_ctz(m); shape = std::memcmp(e.vat[f], &g.vat[f][9], sizeof e.vat[f]) == 0; }
    for (uint32_t m = (e.idxMask >> 9) & 0xFFFu; m && shape; m &= m - 1) { const int i = __builtin_ctz(m); shape = e.arr[i].stride == g.arrays[9 + i].stride; }
    if (!shape) {
        e.list = w.list; e.nbytes = w.nbytes; e.genList = w.genList;
        std::memcpy(e.vcd, g.vcd, 21);
        e.fmtMask = w.fmtMask;
        e.idxMask = 0;
        for (int i = 0; i < 12; ++i) { e.arr[i].lo = 0xFFFFFFFFu; e.arr[i].hi = 0; }
        for (uint32_t m = w.fmtMask; m; m &= m - 1) { const int f = __builtin_ctz(m); std::memcpy(e.vat[f], &g.vat[f][9], sizeof e.vat[f]); }
        for (const WeldPart& part : w.parts) {
            bool complete = true;
            const ArraySpans sp = MeasureArraySpans(CurrentPlan(part.fmt), part.src.data(), part.nv, &complete);
            if (!complete) { e.fmtMask = 0; e.idxMask = 0; std::memset(e.vcd, 0xFF, 21); return nullptr; } // (indices past an array: drawn, not shared)
            e.idxMask |= sp.mask;
            for (uint32_t m = (sp.mask >> 9) & 0xFFFu; m; m &= m - 1) {
                const int i = __builtin_ctz(m);
                e.arr[i].lo = std::min(e.arr[i].lo, sp.lo[i]);
                e.arr[i].hi = std::max(e.arr[i].hi, sp.hi[i]);
            }
        }
    }
    for (uint32_t m = (e.idxMask >> 9) & 0xFFFu; m; m &= m - 1) {
        const int i = __builtin_ctz(m);
        e.arr[i].p = g.arrays[9 + i].data;
        e.arr[i].stride = g.arrays[9 + i].stride;
    }
    return SameState(e) ? v : nullptr;
}
bool WeldCall(Weld*& head, const uint8_t* list, uint32_t nbytes, uint64_t frame) {
    if (WeldMode() == 0 || TraceFrame() || !split::OffThreadOk()) return false;
    if (vgx_skip_draws) return false;
    (void)GuestWriteEpochFe();
    GuestFenceAfterEpoch();
    Weld* const w = WeldFind(head, list, nbytes, frame);
    if (!w) return false;
    Live* v = LiveMode() == 1 ? WeldUse(*w, frame) : nullptr;
    uint64_t gl = 0, ga[12] = {};
    if (v && !ReadGenerationsFe(v->e, gl, ga)) { v->frame = ~0ull; v = nullptr; }
    std::atomic_thread_fence(std::memory_order_acquire); // (before the decodes read the arrays)
    bool share = v && v->frame == frame;
    if (share) for (uint32_t m = (v->e.idxMask >> 9) & 0xFFFu; m && share; m &= m - 1) share = ga[__builtin_ctz(m)] == v->gen[__builtin_ctz(m)];
    ++g_weld.calls;
    stats::Frame& fr = stats::Cur();
    fr.primsDL += w->prims;
    fr.vertsDL += w->corners;
    for (size_t i = 0; i < w->parts.size(); ++i) {
        const WeldPart& part = w->parts[i];
        const uint32_t ni = static_cast<uint32_t>(part.idx.size());
        if (!ni) continue;
        if (share && v->at[i].ok && EmitWeldShared(part.idx.data(), ni, part.nv, v->at[i])) { ++g_weld.shared; continue; }
        g_sentVtx.ok = false;
        fepar::g_srcStays = true;
        DrawWelded(part.fmt, part.src.data(), part.nv, part.idx.data(), ni);
        fepar::g_srcStays = false;
        if (v) { v->at[i] = g_sentVtx; v->at[i].posMtxMax = LastDecodedPosMtxMax(); }
    }
    if (v) {
        v->frame = frame;
        for (int i = 0; i < 12; ++i) v->gen[i] = ga[i];
    }
    if (__builtin_expect((g_weld.calls & 0x3FFF) == 1, 0) && port_log_summary)
        port_log_summary("dl-weld: %llu calls, %llu drew the first call's vertices; lists made %llu (%llu corners -> %llu vertices), refused %llu, rewritten %llu, put off %llu",
                         static_cast<unsigned long long>(g_weld.calls), static_cast<unsigned long long>(g_weld.shared), static_cast<unsigned long long>(g_weld.made),
                         static_cast<unsigned long long>(g_weld.corners), static_cast<unsigned long long>(g_weld.verts), static_cast<unsigned long long>(g_weld.refused),
                         static_cast<unsigned long long>(g_weld.rewritten), static_cast<unsigned long long>(g_weld.late));
    return true;
}

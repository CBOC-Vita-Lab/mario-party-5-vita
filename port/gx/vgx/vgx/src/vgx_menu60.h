// menu60 (Melee HD, Dec 2026): a cheaper but visually equivalent path for flat (all-2D, all-blended) screens.
//
// Why: the main menu is GPU-bound at ~40 fps (round36/round-menu, console): its one EFB scene is ~166 blended, textured quads (~5.7 screens of
// blended pixels) and the GPU's 3D time grows with pixels x fragment instructions (~0.2 ms per instruction per 960x544 screen), 21.7 ms in all,
// plus 3.5 ms for the present's edge smoothing pass (2.7 ms of it the edge filter). On such a screen every visible edge is a texture's alpha
// edge, which neither multisampling nor the polygon-edge filter changes much; matches, the results screen (fighters) and every 3D scene are
// left exactly as they are.
//
// Classification: a picture is "flat" when its draw list holds at most kMaxOpaque opaque colour draws (full-target cover / clear quads not
// counted) and at least kMinBlended blended draws. The path turns on after kEnterRun flat pictures in a row and off at the first picture that
// is not flat (that picture already draws the normal way). Nothing is allocated or resized here: the size never changes.
//
// GXV_MENU60=<mask> (default 0 in vgx; Melee's options.c sets its own default): bit 0 the present's edge smoothing is left out on flat screens,
// bit 1 the EFB renders with one sample a pixel on flat screens (vitaGL keeps its render target pool; the first switch makes the 1x target),
// bit 2 classify only (arms GXV_FOGCUT=1 without changing anything else). GXV_MENU60_LOG=1 (default): a line at every change.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include "vgx_cmd.h"

namespace vgx::menu60 {
// (fogcut) the flat-screen state as the front end sees it (set by the back end's Step; one picture late is fine: it only arms GXV_FOGCUT=1)
inline std::atomic<bool> g_flatNow{false};
inline uint64_t g_fogCutYes = 0, g_fogCutNo = 0; // (GXV_FOGCUT: draws resolved without fog / checked and kept; plain counters, for the log)

// ---- GXV_FOGCUT (fogcut, exact): a draw whose fog factor is 0 at every depth it can have is drawn with a fragment shader without the fog.
// Measured on the console (round-menu rm2): the fog's per-pixel code is ~40 % of the main menu's GPU time (21.8 -> 13.2 ms with no fog at all);
// most of the menu's draws are in front of where its fog starts. The shader's factor is clamp(a / max(b - z, 1e-6) - c, 0, 1) (perspective
// fog) or clamp(a * z - c, 0, 1) (orthographic fog), z = gl_FragCoord.z; types 2 (linear), 4 (exp) and 5 (exp2) give a colour of exactly the
// unfogged one when that factor is 0 (types 6 / 7 do not: never cut). The draw's model-space boxes (vgx_rowbounds.h) through its position
// matrices give its eye-space depth range; the projection and the viewport's depth range give the window depths the GPU can produce.
struct FogIn {
    float a, b, c;        // the shader's u_tev fog row (BuildTevC: a * 2^shift, b * 2^shift / 2^24 for perspective fog; a, 0 for orthographic fog)
    bool fogOrtho;        // fog type bit 3
    float p4, p5;         // GX projection z parameters (xf 0x24, 0x25)
    bool projOrtho;       // xf 0x26 bit 0
    float zn, zf;         // glDepthRange (the viewport's)
};
// Window depth of an eye-space z (BuildProjC's z row, then the depth range); false behind the eye.
inline bool WinZ(const FogIn& f, float ze, float& zw) {
    float zndc;
    if (f.projOrtho) zndc = 2.0f * f.p4 * ze + 2.0f * f.p5 + 1.0f;
    else {
        if (!(ze < -1e-6f)) return false;
        zndc = ((2.0f * f.p4 - 1.0f) * ze + 2.0f * f.p5) / -ze;
    }
    zndc = std::clamp(zndc, -1.0f, 1.0f); // (clipped: the GPU produces nothing outside)
    zw = f.zn + (f.zf - f.zn) * 0.5f * (zndc + 1.0f);
    return std::isfinite(zw);
}
// Whether the fog factor is 0 (with a margin for the GPU's precision) at both ends of [zw0, zw1] and, being monotonic there, between.
inline bool FactorZero(const FogIn& f, float zw0, float zw1) {
    const float lo = std::min(zw0, zw1), hi = std::max(zw0, zw1);
    float g0, g1, mag;
    if (f.fogOrtho) {
        g0 = f.a * lo - f.c; g1 = f.a * hi - f.c;
        mag = std::fabs(f.a) + std::fabs(f.c);
    } else {
        if (!(f.b - hi > 1e-4f) || !(f.b - lo > 1e-4f)) return false; // (b inside the range: the curve is not monotonic there)
        const float t0 = f.a / (f.b - lo), t1 = f.a / (f.b - hi);
        g0 = t0 - f.c; g1 = t1 - f.c;
        mag = std::max(std::fabs(t0), std::fabs(t1)) + std::fabs(f.c);
    }
    const float margin = 0.004f + 0.002f * mag;
    return std::isfinite(g0) && std::isfinite(g1) && g0 <= -margin && g1 <= -margin;
}
// The eye-space depth range of a model-space box through a 3x4 position matrix (rows r0, r1, r2: only r2 matters).
inline void BoxEyeZ(const float* r2, const float mn[3], const float mx[3], float& zMin, float& zMax) {
    float lo = r2[3], hi = r2[3];
    for (int a = 0; a < 3; ++a) {
        const float u = r2[a] * mn[a], v = r2[a] * mx[a];
        lo += std::min(u, v);
        hi += std::max(u, v);
    }
    zMin = std::min(zMin, lo);
    zMax = std::max(zMax, hi);
}
// Over an eye-space depth range [zMin, zMax] (visible points have ze < 0 in a perspective view): whether the factor is 0 at every visible depth.
inline bool RangeZero(const FogIn& f, float zMin, float zMax) {
    if (!(zMin <= zMax) || !std::isfinite(zMin) || !std::isfinite(zMax)) return false;
    float w0, w1;
    if (f.projOrtho) {
        if (!WinZ(f, zMin, w0) || !WinZ(f, zMax, w1)) return false;
    } else {
        if (!(zMin < -1e-6f)) return true;               // (the whole box at or behind the eye: nothing drawn)
        if (!WinZ(f, zMin, w0)) return false;
        const float zNear = std::min(zMax, -1e-5f);      // (the nearest visible depth; the near plane clips what is closer)
        if (!WinZ(f, zNear, w1)) return false;
    }
    return FactorZero(f, w0, w1);
}
inline bool FogTypeCuttable(uint8_t fogBits) {
    const unsigned t = fogBits & 7u;
    return t == 2 || t == 4 || t == 5;
}

constexpr unsigned kMaxOpaque = 4, kMinBlended = 16, kEnterRun = 20;

struct State {
    unsigned mask = 0;
    unsigned run = 0;          // flat pictures in a row
    bool on = false;           // the path is in force for this picture
    uint64_t enters = 0, leaves = 0, flatPics = 0, pics = 0;
};

// Pure: whether this picture's draw list is a flat screen.
inline bool Flat(const CmdBuf& buf) {
    unsigned opaque = 0, blended = 0;
    for (const DrawRec& d : buf.draws) {
        if (d.rs.blend) { ++blended; continue; }
        if (!d.rs.colorWrite || d.cover || d.coverCull) continue;
        if (++opaque > kMaxOpaque) return false;
    }
    return blended >= kMinBlended;
}

// Called once a picture, before it is drawn. Returns true when on changed.
inline bool Step(State& s, const CmdBuf& buf) {
    if (!s.mask) return false;
    ++s.pics;
    const bool flat = Flat(buf);
    if (flat) ++s.flatPics;
    const bool was = s.on;
    if (!flat) { s.run = 0; s.on = false; }
    else if (++s.run >= kEnterRun) s.on = true;
    g_flatNow.store(s.on, std::memory_order_relaxed);
    if (s.on != was) { if (s.on) ++s.enters; else ++s.leaves; return true; }
    return false;
}
} // namespace vgx::menu60

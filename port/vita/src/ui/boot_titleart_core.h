// SPDX-License-Identifier: GPL-3.0-or-later
// Mario Party 5 Vita port: pictures the game makes from the player's own running copy (adapted from Melee HD's title_art_core.h), so the package carries no game artwork.
//
// The first time the title logo stands still (port/title_hook.h), the worker (boot_titleart.cpp) copies the presented
// 960x544 frame to ux0:data/mp5/art/title.rgba.  From that capture it makes the bubble icon (128x128), the LiveArea background
// (840x500) and startup picture (280x158) and a small backdrop (480x272) that the loading and Settings screens can draw.  This header
// is the part with no console calls, so the host tests run it as it is: when to capture, what a title frame looks like, cutting the
// pictures, writing them as 8-bit palette PNGs, and where they go.
//
// Nothing here knows what the title looks like beyond its geometry: Mario Party 5's picture is 4:3 (726 of 960 columns, black bars
// either side, see vgx_host_vita_mp5.cpp), so the picture area is a fixed rectangle, and every crop is a named constant that can be tuned
// from one real capture.  Where a crop could cut the wrong thing the picture is shown whole (scaled to fit over a blurred copy of
// itself) instead of cropped.  All integer arithmetic, deterministic.
//
// Adapted from Galaxy Vita's port/title_art.h (our own code): the Galaxy-specific logo finder and text remover are not used.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "port/title_art_png.h"  // Mem, Palette, Quantize, EncodePng8, PngBound, detail::Crc32 (game-independent)

namespace mp5::titleart {

using port::titleart::Mem;
using port::titleart::Palette;
using port::titleart::PngBound;
using port::titleart::Quantize;
using port::titleart::EncodePng8;
namespace detail {
using namespace port::titleart::detail;
}

constexpr int kW = 960, kH = 544;
constexpr size_t kRgbaBytes = size_t(kW) * kH * 4;
constexpr int kPicX = 117, kPicW = 726;  // Mario Party 5's 4:3 picture inside the 960x544 display ((960 - 726) / 2 columns of bars; the port presents 4:3 with bars unless MP5_VITA_STRETCH=1)
constexpr int kCaptureVersion = 2;       // raise when what is captured (not how it is turned into pictures) changes
constexpr int kPictureVersion = 3;       // raise when the pictures made from the capture change
constexpr const char* kArtDir = "ux0:data/mp5/art";
constexpr const char* kTitlePath = "ux0:data/mp5/art/title.rgba";
constexpr const char* kBackdropPath = "ux0:data/mp5/art/backdrop.rgba";  // 480x272 RGBA made from the capture (loading + Settings)
constexpr const char* kStampPath = "ux0:data/mp5/art/title.ver";
constexpr const char* kDefaultTitleId = "MP5V00001";  // MP5_VITA_TITLE_ID in port/cmake/vita.cmake

// Backdrop for the loading and Settings screens: half the display, opaque RGBA bytes (R, G, B, 255).
constexpr int kBackdropW = 480, kBackdropH = 272;
constexpr size_t kBackdropBytes = size_t(kBackdropW) * kBackdropH * 4;

// ------------------------------------------------------------------------------------------------ what to do
enum class Plan { kNone, kBuildOnly, kCapture };
struct Stamp {
    int capture = 0, picture = 0;
    long icon = -1;       // size of the shell's icon0.png right after the pictures were last made
    uint32_t sum = 0;     // BubbleSum of the bubble files right after the pictures were last made
    bool hasSum = false;
};
inline bool ParseStamp(const char* text, Stamp& out) {
    out = Stamp{};
    if (!text) return false;
    int c = 0, b = 0;
    long i = 0;
    unsigned sum = 0;
    const int n = std::sscanf(text, "MP5ART capture=%d picture=%d icon=%ld sum=%x", &c, &b, &i, &sum);
    if (n < 3) return false;
    out.capture = c;
    out.picture = b;
    out.icon = i;
    out.sum = sum;
    out.hasSum = n == 4;
    return true;
}
inline int FormatStamp(const Stamp& s, char* out, size_t size) {
    if (!s.hasSum) return std::snprintf(out, size, "MP5ART capture=%d picture=%d icon=%ld\n", s.capture, s.picture, s.icon);
    return std::snprintf(out, size, "MP5ART capture=%d picture=%d icon=%ld sum=%08x\n", s.capture, s.picture, s.icon, unsigned(s.sum));
}
// A checksum of what the home screen shows: the bytes of the app folder's icon0.png and of the shell's copy in ur0:appmeta, each
// preceded by its length (a file that cannot be read counts as length 0xFFFFFFFF and no bytes). Fed piece by piece.  A package update, the
// console's "Refresh LiveArea" or the CBOC installer putting other pictures in place shows as a different checksum.
struct BubbleSum {
    uint32_t crc = 0;
    void File(const uint8_t* data, long length) {
        const uint32_t n = length < 0 ? 0xFFFFFFFFu : uint32_t(length);
        const uint8_t head[4] = {uint8_t(n >> 24), uint8_t(n >> 16), uint8_t(n >> 8), uint8_t(n)};
        crc = detail::Crc32(head, 4, crc);
        if (length > 0 && data) crc = detail::Crc32(data, size_t(length), crc);
    }
};
// mode: MP5_TITLEART (0 off, 1 default, 2 a new capture at every start). `haveTitle`: the capture file exists with the exact size.
inline Plan Decide(int mode, bool haveTitle, const Stamp& stamp, long iconBytes, uint32_t sum) {
    if (mode <= 0) return Plan::kNone;
    if (mode >= 2) return Plan::kCapture;
    if (!haveTitle || stamp.capture != kCaptureVersion) return Plan::kCapture;
    if (stamp.picture != kPictureVersion || iconBytes < 0 || iconBytes != stamp.icon) return Plan::kBuildOnly;
    if (stamp.hasSum && stamp.sum != sum) return Plan::kBuildOnly;
    return Plan::kNone;
}

// ------------------------------------------------------------------------------------------------ when to capture
// (The game says when: port/title_hook.h.)  A sparse grid over the picture area, read from the display after the copy: nearly equal means the copy is one picture.
constexpr int kSampleRow0 = 48, kSampleRow1 = 496, kSampleCol0 = kPicX + 24, kSampleCol1 = kPicX + kPicW - 24, kSampleStep = 8;
constexpr int kSampleRows = (kSampleRow1 - kSampleRow0 + kSampleStep - 1) / kSampleStep;
constexpr int kSampleCols = (kSampleCol1 - kSampleCol0 + kSampleStep - 1) / kSampleStep;
constexpr int kSampleBytes = kSampleRows * kSampleCols * 3;
// Reads the grid from an A8B8G8R8 frame (bytes R, G, B, A in memory) with `pitchBytes` between rows.
inline void SampleFrame(const uint8_t* base, size_t pitchBytes, uint8_t* out) {
    int o = 0;
    for (int r = 0; r < kSampleRows; ++r) {
        const uint8_t* row = base + size_t(kSampleRow0 + r * kSampleStep) * pitchBytes;
        for (int c = 0; c < kSampleCols; ++c) {
            const uint8_t* p = row + size_t(kSampleCol0 + c * kSampleStep) * 4;
            out[o++] = p[0]; out[o++] = p[1]; out[o++] = p[2];
        }
    }
}
inline double MeanAbsDiff(const uint8_t* a, const uint8_t* b, int n) {
    unsigned long long sum = 0;
    for (int i = 0; i < n; ++i) sum += unsigned(a[i] > b[i] ? a[i] - b[i] : b[i] - a[i]);
    return n ? double(sum) / n : 255.0;
}
// ------------------------------------------------------------------------------------------------ is it the title
inline int Luma(const uint8_t* p) { return (p[0] * 2 + p[1] * 5 + p[2] + 4) >> 3; }
// True when the columns outside the 4:3 picture box (kPicX..kPicX+kPicW) are >= 98% dark black pillarbox bars.
inline bool HasPillarboxBars(const uint8_t* px, int bpp) {
    long bar = 0, barDark = 0;
    for (int y = 0; y < kH; y += 8)
        for (int x = 0; x < kW; x += 4) {
            if (x >= kPicX - 6 && x < kPicX + kPicW + 6) continue;
            ++bar;
            barDark += Luma(px + (size_t(y) * kW + x) * bpp) <= 16;
        }
    return bar > 0 && barDark * 100 >= bar * 98;
}
// Is this frame a presented title picture and nothing else: either 4:3 with black pillarbox bars or full-frame 16:9 widescreen,
// and in the active picture area something lit and varied (not black, not a flat fade, not blown out).
// `bpp` is 3 (RGB) or 4 (RGBA).  Game-independent on purpose: the caller says WHEN (the title scene is up); this only refuses a frame that
// is obviously not a finished picture.
inline bool LooksLikeTitle(const uint8_t* px, int bpp) {
    const bool pillarboxed = HasPillarboxBars(px, bpp);
    const int x0 = pillarboxed ? kPicX : 0;
    const int x1 = pillarboxed ? kPicX + kPicW : kW;
    long n = 0, sum = 0, sumSq = 0, black = 0;
    for (int y = 0; y < kH; y += 4)
        for (int x = x0; x < x1; x += 4) {
            const int l = Luma(px + (size_t(y) * kW + x) * bpp);
            ++n; sum += l; sumSq += long(l) * l; black += l < 12;
        }
    if (n <= 0) return false;
    const long mean = sum / n;
    const long var = sumSq / n - mean * mean;
    return mean >= 30 && mean <= 215 && var >= 25 * 25 && black * 100 <= n * 60;
}

// ------------------------------------------------------------------------------------------------ geometry of the outputs
// Every number the pictures depend on is here, each tunable from a real capture or a console screenshot.
constexpr int kIconCropX = 45, kIconCropY = 60, kIconCropSize = 420;  // 4:3: the upper-middle square of the picture
constexpr int kIconWideX = 165, kIconWideW = 640;                      // 16:9: these columns (all rows) hold the whole logo; fitted over their blurred copy
constexpr int kIconVignetteInner = 600, kIconVignette = 100;           // darker towards the rim (the bubble is a circle): from 600/1024 of the radius out, by up to 100/256
constexpr int kGateVignetteInner = 560, kGateVignette = 70;            // startup.png 280x158 (the picture above the system's Start button)
constexpr int kFillBlur = 4, kFillKeep = 150, kFeather = 10;           // the fill beside a fitted picture: blur radius at 1/4 size, brightness kept (of 256), seam feather in pixels
// bg0.png 840x500: the system draws its own gate, frames and buttons over it (style a1, as the template asks).  Assumed places, in
// background pixels (tune from a console screenshot): the gate picture and its Start button sit in the middle; the frames along the
// bottom.  There the picture is softened and darkened so that what the system draws stays legible.
constexpr int kGateX0 = 262, kGateY0 = 96, kGateX1 = 578, kGateY1 = 392;
constexpr int kCalmFeather = 96, kCalmKeep = 200, kCalmBlur = 3;
constexpr int kFrameBandY = 400, kFrameBandKeep = 190;
// The backdrop (loading screen, Settings): keep crisp (0 blur) at full brightness so boot.c can show a bright, crisp loading screen
// while Settings applies BackdropDim() to dim it for legibility.
constexpr int kBackdropSoften = 0;  // box radius of the three passes (at 480x272); 0 = crisp

namespace detail2 {
inline int64_t FloorDiv(int64_t a, int64_t b) {
    int64_t q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}
inline uint64_t ISqrt(uint64_t v) {
    uint64_t r = uint64_t(std::sqrt(double(v)));
    while (r * r > v) --r;
    while ((r + 1) * (r + 1) <= v) ++r;
    return r;
}
inline uint8_t Clamp8(int v) { return v <= 0 ? 0 : (v >= 255 ? 255 : uint8_t(v)); }
constexpr int kWeightBits = 14;
// Keys' cubic convolution (a = -1/2) at |t| = num / den, in 1/65536 units.
inline int64_t Cubic(int64_t num, int64_t den) {
    if (num < 0) num = -num;
    constexpr int64_t S = 65536;
    const int64_t t = num * S / den;
    if (t >= 2 * S) return 0;
    if (t < S) return FloorDiv(3 * t * t * t - 5 * t * t * S + 2 * S * S * S, 2 * S * S);
    return FloorDiv(-t * t * t + 5 * t * t * S - 8 * t * S * S + 4 * S * S * S, 2 * S * S);
}
struct Taps {
    Mem<int> first, count, weight;
    int stride = 0;
};
// The filter taps of outputs [firstOut, firstOut + countOut) of a resize from inSize to outSize samples.  Downscaling stretches the
// kernel by the scale (an area-weighted, antialiased cubic); weights in 1/16384 that sum to exactly 16384.
inline bool MakeTaps(Taps& t, int inSize, int outSize, int firstOut, int countOut) {
    const int64_t big = std::max(inSize, outSize), q = 2 * big;
    const int support = int((2 * big + outSize - 1) / outSize) + 1;
    t.stride = 2 * support + 2;
    if (t.stride > 512) return false;
    if (!t.first.Alloc(countOut) || !t.count.Alloc(countOut) || !t.weight.Alloc(size_t(countOut) * t.stride)) return false;
    int64_t raw[512];
    for (int i = 0; i < countOut; ++i) {
        const int64_t c2 = (2 * int64_t(firstOut + i) + 1) * inSize;
        const int xc = int(c2 / (2 * int64_t(outSize)));
        const int xmin = std::max(0, xc - support), xmax = std::min(inSize - 1, xc + support);
        const int n = xmax - xmin + 1;
        int64_t sum = 0;
        int peak = 0;
        for (int k = 0; k < n; ++k) {
            raw[k] = Cubic((2 * int64_t(xmin + k) + 1) * outSize - c2, q);
            sum += raw[k];
            if (raw[k] > raw[peak]) peak = k;
        }
        int* w = t.weight.p + size_t(i) * t.stride;
        if (sum <= 0) {
            for (int k = 0; k < n; ++k) w[k] = 0;
            w[std::min(std::max(xc - xmin, 0), n - 1)] = 1 << kWeightBits;
        } else {
            int total = 0;
            for (int k = 0; k < n; ++k) { w[k] = int(FloorDiv(raw[k] * (2 << kWeightBits) + sum, 2 * sum)); total += w[k]; }
            w[peak] += (1 << kWeightBits) - total;
        }
        t.first[i] = xmin;
        t.count[i] = n;
    }
    return true;
}
inline uint8_t Weighted(int acc) { return Clamp8((acc + (1 << (kWeightBits - 1))) >> kWeightBits); }
}  // namespace detail2

// ------------------------------------------------------------------------------------------------ resizing and compositing
// Resizes the sw x sh RGB image `src` (`stride` pixels per row) to fullW x fullH and writes only the window [ox, ox+ow) x [oy, oy+oh)
// of the result (tightly packed) to `dst`.  Separable, horizontal pass first into an 8-bit intermediate.
inline bool Resample(const uint8_t* src, int sw, int sh, int stride, int fullW, int fullH, int ox, int oy, int ow, int oh, uint8_t* dst) {
    using namespace detail2;
    Taps tx, ty;
    if (!MakeTaps(tx, sw, fullW, ox, ow) || !MakeTaps(ty, sh, fullH, oy, oh)) return false;
    int rowLo = sh, rowHi = 0;
    for (int i = 0; i < oh; ++i) { rowLo = std::min(rowLo, ty.first[i]); rowHi = std::max(rowHi, ty.first[i] + ty.count[i]); }
    if (rowHi <= rowLo) return false;
    Mem<uint8_t> mid;
    if (!mid.Alloc(size_t(rowHi - rowLo) * ow * 3)) return false;
    for (int y = rowLo; y < rowHi; ++y) {
        const uint8_t* s = src + size_t(y) * stride * 3;
        uint8_t* d = mid.p + size_t(y - rowLo) * ow * 3;
        for (int x = 0; x < ow; ++x) {
            const int* w = tx.weight.p + size_t(x) * tx.stride;
            const uint8_t* p = s + size_t(tx.first[x]) * 3;
            int a = 0, b = 0, c = 0;   // (weights of 14 bits that sum to 1, times 8 bits: 32 bits hold it)
            for (int k = 0; k < tx.count[x]; ++k, p += 3) { a += w[k] * p[0]; b += w[k] * p[1]; c += w[k] * p[2]; }
            d[x * 3] = Weighted(a); d[x * 3 + 1] = Weighted(b); d[x * 3 + 2] = Weighted(c);
        }
    }
    Mem<int> acc;   // a row at a time, so that the memory is read in order
    if (!acc.Alloc(size_t(ow) * 3)) return false;
    for (int y = 0; y < oh; ++y) {
        const int* w = ty.weight.p + size_t(y) * ty.stride;
        std::memset(acc.p, 0, sizeof(int) * size_t(ow) * 3);
        for (int k = 0; k < ty.count[y]; ++k) {
            const uint8_t* m = mid.p + size_t(ty.first[y] + k - rowLo) * ow * 3;
            const int f = w[k];
            for (int x = 0; x < ow * 3; ++x) acc.p[x] += f * m[x];
        }
        uint8_t* d = dst + size_t(y) * ow * 3;
        for (int x = 0; x < ow * 3; ++x) d[x] = Weighted(acc.p[x]);
    }
    return true;
}
// The sw x sh picture scaled until it covers w x h, centred and cut to w x h.
inline bool Cover(const uint8_t* src, int sw, int sh, int stride, int w, int h, uint8_t* dst) {
    int rw, rh;
    if (int64_t(w) * sh >= int64_t(h) * sw) { rw = w; rh = int((2 * int64_t(sh) * w + sw) / (2 * int64_t(sw))); }
    else { rh = h; rw = int((2 * int64_t(sw) * h + sh) / (2 * int64_t(sh))); }
    return Resample(src, sw, sh, stride, rw, rh, (rw - w) / 2, (rh - h) / 2, w, h, dst);
}
// Three passes of a box blur of radius r over a w x h plane of ints (edges repeat), in place; `tmp` holds w*h ints.
inline void BoxBlur3(int* a, int* tmp, int w, int h, int r) {
    if (r <= 0) return;
    const int n = 2 * r + 1;
    // Running sums: one value enters and one leaves per step (the edges repeat).
    for (int pass = 0; pass < 3; ++pass) {
        for (int y = 0; y < h; ++y) {
            const int* in = a + size_t(y) * w;
            int* out = tmp + size_t(y) * w;
            int s = 0;
            for (int k = -r; k <= r; ++k) s += in[std::min(std::max(k, 0), w - 1)];
            for (int x = 0; x < w; ++x) {
                out[x] = s / n;
                s += in[std::min(x + r + 1, w - 1)] - in[std::max(x - r, 0)];
            }
        }
        for (int x = 0; x < w; ++x) {
            int s = 0;
            for (int k = -r; k <= r; ++k) s += tmp[size_t(std::min(std::max(k, 0), h - 1)) * w + x];
            for (int y = 0; y < h; ++y) {
                a[size_t(y) * w + x] = s / n;
                s += tmp[size_t(std::min(y + r + 1, h - 1)) * w + x] - tmp[size_t(std::max(y - r, 0)) * w + x];
            }
        }
    }
}
// Blurs an RGB picture (w x h) in place.
inline bool BlurRgb(uint8_t* rgb, int w, int h, int r) {
    Mem<int> plane, tmp;
    if (!plane.Alloc(size_t(w) * h) || !tmp.Alloc(size_t(w) * h)) return false;
    for (int c = 0; c < 3; ++c) {
        for (size_t i = 0; i < size_t(w) * h; ++i) plane[i] = rgb[i * 3 + c];
        BoxBlur3(plane.p, tmp.p, w, h, r);
        for (size_t i = 0; i < size_t(w) * h; ++i) rgb[i * 3 + c] = uint8_t(plane[i]);
    }
    return true;
}
// The active picture area of an RGBA capture as packed RGB: kPicW x kH if 4:3 pillarboxed, or full kW x kH if 16:9 widescreen.
inline bool ExtractPicture(const uint8_t* rgba, Mem<uint8_t>& rgb, int& outW) {
    const bool pillarboxed = HasPillarboxBars(rgba, 4);
    const int x0 = pillarboxed ? kPicX : 0;
    outW = pillarboxed ? kPicW : kW;
    if (!rgb.Alloc(size_t(outW) * kH * 3)) return false;
    for (int y = 0; y < kH; ++y)
        for (int x = 0; x < outW; ++x) {
            const uint8_t* s = rgba + (size_t(y) * kW + x0 + x) * 4;
            uint8_t* d = rgb.p + (size_t(y) * outW + x) * 3;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
        }
    return true;
}
inline bool ExtractPicture(const uint8_t* rgba, Mem<uint8_t>& rgb) {
    int w = 0;
    return ExtractPicture(rgba, rgb, w);
}
// The whole sw x sh picture, scaled to fit inside w x h and centred, over a darkened, blurred copy of itself that covers w x h.  No
// part of the picture is cut off.  When the fit leaves bars, its two edges are feathered into the fill.
inline bool FitOnBlur(const uint8_t* src, int sw, int sh, int w, int h, uint8_t* dst) {
    using namespace detail2;
    // The fill: cover at a quarter of the size, blur, darken, scale back up (cheap and smooth).
    const int fw = std::max(8, w / 4), fh = std::max(8, h / 4);
    {
        Mem<uint8_t> small;
        if (!small.Alloc(size_t(fw) * fh * 3) || !Cover(src, sw, sh, sw, fw, fh, small.p)) return false;
        if (!BlurRgb(small.p, fw, fh, kFillBlur)) return false;
        for (size_t i = 0; i < size_t(fw) * fh * 3; ++i) small[i] = uint8_t((small[i] * kFillKeep + 128) >> 8);
        if (!Resample(small.p, fw, fh, fw, w, h, 0, 0, w, h, dst)) return false;
    }
    int pw, ph;
    if (int64_t(w) * sh >= int64_t(h) * sw) { ph = h; pw = int((2 * int64_t(sw) * h + sh) / (2 * int64_t(sh))); }
    else { pw = w; ph = int((2 * int64_t(sh) * w + sw) / (2 * int64_t(sw))); }
    pw = std::min(pw, w);
    ph = std::min(ph, h);
    Mem<uint8_t> fitted;
    if (!fitted.Alloc(size_t(pw) * ph * 3) || !Resample(src, sw, sh, sw, pw, ph, 0, 0, pw, ph, fitted.p)) return false;
    const int px = (w - pw) / 2, py = (h - ph) / 2;
    for (int y = 0; y < ph; ++y)
        for (int x = 0; x < pw; ++x) {
            int m = 256;  // coverage of the picture: ramps in over kFeather pixels at the edges that touch the fill
            if (px > 0) { const int e = std::min(x, pw - 1 - x); if (e < kFeather) m = std::min(m, (e + 1) * 256 / (kFeather + 1)); }
            if (py > 0) { const int e = std::min(y, ph - 1 - y); if (e < kFeather) m = std::min(m, (e + 1) * 256 / (kFeather + 1)); }
            uint8_t* d = dst + (size_t(py + y) * w + px + x) * 3;
            const uint8_t* s = fitted.p + (size_t(y) * pw + x) * 3;
            for (int c = 0; c < 3; ++c) d[c] = Clamp8(d[c] + int(FloorDiv((int(s[c]) - int(d[c])) * m + 128, 256)));
        }
    return true;
}
// Darker towards the edge of the ellipse that fills w x h: nothing inside `inner` (of 1024 of the radius), then easing in to
// `strength` (of 256) at the edge and beyond.
inline void Vignette(uint8_t* img, int w, int h, int inner, int strength) {
    const int64_t in2 = int64_t(inner) * inner, full = 1024 * 1024;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const int64_t dx = int64_t(2 * x + 1 - w) * 1024 / w, dy = int64_t(2 * y + 1 - h) * 1024 / h;
            const int64_t d2 = dx * dx + dy * dy;
            if (d2 <= in2) continue;
            int64_t f = std::min<int64_t>(256, (d2 - in2) * 256 / (full - in2));
            f = f * f / 256;
            const int k = 256 - int(f * strength / 256);
            uint8_t* p = img + (size_t(y) * w + x) * 3;
            for (int c = 0; c < 3; ++c) p[c] = uint8_t((p[c] * k + 128) >> 8);
        }
}
// The LiveArea background: softened and darkened where the system draws its gate, darker towards the bottom frames.  The blur is only
// computed around the gate (the treatment's reach plus 3 blur radii).
inline bool CalmZones(uint8_t* img, int w, int h) {
    const int rx0 = std::max(0, kGateX0 - kCalmFeather - 3 * kCalmBlur), rx1 = std::min(w, kGateX1 + 1 + kCalmFeather + 3 * kCalmBlur);
    const int ry0 = std::max(0, kGateY0 - kCalmFeather - 3 * kCalmBlur), ry1 = std::min(h, kGateY1 + 1 + kCalmFeather + 3 * kCalmBlur);
    const int rw = rx1 - rx0, rh = ry1 - ry0;
    if (rw <= 0 || rh <= 0) return false;
    Mem<int> plane, tmp;
    Mem<uint8_t> blurred;
    if (!plane.Alloc(size_t(rw) * rh) || !tmp.Alloc(size_t(rw) * rh) || !blurred.Alloc(size_t(rw) * rh * 3)) return false;
    for (int c = 0; c < 3; ++c) {
        for (int y = 0; y < rh; ++y)
            for (int x = 0; x < rw; ++x) plane[size_t(y) * rw + x] = img[(size_t(ry0 + y) * w + rx0 + x) * 3 + c];
        BoxBlur3(plane.p, tmp.p, rw, rh, kCalmBlur);
        for (size_t i = 0; i < size_t(rw) * rh; ++i) blurred[i * 3 + c] = uint8_t(plane[i]);
    }
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const int64_t dx = std::max({kGateX0 - x, x - kGateX1, 0}), dy = std::max({kGateY0 - y, y - kGateY1, 0});
            const int d = int(detail2::ISqrt(uint64_t(dx * dx + dy * dy)));
            int t = d >= kCalmFeather ? 0 : 256 - d * 256 / kCalmFeather;
            t = t * t * (768 - 2 * t) / 65536;  // smoothstep, 0..256
            int k = 256 - t * (256 - kCalmKeep) / 256;
            if (y >= kFrameBandY) k = k * (256 - (y - kFrameBandY) * (256 - kFrameBandKeep) / (h - kFrameBandY)) / 256;
            uint8_t* p = img + (size_t(y) * w + x) * 3;
            for (int c = 0; c < 3; ++c) {
                int v = p[c];
                if (t > 0) {
                    const int b = blurred[(size_t(y - ry0) * rw + (x - rx0)) * 3 + c];
                    v += int(detail2::FloorDiv(int64_t(b - v) * t + 128, 256));
                }
                p[c] = detail2::Clamp8((v * k + 128) >> 8);
            }
        }
    return true;
}

// ------------------------------------------------------------------------------------------------ the backdrop
// The 480x272 backdrop (opaque RGBA bytes) from a 960x544 RGBA capture: full-frame 16:9 resampled directly, or 4:3 fitted over blur.
// `out` holds kBackdropBytes.
inline bool BuildBackdrop(const uint8_t* rgba, uint8_t* out) {
    Mem<uint8_t> pic, rgb;
    int picW = 0;
    if (!ExtractPicture(rgba, pic, picW) || !rgb.Alloc(size_t(kBackdropW) * kBackdropH * 3)) return false;
    const bool ok = (picW == kW) ? Resample(pic.p, picW, kH, picW, kBackdropW, kBackdropH, 0, 0, kBackdropW, kBackdropH, rgb.p)
                                 : FitOnBlur(pic.p, picW, kH, kBackdropW, kBackdropH, rgb.p);
    if (!ok) return false;
    if (kBackdropSoften > 0 && !BlurRgb(rgb.p, kBackdropW, kBackdropH, kBackdropSoften)) return false;
    for (size_t i = 0; i < size_t(kBackdropW) * kBackdropH; ++i) {
        out[i * 4] = rgb[i * 3]; out[i * 4 + 1] = rgb[i * 3 + 1]; out[i * 4 + 2] = rgb[i * 3 + 2]; out[i * 4 + 3] = 255;
    }
    return true;
}
// Brightness (out of 256) a screen with light text draws the backdrop at on screen row `y` (0..543): dim everywhere, darker from the
// header down through the rows, easing back at the bottom edge.
inline unsigned BackdropDim(unsigned y) {
    constexpr unsigned outer = 96, inner = 62, rampStart = 16, rampEnd = 48, tailStart = 490, tailEnd = 530;
    if (y <= rampStart) return outer;
    if (y < rampEnd) return outer - (outer - inner) * (y - rampStart) / (rampEnd - rampStart);
    if (y < tailStart) return inner;
    if (y < tailEnd) return inner + (outer - inner) * (y - tailStart) / (tailEnd - tailStart);
    return outer;
}

// ------------------------------------------------------------------------------------------------ the four pictures
enum Picture { kBackground, kStartup, kIcon, kPic0, kPictureCount };   // in the order they are made: what the home screen shows first
inline void PictureSize(int which, int& w, int& h) {
    static const int sizes[kPictureCount][2] = {{840, 500}, {280, 158}, {128, 128}, {kW, kH}};
    w = sizes[which][0];
    h = sizes[which][1];
}
// Where a picture goes.  Retail Vita mounts ux0:app/<ID>/ read-only, so ur0:appmeta/<ID>/ (what the shell actually shows) is the primary
// target and the app folder is written only when it happens to be writable.  out[0] = app folder, out[1] = the shell's copy.  The LiveArea
// pictures' names are the ones the package's template.xml names (bg0.png, startup.png; icon0.png is the bubble; pic0.png is the launch splash).
// `liveAreaMeta`: the shell's LiveArea copy exists (the worker checks); a folder made here would hold a LiveArea without its template.
inline int Targets(int which, const char* titleId, char (&out)[2][96], bool liveAreaMeta = true) {
    static const char* const app[kPictureCount] = {
        "sce_sys/livearea/contents/bg0.png", "sce_sys/livearea/contents/startup.png", "sce_sys/icon0.png", "sce_sys/pic0.png"};
    std::snprintf(out[0], sizeof out[0], "ux0:app/%s/%s", titleId, app[which]);
    if (which == kPic0 || which == kIcon) {
        std::snprintf(out[1], sizeof out[1], "ur0:appmeta/%s/%s", titleId, which == kPic0 ? "pic0.png" : "icon0.png");
        return 2;
    }
    if (liveAreaMeta) {
        std::snprintf(out[1], sizeof out[1], "ur0:appmeta/%s/livearea/contents/%s", titleId, which == kBackground ? "bg0.png" : "startup.png");
        return 2;
    }
    return 1;
}
inline bool ValidTitleId(const char* id) {
    if (!id || std::strlen(id) != 9) return false;
    for (int i = 0; i < 9; ++i)
        if (!((id[i] >= 'A' && id[i] <= 'Z') || (id[i] >= '0' && id[i] <= '9'))) return false;
    return true;
}

using PictureSink = bool (*)(void* context, int which, const uint8_t* png, size_t length);
// Makes the four pictures from a 960x544 RGBA capture and hands each PNG to `sink`.  `okCount` = how many it accepted.
//   pic0.png    full-brightness, crisp 960x544 launch splash (direct copy for 16:9, FitOnBlur for 4:3);
//   bg0.png     the picture fitted whole over its blurred copy (840x500), softened and darkened where the system draws its gate and frames;
//   startup.png the same fit at 280x158 with a light vignette;
//   icon0.png   the upper-middle square of the picture (kIconCropSize centred horizontally) at 128x128, darker towards the rim of the round bubble.
// Memory: about 6 MiB at the peak on top of the 2 MiB capture, all from malloc, released before it returns.
inline bool BuildPictures(const uint8_t* rgba, PictureSink sink, void* context, int* okCount = nullptr) {
    if (okCount) *okCount = 0;
    Mem<uint8_t> pic;
    int picW = 0;
    if (!ExtractPicture(rgba, pic, picW)) return false;
    Mem<uint8_t> img, idx, png;
    if (!img.Alloc(size_t(kW) * kH * 3) || !idx.Alloc(size_t(kW) * kH) || !png.Alloc(PngBound(kW, kH))) return false;
    bool all = true;
    for (int which = 0; which < kPictureCount; ++which) {
        int w, h;
        PictureSize(which, w, h);
        const uint8_t* src = img.p;
        bool ok = true;
        if (which == kPic0) {
            if (picW == kW) src = pic.p;
            else ok = FitOnBlur(pic.p, picW, kH, w, h, img.p);
        } else if (which == kBackground) {
            // 16:9 covers the page (5 % less at the sides); 4:3 is fitted whole
            ok = (picW == kW ? Cover(pic.p, picW, kH, picW, w, h, img.p) : FitOnBlur(pic.p, picW, kH, w, h, img.p)) && CalmZones(img.p, w, h);
        } else if (which == kStartup) {
            ok = picW == kW ? Cover(pic.p, picW, kH, picW, w, h, img.p) : FitOnBlur(pic.p, picW, kH, w, h, img.p);
            if (ok) Vignette(img.p, w, h, kGateVignetteInner, kGateVignette);
        } else {
            if (picW == kW) {
                Mem<uint8_t> part;   // (FitOnBlur takes a packed picture)
                ok = part.Alloc(size_t(kIconWideW) * kH * 3);
                for (int y = 0; ok && y < kH; ++y) std::memcpy(part.p + size_t(y) * kIconWideW * 3, pic.p + (size_t(y) * picW + kIconWideX) * 3, size_t(kIconWideW) * 3);
                ok = ok && FitOnBlur(part.p, kIconWideW, kH, w, h, img.p);
            } else {
                const int iconX = std::max(0, (picW - kIconCropSize) / 2);
                ok = Resample(pic.p + (size_t(kIconCropY) * picW + iconX) * 3, kIconCropSize, kIconCropSize, picW, w, h, 0, 0, w, h, img.p);
            }
            if (ok) Vignette(img.p, w, h, kIconVignetteInner, kIconVignette);
        }
        Palette pal;
        size_t length = 0;
        ok = ok && Quantize(src, w, h, idx.p, pal) && EncodePng8(idx.p, w, h, pal, png.p, png.n, length);
        if (ok && sink(context, which, png.p, length) && okCount) ++*okCount;
        all = all && ok;
    }
    return all;
}

}  // namespace mp5::titleart

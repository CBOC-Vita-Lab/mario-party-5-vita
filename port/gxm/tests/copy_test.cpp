// The back end's copy loop and swizzle loops, brute force: plain x86 build, or the real NEON code under qemu-arm (run_copy_test.sh).
#include "vgx_swizzle_layout.h"
#include "gxm_copy.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace vgx::swz;
static uint8_t* const S = (uint8_t*)std::malloc(8u << 20);
static uint8_t* const A = (uint8_t*)std::malloc(8u << 20);
static uint8_t* const B = (uint8_t*)std::malloc(8u << 20);
int main() {
    unsigned bad = 0, n = 0;
    uint32_t r = 1234567u;
    for (uint32_t i = 0; i < (8u << 20); ++i) { r = r * 1664525u + 1013904223u; S[i] = uint8_t(r >> 24); }
    for (unsigned bpp = 1; bpp <= 16; bpp <<= 1) {
        const uint32_t top = bpp >= 8 ? 512u : 1024u;
        for (uint32_t w = 1; w <= top; w <<= 1)
            for (uint32_t h = 1; h <= top; h <<= 1) {
                const size_t bytes = size_t(w) * h * bpp;
                for (uint32_t y = 0; y < h; ++y) for (uint32_t x = 0; x < w; ++x)
                    std::memcpy(A + size_t(SwizzledIndex(x, y, w, h)) * bpp, S + (size_t(y) * w + x) * bpp, bpp);
                std::memset(B, 0x5A, bytes + 64);
                if (bpp == 1) SwizzleU8(S, B, w, h);
                else if (bpp == 2) SwizzleU16(S, B, w, h);
                else if (bpp == 4) SwizzleU32(S, B, w, h);
                else if (bpp == 8) SwizzleBlocks<8>(S, B, w, h);
                else SwizzleBlocks<16>(S, B, w, h);
                ++n;
                bool past = false;
                for (unsigned i = 0; i < 64; ++i) past |= B[bytes + i] != 0x5A;
                if (std::memcmp(A, B, bytes) || past) { ++bad; std::printf("swizzle differs: %u bytes, %ux%u\n", bpp, (unsigned)w, (unsigned)h); }
            }
    }
    std::printf("swizzle: %u sizes, %u bad\n", n, bad);
    unsigned cn = 0, cbad = 0;
    for (int mode = 0; mode < 2; ++mode)
        for (unsigned so = 0; so < 36; so += (so < 5 ? 1 : 7))
            for (unsigned d0 = 0; d0 < 36; ++d0)
                for (size_t len = 0; len < 700; len += (len < 330 ? 1 : 37)) {
                    std::memset(B, 0x5A, len + d0 + 80);
                    vgx::gxm::WriteCombineCopyEx(B + d0, S + so, len, mode, 256);
                    bool ok = std::memcmp(B + d0, S + so, len) == 0;
                    for (unsigned i = 0; i < d0; ++i) ok &= B[i] == 0x5A;
                    for (unsigned i = 0; i < 64; ++i) ok &= B[d0 + len + i] == 0x5A;
                    ++cn; if (!ok) ++cbad;
                }
    std::printf("copy: %u cases, %u bad\n", cn, cbad);
    return bad || cbad;
}

// readback1: vgx_cpucopy.h encoder checks. g++ -std=c++17 -I../vgx/src vgx_cpucopy_test.cpp && ./a.out
#include "../vgx/src/vgx_cpucopy.h"
#include <cstdio>
#include <cstring>
#include <vector>
using namespace vgx::cpucopy;
static int bad = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); ++bad; } } while (0)
int main() {
    // RGB5A3 56x60 (m505 kind 0): size 0x1A40 = 3360 texels * 2
    CHECK(BufferSize(0x05, 56, 60) == 6720);
    CHECK(BufferSize(0x05, 80, 68) == 80 * 68 * 2);
    CHECK(BufferSize(0x06, 8, 8) == 4 * 64);
    CHECK(BufferSize(0x00, 8, 8) == 32);
    CHECK(BufferSize(0x01, 26, 22) == 4 * 6 * 32); // I8 0x1A x 0x16: 4 x 6 tiles
    // opaque black -> 0x8000, transparent black -> alpha 0 mode
    std::vector<uint8_t> src(4 * 4 * 4, 0), out(32);
    for (int i = 0; i < 16; ++i) src[i * 4 + 3] = 255;
    CHECK(Encode(0x05, src.data(), 4, 4, 4, 4, false, out.data()));
    CHECK(out[0] == 0x80 && out[1] == 0x00);
    for (int i = 0; i < 16; ++i) src[i * 4 + 3] = 0;
    CHECK(Encode(0x05, src.data(), 4, 4, 4, 4, false, out.data()));
    CHECK(out[0] == 0x00 && out[1] == 0x00);
    // white opaque -> 0xFFFF; a texel at (1,0) of the tile goes to bytes 2,3 (row-major inside the tile)
    for (int i = 0; i < 16; ++i) { src[i * 4] = src[i * 4 + 1] = src[i * 4 + 2] = 0; src[i * 4 + 3] = 255; }
    src[1 * 4] = src[1 * 4 + 1] = src[1 * 4 + 2] = 255;
    Encode(0x05, src.data(), 4, 4, 4, 4, false, out.data());
    CHECK(out[2] == 0xFF && out[3] == 0xFF && out[0] == 0x80);
    // flipY: the source's last row becomes row 0
    for (int i = 0; i < 16; ++i) src[i * 4] = src[i * 4 + 1] = src[i * 4 + 2] = 0;
    src[(3 * 4 + 2) * 4] = 255; // source row 3 (the last), x 2: red
    Encode(0x05, src.data(), 4, 4, 4, 4, true, out.data());
    CHECK(out[4] == 0xFC && out[5] == 0x00); // row 0, x 2 -> bytes 4,5: 1 11111 00000 00000
    // RGB565 white
    for (int i = 0; i < 16; ++i) src[i * 4] = src[i * 4 + 1] = src[i * 4 + 2] = 255;
    Encode(0x04, src.data(), 4, 4, 4, 4, false, out.data());
    CHECK(out[0] == 0xFF && out[1] == 0xFF);
    // RGBA8: AR half then GB half
    std::vector<uint8_t> o64(64);
    for (int i = 0; i < 16; ++i) { src[i * 4] = 1; src[i * 4 + 1] = 2; src[i * 4 + 2] = 3; src[i * 4 + 3] = 4; }
    Encode(0x06, src.data(), 4, 4, 4, 4, false, o64.data());
    CHECK(o64[0] == 4 && o64[1] == 1 && o64[32] == 2 && o64[33] == 3);
    // scaled source (8x8 -> 4x4): nearest at texel centres
    std::vector<uint8_t> big(8 * 8 * 4, 0);
    for (int i = 0; i < 64; ++i) big[i * 4 + 3] = 255;
    big[(3 * 8 + 3) * 4] = 200; // sample for dst (1,1): sx = (3*8)/8 = 3
    Encode(0x01, big.data(), 8, 8, 4, 4, false, out.data()); // I8: one 8x4 tile; R in byte
    CHECK(out[1 * 8 + 1] == 200);
    // I4 nibble order: high nibble first
    std::vector<uint8_t> i4(8 * 8 * 4, 0);
    i4[0] = 0xF0; i4[4] = 0x30;
    std::vector<uint8_t> o32(32);
    Encode(0x00, i4.data(), 8, 8, 8, 8, false, o32.data());
    CHECK(o32[0] == 0xF3);
    std::printf(bad ? "FAILED %d\n" : "ok\n", bad);
    return bad != 0;
}

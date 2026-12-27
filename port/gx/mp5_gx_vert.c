/* Out-of-line vertex submission functions for the MP5 game.
 * The game's TARGET_PC include/dolphin/gx/GXVert.h declares GXPosition3f32() etc. as external functions (the
 * aurora layout); the retail SDK headers used here (sdk/dolphin/include, PORT_GX) define them as static inline
 * writes into the GX FIFO staging buffer. Each inline is renamed with a prefix while the header is read, then
 * wrapped by a real function. Compiled against the SDK headers, never the game's. */
#define PORT_GX 1
#include <dolphin/types.h>

#define GXPosition3f32 sdk_GXPosition3f32
#define GXPosition3u8 sdk_GXPosition3u8
#define GXPosition3s8 sdk_GXPosition3s8
#define GXPosition3u16 sdk_GXPosition3u16
#define GXPosition3s16 sdk_GXPosition3s16
#define GXPosition2f32 sdk_GXPosition2f32
#define GXPosition2u8 sdk_GXPosition2u8
#define GXPosition2s8 sdk_GXPosition2s8
#define GXPosition2u16 sdk_GXPosition2u16
#define GXPosition2s16 sdk_GXPosition2s16
#define GXPosition1x16 sdk_GXPosition1x16
#define GXPosition1x8 sdk_GXPosition1x8
#define GXNormal3f32 sdk_GXNormal3f32
#define GXNormal3s16 sdk_GXNormal3s16
#define GXNormal3s8 sdk_GXNormal3s8
#define GXNormal1x16 sdk_GXNormal1x16
#define GXNormal1x8 sdk_GXNormal1x8
#define GXColor4u8 sdk_GXColor4u8
#define GXColor3u8 sdk_GXColor3u8
#define GXColor1u32 sdk_GXColor1u32
#define GXColor1u16 sdk_GXColor1u16
#define GXColor1x16 sdk_GXColor1x16
#define GXColor1x8 sdk_GXColor1x8
#define GXTexCoord2f32 sdk_GXTexCoord2f32
#define GXTexCoord2s16 sdk_GXTexCoord2s16
#define GXTexCoord2u16 sdk_GXTexCoord2u16
#define GXTexCoord2s8 sdk_GXTexCoord2s8
#define GXTexCoord2u8 sdk_GXTexCoord2u8
#define GXTexCoord1f32 sdk_GXTexCoord1f32
#define GXTexCoord1s16 sdk_GXTexCoord1s16
#define GXTexCoord1u16 sdk_GXTexCoord1u16
#define GXTexCoord1s8 sdk_GXTexCoord1s8
#define GXTexCoord1u8 sdk_GXTexCoord1u8
#define GXTexCoord1x16 sdk_GXTexCoord1x16
#define GXTexCoord1x8 sdk_GXTexCoord1x8
#include <dolphin/gx/GXVert.h>
#undef GXPosition3f32
#undef GXPosition3u8
#undef GXPosition3s8
#undef GXPosition3u16
#undef GXPosition3s16
#undef GXPosition2f32
#undef GXPosition2u8
#undef GXPosition2s8
#undef GXPosition2u16
#undef GXPosition2s16
#undef GXPosition1x16
#undef GXPosition1x8
#undef GXNormal3f32
#undef GXNormal3s16
#undef GXNormal3s8
#undef GXNormal1x16
#undef GXNormal1x8
#undef GXColor4u8
#undef GXColor3u8
#undef GXColor1u32
#undef GXColor1u16
#undef GXColor1x16
#undef GXColor1x8
#undef GXTexCoord2f32
#undef GXTexCoord2s16
#undef GXTexCoord2u16
#undef GXTexCoord2s8
#undef GXTexCoord2u8
#undef GXTexCoord1f32
#undef GXTexCoord1s16
#undef GXTexCoord1u16
#undef GXTexCoord1s8
#undef GXTexCoord1u8
#undef GXTexCoord1x16
#undef GXTexCoord1x8
#undef GXEnd

#define W3(n, T) void n(T x, T y, T z) { sdk_##n(x, y, z); }
#define W2(n, T) void n(T x, T y) { sdk_##n(x, y); }
#define W1(n, T) void n(T x) { sdk_##n(x); }
void GXPosition3f32(f32 x, f32 y, f32 z) {
    uint8_t* p;
    if (__PortGXFifoRoom(&p, 12)) {
        p = __PortGXPut_f32(p, x);
        p = __PortGXPut_f32(p, y);
        __PortGXFifoCommit(__PortGXPut_f32(p, z));
        return;
    }
    __PortGXFifo_f32(x); __PortGXFifo_f32(y); __PortGXFifo_f32(z);
}
W3(GXPosition3u8, u8) W3(GXPosition3s8, s8) W3(GXPosition3u16, u16) W3(GXPosition3s16, s16)
void GXPosition2f32(f32 x, f32 y) {
    uint8_t* p;
    if (__PortGXFifoRoom(&p, 8)) {
        p = __PortGXPut_f32(p, x);
        __PortGXFifoCommit(__PortGXPut_f32(p, y));
        return;
    }
    __PortGXFifo_f32(x); __PortGXFifo_f32(y);
}
W2(GXPosition2u8, u8) W2(GXPosition2s8, s8) W2(GXPosition2u16, u16) W2(GXPosition2s16, s16)
W1(GXPosition1x16, u16) W1(GXPosition1x8, u8)
void GXNormal3f32(f32 x, f32 y, f32 z) {
    uint8_t* p;
    if (__PortGXFifoRoom(&p, 12)) {
        p = __PortGXPut_f32(p, x);
        p = __PortGXPut_f32(p, y);
        __PortGXFifoCommit(__PortGXPut_f32(p, z));
        return;
    }
    __PortGXFifo_f32(x); __PortGXFifo_f32(y); __PortGXFifo_f32(z);
}
W3(GXNormal3s16, s16) W3(GXNormal3s8, s8) W1(GXNormal1x16, u16) W1(GXNormal1x8, u8)
void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    uint8_t* p;
    if (__PortGXFifoRoom(&p, 4)) {
        p[0] = r; p[1] = g; p[2] = b; p[3] = a;
        __PortGXFifoCommit(p + 4);
        return;
    }
    __PortGXFifo_u8(r); __PortGXFifo_u8(g); __PortGXFifo_u8(b); __PortGXFifo_u8(a);
}
W3(GXColor3u8, u8) W1(GXColor1u32, u32) W1(GXColor1u16, u16) W1(GXColor1x16, u16) W1(GXColor1x8, u8)
void GXTexCoord2f32(f32 s, f32 t) {
    uint8_t* p;
    if (__PortGXFifoRoom(&p, 8)) {
        p = __PortGXPut_f32(p, s);
        __PortGXFifoCommit(__PortGXPut_f32(p, t));
        return;
    }
    __PortGXFifo_f32(s); __PortGXFifo_f32(t);
}
W2(GXTexCoord2s16, s16) W2(GXTexCoord2u16, u16) W2(GXTexCoord2s8, s8) W2(GXTexCoord2u8, u8)
/* the game's (aurora-style) header declares the 1-component forms with two parameters; only the first is meaningful */
void GXTexCoord1f32(f32 s, f32 t) { sdk_GXTexCoord1f32(s); }
void GXTexCoord1u16(u16 s, u16 t) { sdk_GXTexCoord1u16(s); }
void GXTexCoord1s16(s16 s, s16 t) { sdk_GXTexCoord1s16(s); }
void GXTexCoord1u8(u8 s, u8 t) { sdk_GXTexCoord1u8(s); }
void GXTexCoord1s8(s8 s, s8 t) { sdk_GXTexCoord1s8(s); }
W1(GXTexCoord1x16, u16) W1(GXTexCoord1x8, u8)
void GXEnd(void) {}
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif
/* many vertices at once: `n` 32-bit words, sent big endian as GXPosition3f32 and the like do */
void PortGXVertexWords(const u32* w, u32 n) {
    while (n) {
        const u32 k = n < 1024u ? n : 1024u;
        uint8_t* p;
        u32 i = 0;
        if (__PortGXFifoRoom(&p, k * 4u)) {
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
            for (; i + 4u <= k; i += 4u) vst1q_u8(p + i * 4u, vrev32q_u8(vreinterpretq_u8_u32(vld1q_u32(w + i))));
#endif
            for (; i < k; ++i) (void) __PortGXPut_u32(p + i * 4u, w[i]);
            __PortGXFifoCommit(p + k * 4u);
        } else {
            for (; i < k; ++i) __PortGXFifo_u32(w[i]);
        }
        w += k;
        n -= k;
    }
}
/* many vertices at once: the bytes the single calls above would have written (big endian), between GXBegin and GXEnd */
void PortGXVertexBytes(const void* src, u32 n) {
    const uint8_t* s = (const uint8_t*)src;
    uint8_t* p;
    if (__PortGXFifoRoom(&p, n)) {
        memcpy(p, s, n);
        __PortGXFifoCommit(p + n);
        return;
    }
    while (n--) __PortGXFifo_u8(*s++);
}

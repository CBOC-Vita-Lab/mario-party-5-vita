#include "game/data.h"
#include "game/memory.h"
#include "dolphin/os.h"
#include "zlib.h"

#if defined(BYTESWAPPING) || defined(TARGET_PC)
#include <string.h>
#endif
#ifdef BYTESWAPPING
#include "port/byteswap.h"
#endif

typedef struct Decode_s
{
    u8 *src;
    u8 *dst;
    u32 size;
} DECODE;

static u8 TextBuffer[1024];

static int HuDecodeZlib(DECODE *decode);

#ifdef TARGET_PC
static void HuDecodeNone(DECODE *decode)
{
    if (decode->size) {
        memcpy(decode->dst, decode->src, decode->size);
        decode->src += decode->size;
        decode->dst += decode->size;
        decode->size = 0;
    }
}

static void HuDecodeLz(DECODE *decode)
{
    u16 flag = 0;
    u16 pos = 958;
    const u8 *src = decode->src;
    u8 *dst = decode->dst;
    u32 size = decode->size;
    u8 *tb = TextBuffer;

    memset(tb, 0, sizeof(TextBuffer));
    while (size) {
        flag >>= 1;
        if (!(flag & 0x100)) {
            flag = (*src++) | 0xFF00;
        }
        if (flag & 0x1) {
            tb[pos++] = *dst++ = *src++;
            pos &= 0x3FF;
            size--;
        } else {
            s32 i = *src++;
            s32 copyLen = *src++;
            i |= ((copyLen & ~0x3F) << 2);
            copyLen = (copyLen & 0x3F) + 3;
            if (i + copyLen <= 1024 && pos + copyLen <= 1024 && ((u32)(pos - i) & 0x3FF) >= (u32)copyLen) {
                if (copyLen <= 18) {
                    const u8 *s = tb + i;
                    u8 *t = tb + pos;
                    s32 k;
                    for (k = 0; k < copyLen; k++) {
                        u8 b = s[k];
                        dst[k] = b;
                        t[k] = b;
                    }
                } else {
                    memcpy(dst, tb + i, (size_t)copyLen);
                    memcpy(tb + pos, dst, (size_t)copyLen);
                }
                dst += copyLen;
                pos = (u16)((pos + copyLen) & 0x3FF);
                size -= (u32)copyLen;
            } else {
                s32 j;
                for (j = 0; j < copyLen; j++) {
                    tb[pos++] = *dst++ = tb[(i + j) & 0x3FF];
                    pos &= 0x3FF;
                }
                size -= (u32)j;
            }
        }
    }
    decode->src = (u8 *)src;
    decode->dst = dst;
    decode->size = size;
}

#ifdef BYTESWAPPING
#define SlideReadUintPtr(p, dest) do { \
    u32 _v; \
    memcpy(&_v, (p), 4); \
    *(dest) = __builtin_bswap32(_v); \
    (p) += 4; \
} while (0)
#else
#define SlideReadUintPtr(p, dest) do { \
    u32 _v; \
    memcpy(&_v, (p), 4); \
    *(dest) = _v; \
    (p) += 4; \
} while (0)
#endif

static inline void DecodeCopyOverlap(u8 *dst, u32 d, u32 len)
{
    if (d == 1) {
        memset(dst, dst[-1], len);
        return;
    }
    if (len <= 8) {
        const u8 *src = dst - d;
        while (len--) {
            *dst++ = *src++;
        }
        return;
    }
    memcpy(dst, dst - d, d);
    {
        u32 copied = d;
        while (copied < len) {
            u32 chunk = len - copied;
            if (chunk > copied) {
                chunk = copied;
            }
            memcpy(dst + copied, dst, chunk);
            copied += chunk;
        }
    }
}

static void HuDecodeSlide(DECODE *decode)
{
    const u8 *in = decode->src;
    u8 *dst = decode->dst;
    u8 *dstPOrig = dst;
    u32 size = decode->size;
    u32 flagLen = 0;
    u32 flag = 0;
    u32 hdrSize;

    SlideReadUintPtr(in, &hdrSize);
    (void)hdrSize;
    while (size) {
        if (flagLen == 0) {
            SlideReadUintPtr(in, &flag);
            flagLen = 32;
        }
        if (flag >> 31) {
            *dst++ = *in++;
            size--;
        } else {
            u32 dist = ((u32)in[0] << 8) | in[1];
            u32 len = (dist >> 12) & 0xF;
            in += 2;
            dist &= 0xFFF;
            if (len == 0) {
                len = (*in++) + 18;
            } else {
                len += 2;
            }
            size -= len;
            if (dist == 0) {
                u8 fill = (dst == dstPOrig) ? 0 : dst[-1];
                memset(dst, fill, len);
                dst += len;
            } else {
                u32 d = dist + 1;
                size_t pos = (size_t)(dst - dstPOrig);
                if (pos < d) {
                    u32 zeroLen = (u32)(d - pos);
                    if (zeroLen > len) {
                        zeroLen = len;
                    }
                    memset(dst, 0, zeroLen);
                    dst += zeroLen;
                    len -= zeroLen;
                }
                if (len) {
                    if (d >= len) {
                        memcpy(dst, dst - d, len);
                    } else {
                        DecodeCopyOverlap(dst, d, len);
                    }
                    dst += len;
                }
            }
        }
        flag <<= 1;
        flagLen--;
    }
    decode->src = (u8 *)in;
    decode->dst = dst;
    decode->size = size;
}

static void HuDecodeFslide(DECODE *decode)
{
    const u8 *in = decode->src;
    u8 *dst = decode->dst;
    u32 size = decode->size;
    u32 flagLen = 0;
    u32 flag = 0;
    u32 hdrSize;

    SlideReadUintPtr(in, &hdrSize);
    (void)hdrSize;
    while (size) {
        if (flagLen == 0) {
            SlideReadUintPtr(in, &flag);
            flagLen = 32;
        }
        if (flag >> 31) {
            *dst++ = *in++;
            size--;
        } else {
            u32 dist = ((u32)in[0] << 8) | in[1];
            u32 len = (dist >> 12) & 0xF;
            in += 2;
            dist &= 0xFFF;
            if (len == 0) {
                len = (*in++) + 18;
            } else {
                len += 2;
            }
            size -= len;
            if (dist == 0) {
                memset(dst, dst[-1], len);
                dst += len;
            } else {
                u32 d = dist + 1;
                if (d >= len) {
                    memcpy(dst, dst - d, len);
                } else {
                    DecodeCopyOverlap(dst, d, len);
                }
                dst += len;
            }
        }
        flag <<= 1;
        flagLen--;
    }
    decode->src = (u8 *)in;
    decode->dst = dst;
    decode->size = size;
}

static void HuDecodeRle(DECODE *decode)
{
    const u8 *src = decode->src;
    u8 *dst = decode->dst;
    u32 rem = decode->size;
    while (rem) {
        s32 size = *src++;
        if (size < 128) {
            u8 fill = *src++;
            memset(dst, fill, (size_t)size);
            dst += size;
        } else {
            size -= 128;
            memcpy(dst, src, (size_t)size);
            src += size;
            dst += size;
        }
        rem -= (u32)size;
    }
    decode->src = (u8 *)src;
    decode->dst = dst;
    decode->size = rem;
}
#else
static void HuDecodeNone(DECODE *decode)
{
    while(decode->size) {
        *decode->dst++ = *decode->src++;
        decode->size--;
    }
}

static void HuDecodeLz(DECODE *decode)
{
    u16 flag, pos;
    s32 i, j, copyLen;
    flag = 0;
    pos = 958;
    
    for(i=0; i<1024; i++) {
        TextBuffer[i] = 0;
    }
    while(decode->size) {
        flag >>= 1;
        if(!(flag & 0x100)) {
            flag = (*decode->src++)|0xFF00;
        }
        if(flag & 0x1) {
            TextBuffer[pos++] = *decode->dst++ = *decode->src++;
            pos = pos & 0x3FF;
            decode->size--;
        } else {
            i = *decode->src++;
            copyLen = *decode->src++;
            i |= ((copyLen & ~0x3F) << 2);
            copyLen = (copyLen & 0x3F)+3;
            for(j=0; j<copyLen; j++) {
                TextBuffer[pos++] = *decode->dst++ = TextBuffer[(i+j) & 0x3FF];
                pos &= 0x3FF;
            }
            decode->size -= j;
        }
    }
}

#define SlideReadUint(decode, dest) \
    (*(dest)) = (*(decode)->src++) << 24; \
    (*(dest)) += (*(decode)->src++) << 16; \
    (*(dest)) += (*(decode)->src++) << 8; \
    (*(dest)) += (*(decode)->src++) << 0
    
static void HuDecodeSlide(DECODE *decode)
{
    u8 *dstPOrig;
    u32 flagLen, flag;
    u32 size;
    SlideReadUint(decode, &size);
    flagLen = 0;
    flag = 0;
    dstPOrig = decode->dst;
    while(decode->size) {
        if(flagLen == 0) {
            SlideReadUint(decode, &flag);
            flagLen = 32;
        }
        if(flag >> 31) {
            *decode->dst++ = (s32)*decode->src++;
            decode->size--;
        } else {
            u8 *src;
            u32 dist, len;
            dist = *decode->src++ << 8;
            dist = dist+(*decode->src++);
            len = (dist >> 12) & 0xF;
            dist &= 0xFFF;
            src = decode->dst-dist;
            (void)dist;
            if(len == 0) {
                len = (*decode->src++)+18;
            } else {
                len += 2;
            }
            decode->size -= len;
            while(len) {
                if(src-1 < dstPOrig) {
                    *decode->dst++ = 0;
                } else {
                    *decode->dst++ = src[-1];
                }
                len--;
                src++;
            }
        }
        
        flag <<= 1;
        flagLen--;
    }
}

static void HuDecodeFslide(DECODE *decode)
{
    u32 flagLen, flag;
    u32 size;
    SlideReadUint(decode, &size);
    flagLen = 0;
    flag = 0;
    while(decode->size) {
        if(flagLen == 0) {
            SlideReadUint(decode, &flag);
            flagLen = 32;
        }
        if(flag >> 31) {
            *decode->dst++ = (s32)*decode->src++;
            decode->size--;
        } else {
            u8 *src;
            u32 dist, len;
            dist = *decode->src++ << 8;
            dist += *decode->src++;
            len = (dist >> 12) & 0xF;
            dist &= 0xFFF;
            src = decode->dst-dist;
            (void)dist;
            if(len == 0) {
                len = (*decode->src++)+18;
            } else {
                len += 2;
            }
            decode->size -= len;
            while(len) {
                *decode->dst++ = src[-1];
                len--;
                src++;
            }
        }
        
        flag <<= 1;
        flagLen--;
    }
}

static void HuDecodeRle(DECODE *decode)
{
    s32 i;
    while(decode->size) {
        s32 size = *decode->src++;
        if(size < 128) {
            s32 fill = *decode->src++;
            for(i=0; i<size; i++) {
                *decode->dst++ = fill;
            }
        } else {
            size -= 128;
            for(i=0; i<size; i++) {
                *decode->dst++ = *decode->src++;
            }
        }
        decode->size -= size;
    }
}
#endif

void HuDecodeData(void *src, void *dst, u32 size, s32 decodeType)
{
    DECODE decode;
    DECODE *decodeP = &decode;
    decodeP->src = src;
    decodeP->dst = dst;
    decodeP->size = size;
    switch(decodeType) {
        case HU_DECODE_TYPE_NONE:
            HuDecodeNone(decodeP);
            break;
            
        case HU_DECODE_TYPE_LZ:
            HuDecodeLz(decodeP);
            break;
            
        case HU_DECODE_TYPE_SLIDE:
            HuDecodeSlide(decodeP);
            break;
            
        case HU_DECODE_TYPE_FSLIDE_ALT:
            HuDecodeFslide(decodeP);
            break;
            
        case HU_DECODE_TYPE_FSLIDE:
            HuDecodeFslide(decodeP);
            break;
            
        case HU_DECODE_TYPE_RLE:
            HuDecodeRle(decodeP);
            break;
            
        case HU_DECODE_TYPE_ZLIB:
            HuDecodeZlib(decodeP);
            break;
            
        default:
            OSReport("decode tyep unknown.(%x)\n", decodeType);
            break;
    }
    DCFlushRange(dst, size);
}

#ifdef TARGET_PC
typedef struct {
    u8 *base;
    size_t used;
    size_t cap;
} ZlibScratch;

static u8 s_zlib_scratch_buf[65536] __attribute__((aligned(8)));

static void *ZlibCalloc(voidpf opaque, uInt items, uInt size)
{
    ZlibScratch *sc = (ZlibScratch *)opaque;
    size_t allocSize = (size_t)items * (size_t)size;
    size_t aligned = (allocSize + 7u) & ~(size_t)7u;
    if (sc && sc->used + aligned <= sc->cap) {
        void *buf = sc->base + sc->used;
        sc->used += aligned;
        memset(buf, 0, allocSize);
        return buf;
    }
    {
        void *buf = HuMemDirectMallocNum(HEAP_MODEL, (s32)allocSize, HU_MEMNUM_OVL);
        if (buf) {
            memset(buf, 0, allocSize);
        }
        return buf;
    }
}

static void ZlibFree(voidpf opaque, voidpf address)
{
    ZlibScratch *sc = (ZlibScratch *)opaque;
    if (!address) {
        return;
    }
    if (sc && (u8 *)address >= sc->base && (u8 *)address < sc->base + sc->cap) {
        return;
    }
    HuMemDirectFree(address);
}
#else
static void *ZlibCalloc(voidpf opaque, uInt items, uInt size)
{
    s32 allocSize = items*size;
    void *buf = HuMemDirectMallocNum(HEAP_MODEL, allocSize, HU_MEMNUM_OVL);
    memset(buf, 0, allocSize);
    return buf;
}

static void ZlibFree(voidpf opaque, voidpf address)
{
    HuMemDirectFree(address);
}
#endif

static int HuDecodeZlib(DECODE *decode)
{
    z_stream stream;
    u32 dummy;
    int result;
    u32 *src = (u32 *)decode->src;
#ifdef TARGET_PC
    ZlibScratch scratch;
    scratch.base = s_zlib_scratch_buf;
    scratch.used = 0;
    scratch.cap = sizeof(s_zlib_scratch_buf);
    stream.opaque = &scratch;
#endif
#ifdef BYTESWAPPING
    {
        u32 in_len;
        memcpy(&in_len, &src[1], sizeof(in_len));
        byteswap_u32(&in_len);
        stream.avail_in = in_len;
    }
#else
    stream.avail_in = src[1];
#endif
    src += 2;
    stream.next_in = (Bytef *)src;
    stream.next_out = decode->dst;
#ifdef TARGET_PC
    // original stores the address of a dummy variable (effectively "unlimited")
    stream.avail_out = (uInt)decode->size;
#else
    stream.avail_out = (uInt)(&dummy);
#endif
    stream.zalloc = ZlibCalloc;
    stream.zfree = ZlibFree;
    result = inflateInit(&stream);
    if(result) {
        return result;
    }
    result = inflate(&stream, Z_FINISH);
    if(result != Z_STREAM_END) {
        inflateEnd(&stream);
        return (result == Z_OK) ? Z_BUF_ERROR : result;
    } else {
        result = inflateEnd(&stream);
        return result;
    }
}
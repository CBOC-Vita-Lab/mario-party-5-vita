/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A fast zero-alloc deflate reader (RFC 1951) with the zlib wrapper (RFC 1950) for GCZ blocks.
 * Uses 9-bit / 6-bit fast Huffman lookup tables, 32-bit bit-buffer refill, and memset/memcpy match copies. */
#include "mp5_dcodec.h"

#include <string.h>

#define MAXBITS 15
#define FB 9 /* fast table bits (literal/length) */
#define DB 6 /* fast table bits (distance) */
#define CB 7 /* fast table bits (code-length) */

typedef struct {
    uint16_t count[MAXBITS + 1];
    uint16_t sym[288];
    uint16_t fast[1 << FB];
} LHuff;

typedef struct {
    uint16_t count[MAXBITS + 1];
    uint16_t sym[32];
    uint16_t fast[1 << DB];
} DHuff;

typedef struct {
    const uint8_t* p;
    size_t n, pos;
    uint32_t bitbuf;
    unsigned bitcnt;
} Bits;

static void refill(Bits* b)
{
    while (b->bitcnt <= 24 && b->pos < b->n) {
        b->bitbuf |= (uint32_t) b->p[b->pos++] << b->bitcnt;
        b->bitcnt += 8;
    }
}

static int getbits(Bits* b, unsigned need, uint32_t* v)
{
    if (need == 0) {
        *v = 0;
        return 0;
    }
    if (b->bitcnt < need) refill(b);
    if (b->bitcnt < need) return -1;
    *v = b->bitbuf & ((1u << need) - 1u);
    b->bitbuf >>= need;
    b->bitcnt -= need;
    return 0;
}

static unsigned rev(unsigned code, unsigned len)
{
    unsigned r = 0;
    while (len--) {
        r = (r << 1) | (code & 1u);
        code >>= 1;
    }
    return r;
}

/* builds canonical decoding tables + fast lookup table from code lengths; returns < 0 if over-subscribed */
static int huff_build(uint16_t* count, uint16_t* sym, uint16_t* fast, unsigned fb, const uint8_t* len, unsigned n)
{
    uint16_t offs[MAXBITS + 1];
    unsigned next_code[MAXBITS + 1];
    unsigned i, code = 0;
    int left = 1;
    memset(count, 0, (MAXBITS + 1) * sizeof(uint16_t));
    for (i = 0; i < n; ++i) count[len[i]]++;
    count[0] = 0;
    for (i = 1; i <= MAXBITS; ++i) {
        left <<= 1;
        left -= count[i];
        if (left < 0) return -1;
    }
    offs[1] = 0;
    for (i = 1; i < MAXBITS; ++i) offs[i + 1] = (uint16_t) (offs[i] + count[i]);
    for (i = 0; i < n; ++i) {
        if (len[i]) sym[offs[len[i]]++] = (uint16_t) i;
    }
    memset(fast, 0, sizeof(uint16_t) << fb);
    for (i = 1; i <= MAXBITS; ++i) {
        code = (code + count[i - 1]) << 1;
        next_code[i] = code;
    }
    for (i = 0; i < n; ++i) {
        unsigned l = len[i];
        if (!l) continue;
        {
            unsigned c = next_code[l]++;
            if (l <= fb) {
                unsigned r = rev(c, l), j;
                for (j = r; j < (1u << fb); j += 1u << l) {
                    fast[j] = (uint16_t) ((i << 4) | l);
                }
            }
        }
    }
    return 0;
}

static int huff_decode(Bits* b, const uint16_t* count, const uint16_t* sym, const uint16_t* fast, unsigned fb)
{
    unsigned code, first, index, l, bits;
    uint32_t e;
    if (b->bitcnt < MAXBITS) refill(b);
    e = fast[b->bitbuf & ((1u << fb) - 1u)];
    if (e) {
        unsigned len = e & 15u;
        if (len > b->bitcnt) return -1;
        b->bitbuf >>= len;
        b->bitcnt -= len;
        return (int) (e >> 4);
    }
    code = first = index = 0;
    bits = b->bitbuf;
    for (l = 1; l <= MAXBITS; ++l) {
        unsigned cnt;
        if (l > b->bitcnt) return -1;
        code |= bits & 1u;
        bits >>= 1;
        cnt = count[l];
        if (code >= first && code - first < cnt) {
            b->bitbuf >>= l;
            b->bitcnt -= l;
            return sym[index + (code - first)];
        }
        index += cnt;
        first += cnt;
        first <<= 1;
        code <<= 1;
    }
    return -1;
}

static const uint16_t k_lbase[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
static const uint8_t k_lext[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
static const uint16_t k_dbase[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
static const uint8_t k_dext[30] = { 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13 };

static int codes(Bits* b, uint8_t* out, size_t cap, size_t* op, const LHuff* lit, const DHuff* dist)
{
    size_t o = *op;
    for (;;) {
        int s = huff_decode(b, lit->count, lit->sym, lit->fast, FB);
        if (s < 0) return -1;
        if (s < 256) {
            if (o >= cap) return -1;
            out[o++] = (uint8_t) s;
        } else if (s == 256) {
            *op = o;
            return 0;
        } else {
            uint32_t ex;
            unsigned len, d;
            int ds;
            s -= 257;
            if (s >= 29) return -1;
            if (getbits(b, k_lext[s], &ex)) return -1;
            len = k_lbase[s] + ex;
            ds = huff_decode(b, dist->count, dist->sym, dist->fast, DB);
            if (ds < 0 || ds >= 30) return -1;
            if (getbits(b, k_dext[ds], &ex)) return -1;
            d = k_dbase[ds] + ex;
            if (d > o || len > cap - o) return -1;
            if (d == 1) {
                memset(out + o, out[o - 1], len);
                o += len;
            } else if (d >= len) {
                memcpy(out + o, out + o - d, len);
                o += len;
            } else {
                uint8_t* dst_m = out + o;
                const uint8_t* src_m = dst_m - d;
                o += len;
                while (len--) {
                    *dst_m++ = *src_m++;
                }
            }
        }
    }
}

long mp5_inflate_zlib(const void* src, size_t src_len, void* dst, size_t dst_cap)
{
    Bits b;
    uint8_t* out = (uint8_t*) dst;
    size_t op = 0;
    const uint8_t* s = (const uint8_t*) src;
    uint32_t last = 0, type, v;
    static const uint8_t k_order[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
    if (!s || (!out && dst_cap) || src_len < 2 || (s[0] & 0x0Fu) != 8u || ((s[0] << 8) | s[1]) % 31 != 0 || (s[1] & 0x20u)) {
        return -1;   /* deflate, no preset dictionary */
    }
    b.p = s; b.n = src_len; b.pos = 2; b.bitbuf = 0; b.bitcnt = 0;
    do {
        if (getbits(&b, 1, &last) || getbits(&b, 2, &type)) return -1;
        if (type == 0) {
            uint32_t len, nlen;
            size_t back = b.bitcnt / 8u;
            b.pos -= back; b.bitbuf = 0; b.bitcnt = 0;
            if (b.n - b.pos < 4) return -1;
            len = (uint32_t) s[b.pos] | ((uint32_t) s[b.pos + 1] << 8);
            nlen = (uint32_t) s[b.pos + 2] | ((uint32_t) s[b.pos + 3] << 8);
            b.pos += 4;
            if ((len ^ 0xFFFFu) != nlen || b.n - b.pos < len || dst_cap - op < len) return -1;
            if (len) memcpy(out + op, s + b.pos, len);
            op += len; b.pos += len;
        } else if (type == 1) {
            LHuff lit;
            DHuff dist;
            uint8_t l[288];
            unsigned i;
            for (i = 0; i < 144; ++i) l[i] = 8;
            for (; i < 256; ++i) l[i] = 9;
            for (; i < 280; ++i) l[i] = 7;
            for (; i < 288; ++i) l[i] = 8;
            if (huff_build(lit.count, lit.sym, lit.fast, FB, l, 288) < 0) return -1;
            for (i = 0; i < 30; ++i) l[i] = 5;
            if (huff_build(dist.count, dist.sym, dist.fast, DB, l, 30) < 0) return -1;
            if (codes(&b, out, dst_cap, &op, &lit, &dist) < 0) return -1;
        } else if (type == 2) {
            LHuff lit;
            DHuff dist;
            uint8_t lens[320];
            uint8_t cl_lens[19];
            uint16_t ccount[MAXBITS + 1], csym[19], cfast[1 << CB];
            uint32_t nlen, ndist, ncode;
            unsigned i;
            if (getbits(&b, 5, &nlen) || getbits(&b, 5, &ndist) || getbits(&b, 4, &ncode)) return -1;
            nlen += 257; ndist += 1; ncode += 4;
            if (nlen > 286 || ndist > 30) return -1;
            memset(cl_lens, 0, sizeof cl_lens);
            for (i = 0; i < ncode; ++i) {
                if (getbits(&b, 3, &v)) return -1;
                cl_lens[k_order[i]] = (uint8_t) v;
            }
            if (huff_build(ccount, csym, cfast, CB, cl_lens, 19) < 0) return -1;
            for (i = 0; i < nlen + ndist;) {
                int sym = huff_decode(&b, ccount, csym, cfast, CB);
                uint32_t rep;
                uint8_t val = 0;
                if (sym < 0) return -1;
                if (sym < 16) {
                    lens[i++] = (uint8_t) sym;
                } else {
                    if (sym == 16) {
                        if (i == 0) return -1;
                        val = lens[i - 1];
                        if (getbits(&b, 2, &rep)) return -1;
                        rep += 3;
                    } else if (sym == 17) {
                        if (getbits(&b, 3, &rep)) return -1;
                        rep += 3;
                    } else {
                        if (getbits(&b, 7, &rep)) return -1;
                        rep += 11;
                    }
                    if (i + rep > nlen + ndist) return -1;
                    memset(lens + i, val, rep);
                    i += rep;
                }
            }
            if (lens[256] == 0) return -1;
            if (huff_build(lit.count, lit.sym, lit.fast, FB, lens, nlen) < 0) return -1;
            if (huff_build(dist.count, dist.sym, dist.fast, DB, lens + nlen, ndist) < 0) return -1;
            if (codes(&b, out, dst_cap, &op, &lit, &dist) < 0) return -1;
        } else {
            return -1;
        }
    } while (!last);
    return (long) op;
}

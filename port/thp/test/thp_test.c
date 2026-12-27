/* MP5 THP host test: decodes every frame (video + audio) of the given .thp files without the game, checks sizes/timing,
 * and optionally dumps frames as PNG / audio as WAV / standardised JPEGs.
 *   thp_test [--png DIR --pngat N,N,..] [--wav DIR] [--jpg DIR] [--raw FILE] [--noaudio] [--novideo] file.thp...
 * Exit status 0 only if every frame of every file decoded.  --raw FILE appends every frame's linear Y, U, V planes (thp_ref.py compares
 * them with ffmpeg's decoder). */
#include "../thp_port.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

static uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }

static double now_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }

/* ---- PNG (stored deflate) ---- */
static uint32_t crc_tab[256];
static uint32_t crc(uint32_t c, const uint8_t *p, size_t n)
{
    size_t i;
    if (!crc_tab[1]) for (i = 0; i < 256; i++) { uint32_t k = i; int j; for (j = 0; j < 8; j++) k = k & 1 ? 0xEDB88320u ^ (k >> 1) : k >> 1; crc_tab[i] = k; }
    c = ~c;
    for (i = 0; i < n; i++) c = crc_tab[(c ^ p[i]) & 255] ^ (c >> 8);
    return ~c;
}
static void put32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void chunk(FILE *f, const char *t, const uint8_t *d, uint32_t n)
{
    uint8_t h[8], c[4]; uint32_t cc;
    put32(h, n); memcpy(h + 4, t, 4); fwrite(h, 1, 8, f); if (n) fwrite(d, 1, n, f);
    cc = crc(0, (const uint8_t *)t, 4); { uint32_t x = ~cc; size_t i; for (i = 0; i < n; i++) x = crc_tab[(x ^ d[i]) & 255] ^ (x >> 8); cc = ~x; }
    put32(c, cc); fwrite(c, 1, 4, f);
}
static void write_png(const char *path, const uint8_t *rgb, int w, int h)
{
    FILE *f = fopen(path, "wb");
    size_t rowb = (size_t)w * 3 + 1, rawn = rowb * h, i, pos = 0;
    uint8_t *raw = malloc(rawn), *z, ihdr[13];
    uint32_t a = 1, b = 0;
    int y;
    if (!f) return;
    for (y = 0; y < h; y++) { raw[y * rowb] = 0; memcpy(raw + y * rowb + 1, rgb + (size_t)y * w * 3, (size_t)w * 3); }
    z = malloc(rawn + rawn / 65535 * 5 + 64);
    z[pos++] = 0x78; z[pos++] = 1;
    for (i = 0; i < rawn; ) {
        size_t n = rawn - i > 65535 ? 65535 : rawn - i;
        z[pos++] = (i + n == rawn); z[pos++] = n & 255; z[pos++] = n >> 8; z[pos++] = ~n & 255; z[pos++] = (~n >> 8) & 255;
        memcpy(z + pos, raw + i, n); pos += n; i += n;
    }
    for (i = 0; i < rawn; i++) { a = (a + raw[i]) % 65521; b = (b + a) % 65521; }
    put32(z + pos, (b << 16) | a); pos += 4;
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    put32(ihdr, w); put32(ihdr + 4, h); ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = ihdr[11] = ihdr[12] = 0;
    chunk(f, "IHDR", ihdr, 13); chunk(f, "IDAT", z, (uint32_t)pos); chunk(f, "IEND", NULL, 0);
    fclose(f); free(raw); free(z);
}

/* undo GX I8 tiling */
static void untile(const uint8_t *t, uint8_t *dst, int w, int h)
{
    int tpr = w / 8, x, y, r;
    for (y = 0; y < h / 4; y++) for (x = 0; x < tpr; x++) for (r = 0; r < 4; r++) memcpy(dst + (size_t)(y * 4 + r) * w + x * 8, t + ((size_t)y * tpr + x) * 32 + r * 8, 8);
}
static uint8_t cl(double v) { return v < 0 ? 0 : v > 255 ? 255 : (uint8_t)(v + 0.5); }

static void dump_png(const char *path, const uint8_t *ty, const uint8_t *tu, const uint8_t *tv, int w, int h)
{
    uint8_t *y = malloc((size_t)w * h), *u = malloc((size_t)w * h / 4), *v = malloc((size_t)w * h / 4), *rgb = malloc((size_t)w * h * 3);
    int i, j;
    untile(ty, y, w, h); untile(tu, u, w / 2, h / 2); untile(tv, v, w / 2, h / 2);
    for (j = 0; j < h; j++) for (i = 0; i < w; i++) {
        double Y = y[j * w + i], U = u[(j / 2) * (w / 2) + i / 2] - 128.0, V = v[(j / 2) * (w / 2) + i / 2] - 128.0;
        uint8_t *o = rgb + ((size_t)j * w + i) * 3;
        o[0] = cl(Y + 1.402 * V); o[1] = cl(Y - 0.344136 * U - 0.714136 * V); o[2] = cl(Y + 1.772 * U);
    }
    write_png(path, rgb, w, h);
    free(y); free(u); free(v); free(rgb);
}

static void wav_header(FILE *f, uint32_t frames)
{
    uint8_t h[44]; uint32_t db = frames * 4;
    memcpy(h, "RIFF", 4); h[4] = (36 + db); h[5] = (36 + db) >> 8; h[6] = (36 + db) >> 16; h[7] = (36 + db) >> 24;
    memcpy(h + 8, "WAVEfmt ", 8); h[16] = 16; h[17] = h[18] = h[19] = 0; h[20] = 1; h[21] = 0; h[22] = 2; h[23] = 0;
    h[24] = 32000 & 255; h[25] = 32000 >> 8; h[26] = h[27] = 0; { uint32_t br = 128000; h[28] = br; h[29] = br >> 8; h[30] = br >> 16; h[31] = br >> 24; }
    h[32] = 4; h[33] = 0; h[34] = 16; h[35] = 0; memcpy(h + 36, "data", 4); h[40] = db; h[41] = db >> 8; h[42] = db >> 16; h[43] = db >> 24;
    fwrite(h, 1, 44, f);
}

int main(int argc, char **argv)
{
    const char *pngdir = NULL, *wavdir = NULL, *jpgdir = NULL;
    FILE *rawf = NULL;
    int pngat[32], npng = 0, novideo = 0, noaudio = 0, fails = 0, a;
    for (a = 1; a < argc; a++) {
        if (!strcmp(argv[a], "--png")) pngdir = argv[++a];
        else if (!strcmp(argv[a], "--wav")) wavdir = argv[++a];
        else if (!strcmp(argv[a], "--jpg")) jpgdir = argv[++a];
        else if (!strcmp(argv[a], "--raw")) rawf = fopen(argv[++a], "wb");
        else if (!strcmp(argv[a], "--pngat")) { char *s = argv[++a]; while (*s && npng < 32) { pngat[npng++] = atoi(s); while (*s && *s != ',') s++; if (*s) s++; } }
        else if (!strcmp(argv[a], "--novideo")) novideo = 1;
        else if (!strcmp(argv[a], "--noaudio")) noaudio = 1;
        else break;
    }
    for (; a < argc; a++) {
        FILE *f = fopen(argv[a], "rb");
        uint8_t hd[0x40], *buf, *ty, *tu, *tv;
        uint32_t bufsize, maxsamp, nframes, firstsize, movieoff, w, h, off, size, fr, comp0, ncomp;
        float rate; int hasaudio = 0, i, bad = 0;
        double t0, vms = 0, vmax = 0, ams = 0; uint64_t asamples = 0; int16_t *pcm; FILE *wf = NULL; char path[600];
        const char *base = strrchr(argv[a], '/'); base = base ? base + 1 : argv[a];
        if (!f) { printf("%s: cannot open\n", argv[a]); fails++; continue; }
        if (fread(hd, 1, 0x40, f) != 0x40 || memcmp(hd, "THP", 4)) { printf("%s: not a THP\n", base); fails++; fclose(f); continue; }
        bufsize = be32(hd + 8); maxsamp = be32(hd + 12); { uint32_t r = be32(hd + 16); memcpy(&rate, &r, 4); }
        nframes = be32(hd + 20); firstsize = be32(hd + 24); comp0 = be32(hd + 32); movieoff = be32(hd + 40);
        fseek(f, comp0, SEEK_SET); { uint8_t c[0x40]; if (fread(c, 1, 0x40, f) != 0x40) { fails++; fclose(f); continue; } ncomp = be32(c);
          for (i = 0; i < (int)ncomp; i++) if (c[4 + i] == 1) hasaudio = 1;
          w = be32(c + 20); h = be32(c + 24); }
        /* components: type list at +4; video info follows the 0x14 byte list */
        ty = calloc(1, (size_t)w * h + 64); tu = calloc(1, (size_t)w * h / 4 + 64); tv = calloc(1, (size_t)w * h / 4 + 64);
        buf = malloc(bufsize + 64); pcm = malloc((size_t)(maxsamp + 64) * 4);
        if (wavdir && hasaudio && !noaudio) { snprintf(path, sizeof path, "%s/%s.wav", wavdir, base); wf = fopen(path, "wb"); if (wf) wav_header(wf, 0); }
        off = movieoff; size = firstsize;
        t0 = now_ms();
        for (fr = 0; fr < nframes; fr++) {
            uint32_t sz[2] = {0, 0}, nsz, k, voff = 0, aoff;
            fseek(f, off, SEEK_SET);
            if (size > bufsize || fread(buf, 1, size, f) != size) { printf("%s: frame %u: read/size error (%u > %u)\n", base, fr, size, bufsize); bad++; break; }
            nsz = be32(buf);
            for (k = 0; k < ncomp; k++) sz[k] = be32(buf + 8 + 4 * k);
            voff = 8 + 4 * ncomp; aoff = voff + sz[0];
            if (!novideo) {
                double s = now_ms(); int e;
                e = thp_video_decode(buf + voff, sz[0], ty, tu, tv, NULL);
                s = now_ms() - s; vms += s; if (s > vmax) vmax = s;
                if (e) { printf("%s: frame %u: video decode error %d\n", base, fr, e); bad++; }
                if (jpgdir && (fr < 2)) { uint8_t *o = malloc(sz[0] * 2 + 128); size_t n = thp_jpeg_to_standard(buf + voff, sz[0], o, sz[0] * 2 + 128); FILE *jf; snprintf(path, sizeof path, "%s/%s.%u.jpg", jpgdir, base, fr); jf = fopen(path, "wb"); if (jf) { fwrite(o, 1, n, jf); fclose(jf); } free(o); }
                if (pngdir) for (i = 0; i < npng; i++) if ((uint32_t)pngat[i] == fr) { snprintf(path, sizeof path, "%s/%s.%u.png", pngdir, base, fr); dump_png(path, ty, tu, tv, w, h); }
            }
            if (hasaudio && !noaudio) {
                double s = now_ms(); uint32_t n = thp_audio_decode(pcm, buf + aoff);
                ams += now_ms() - s;
                if (n > maxsamp) { printf("%s: frame %u: audio samples %u > max %u\n", base, fr, n, maxsamp); bad++; }
                asamples += n;
                if (wf) { /* little endian S16 */ fwrite(pcm, 4, n, wf); }
            }
            off += size; size = nsz;
        }
        if (wf) { long len = ftell(wf); fseek(wf, 0, SEEK_SET); wav_header(wf, (uint32_t)((len - 44) / 4)); fclose(wf); }
        printf("%-14s %ux%u %.2ffps %u frames: video %.2f ms/frame (max %.1f), audio %.2f s (%s) vs video %.2f s%s%s\n", base, w, h, rate, nframes,
               vms / nframes, vmax, (double)asamples / 32000.0, hasaudio ? "32 kHz" : "none", nframes / rate, bad ? "  ** ERRORS **" : "", "");
        (void)t0;
        fails += bad;
        free(buf); free(ty); free(tu); free(tv); free(pcm); fclose(f);
    }
    return fails ? 1 : 0;
}

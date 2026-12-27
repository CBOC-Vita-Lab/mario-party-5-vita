/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vita_disc_convert.h"
#include "vita_log.h"
#include "vita_safe_replace.h"
#include "disc/mp5_dconv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/appmgr.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>

typedef struct { SceUID src; } SrcFile;
static int src_read(void* ctx, void* out, size_t n, uint64_t off)
{
    unsigned char* o = (unsigned char*) out;
    while (n) {
        const size_t chunk = n > (1u << 20) ? (1u << 20) : n;
        const int r = sceIoPread(((SrcFile*) ctx)->src, o, chunk, (SceOff) off);
        if (r < 0) return MP5_DIMG_IOERR;
        if (r == 0) return MP5_DIMG_EOF;
        o += r; off += (uint64_t) r; n -= (size_t) r;
    }
    return 0;
}

static Mp5DImg* open_image(const char* path, SrcFile* sf)
{
    SceIoStat st;
    Mp5DImgIO io;
    Mp5DImg* img = NULL;
    char why[160];
    memset(&st, 0, sizeof st);
    sf->src = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (sf->src < 0) return NULL;
    if (sceIoGetstat(path, &st) < 0 || st.st_size <= 0) { sceIoClose(sf->src); return NULL; }   /* (the handle was leaked here) */
    io.ctx = sf; io.read = src_read;
    if (mp5_dimg_open(&img, &io, (uint64_t) st.st_size, 4u << 20, NULL, why, sizeof why) != MP5_DIMG_OK) { sceIoClose(sf->src); return NULL; }
    return img;
}

int mp5_disc_convert_recommended(const char* path)
{
    SrcFile sf;
    Mp5DImg* img = open_image(path, &sf);
    int r;
    if (!img) return 0;
    r = mp5_dconv_recommended(img);
    mp5_dimg_close(img);
    sceIoClose(sf.src);
    return r;
}

typedef struct {
    char tmp[300], fin[300], dev[16];
    SceUID out;
    int (*progress)(uint64_t, uint64_t, void*);
    void* user;
} Out;

static uint64_t o_free(void* c)
{
    uint64_t mx = 0, fr = 0;
    return sceAppMgrGetDevInfo(((Out*) c)->dev, &mx, &fr) >= 0 ? fr : UINT64_MAX;
}
static int o_open(void* c, uint64_t* have, void** h)
{
    Out* o = (Out*) c;
    SceIoStat st;
    memset(&st, 0, sizeof st);
    *have = sceIoGetstat(o->tmp, &st) >= 0 && st.st_size > 0 ? (uint64_t) st.st_size : 0u;
    o->out = sceIoOpen(o->tmp, SCE_O_WRONLY | SCE_O_CREAT, 0666);
    if (o->out < 0) return -1;
    *h = o;
    return 0;
}
static int o_reset(void* c, void** h)
{
    Out* o = (Out*) c;
    if (o->out >= 0) { sceIoClose(o->out); o->out = -1; }
    o->out = sceIoOpen(o->tmp, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (o->out < 0) return -1;
    *h = o;
    return 0;
}
static int o_write(void* c, void* h, const void* d, size_t n, uint64_t off)
{
    const unsigned char* p = (const unsigned char*) d;
    (void) h;
    while (n) {
        const int w = sceIoPwrite(((Out*) c)->out, p, n > (1u << 20) ? (1u << 20) : n, (SceOff) off);
        if (w <= 0) return -1;
        p += w; off += (uint64_t) w; n -= (size_t) w;
    }
    return 0;
}
static int o_finish(void* c, void* h)
{
    Out* o = (Out*) c;
    (void) h;
    if (o->out >= 0) {
        const int cr = sceIoClose(o->out);
        o->out = -1;
        if (cr < 0) return -1;
    }
    return sceIoRename(o->tmp, o->fin) < 0 ? -1 : 0;
}
static void o_keep(void* c, void* h) { Out* o = (Out*) c; (void) h; if (o->out >= 0) { sceIoClose(o->out); o->out = -1; } }
static int o_progress(void* c, uint64_t done, uint64_t total) { Out* o = (Out*) c; return o->progress ? o->progress(done, total, o->user) : 0; }

/* The names a conversion of `path` uses: "<stem>.iso" (or "<stem> (converted).iso" when that exists) and its .tmp (the source's size and its time stamp are in the .tmp's name: a .tmp of
 * another file, or of an earlier copy of the same file that was copied again, is never continued). */
static void plan_names(const char* path, Out* o, SceOff* srcsize)
{
    SceIoStat st;
    char stem[300];
    const char* colon;
    char* dot;
    unsigned mt;
    snprintf(stem, sizeof stem, "%s", path);
    dot = strrchr(stem, '.');
    if (dot && !strchr(dot, '/')) *dot = 0;
    { char* n2 = strstr(stem, ".nkit"); if (n2 && !strchr(n2, '/') && !n2[5]) *n2 = 0; }
    colon = strchr(path, ':');
    snprintf(o->dev, sizeof o->dev, "%.*s", colon ? (int) (colon - path + 1) : 4, path);
    memset(&st, 0, sizeof st);
    *srcsize = sceIoGetstat(path, &st) >= 0 ? st.st_size : 0;
    mt = (unsigned) st.st_mtime.second + 60u * ((unsigned) st.st_mtime.minute + 60u * ((unsigned) st.st_mtime.hour + 24u * ((unsigned) st.st_mtime.day + 32u * ((unsigned) st.st_mtime.month + 13u * (unsigned) st.st_mtime.year))));
    snprintf(o->fin, sizeof o->fin, "%s.iso", stem);
    memset(&st, 0, sizeof st);
    if (mp5_safe_there(o->fin) != 0) snprintf(o->fin, sizeof o->fin, "%s (converted).iso", stem);
    snprintf(o->tmp, sizeof o->tmp, "%s.%llx-%x.tmp", o->fin, (unsigned long long) *srcsize, mt);
}

int mp5_disc_convert_probe(const char* path, Mp5DiscConvProbe* out)
{
    SrcFile sf;
    Mp5DImg* img = open_image(path, &sf);
    Out o;
    SceOff srcsize;
    SceIoStat st;
    uint64_t mx = 0, fr = 0;
    memset(out, 0, sizeof *out);
    if (!img) return -1;
    memset(&o, 0, sizeof o);
    plan_names(path, &o, &srcsize);
    out->fmt = (int) mp5_dimg_format(img);
    out->method = (int) mp5_dimg_method(img);
    out->slow = mp5_dconv_recommended(img);
    out->disc_size = mp5_dimg_disc_size(img);
    out->file_size = (uint64_t) srcsize;
    memset(&st, 0, sizeof st);
    out->partial_bytes = sceIoGetstat(o.tmp, &st) >= 0 && st.st_size > 0 ? (uint64_t) st.st_size : 0u;
    out->free_bytes = sceAppMgrGetDevInfo(o.dev, &mx, &fr) >= 0 ? fr : UINT64_MAX;
    snprintf(out->out_path, sizeof out->out_path, "%s", o.fin);
    mp5_dimg_close(img);
    sceIoClose(sf.src);
    return 0;
}

int mp5_disc_convert_discard_partial(const char* path)
{
    Out o;
    SceOff srcsize;
    memset(&o, 0, sizeof o);
    plan_names(path, &o, &srcsize);
    return sceIoRemove(o.tmp) >= 0 ? 0 : -1;
}

int mp5_disc_convert(const char* path, int (*progress)(uint64_t, uint64_t, void*), void* user, char* out_path, unsigned cap, uint64_t* need_bytes)
{
    SrcFile sf;
    Mp5DImg* img = open_image(path, &sf);
    Out o;
    Mp5DConvOps ops;
    SceOff srcsize;
    int r;
    if (!img) return MP5_CONV_ARGS;
    memset(&o, 0, sizeof o);
    o.out = -1;
    o.progress = progress; o.user = user;
    plan_names(path, &o, &srcsize);
    if (out_path && cap) snprintf(out_path, cap, "%s", o.fin);
    memset(&ops, 0, sizeof ops);
    ops.ctx = &o; ops.free_bytes = o_free; ops.open_tmp = o_open; ops.write = o_write; ops.finish = o_finish; ops.close_keep = o_keep; ops.progress = o_progress; ops.reset_tmp = o_reset;
    melee_vita_log_boot("[convert] %s -> %s", path, o.fin);
    r = (int) mp5_dconv_run(img, &ops, need_bytes);
    melee_vita_log_boot("[convert] result %d", r);
    mp5_dimg_close(img);
    sceIoClose(sf.src);
    return r;
}

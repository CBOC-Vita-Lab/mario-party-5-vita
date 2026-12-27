/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vita_disc_find.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"
#include "disc/mp5_dimg.h"
#include "vita_fst_check.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>

typedef struct { SceUID fd; } VFile;

static int v_read(void* ctx, void* out, size_t n, uint64_t off)
{
    unsigned char* o = (unsigned char*) out;
    VFile* f = (VFile*) ctx;
    while (n) {
        const size_t chunk = n > (1u << 20) ? (1u << 20) : n;
        const int r = sceIoPread(f->fd, o, chunk, (SceOff) off);
        if (r < 0) return MP5_DIMG_IOERR;
        if (r == 0) return MP5_DIMG_EOF;
        o += r; off += (uint64_t) r; n -= (size_t) r;
    }
    return 0;
}

static int v_list(void* ctx, const char* dir, Mp5DFindEmit emit, void* ec)
{
    SceUID d = sceIoDopen(dir);
    SceIoDirent e;
    (void) ctx;
    if (d < 0) return -1;
    memset(&e, 0, sizeof e);
    while (sceIoDread(d, &e) > 0) {
        emit(ec, e.d_name, SCE_S_ISDIR(e.d_stat.st_mode) ? 1 : 0, e.d_stat.st_size > 0 ? (uint64_t) e.d_stat.st_size : 0u);
        memset(&e, 0, sizeof e);
    }
    sceIoDclose(d);
    return 0;
}

static int v_open(void* ctx, const char* path, Mp5DImgIO* io, uint64_t* size, void** handle)
{
    SceIoStat st;
    VFile* f;
    SceUID fd;
    (void) ctx;
    fd = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (fd < 0) return -1;
    memset(&st, 0, sizeof st);
    if (sceIoGetstat(path, &st) < 0 || st.st_size <= 0) { sceIoClose(fd); return -1; }
    f = (VFile*) malloc(sizeof *f);
    if (!f) { sceIoClose(fd); return -1; }
    f->fd = fd;
    io->ctx = f; io->read = v_read;
    *size = (uint64_t) st.st_size;
    *handle = f;
    return 0;
}

static void v_close(void* ctx, void* handle)
{
    VFile* f = (VFile*) handle;
    (void) ctx;
    if (!f) return;
    sceIoClose(f->fd);
    free(f);
}

static Mp5DFound s_found;
static int s_have;

const Mp5DFound* mp5_disc_find(void)
{
    static const char* const k_dirs[] = { MELEE_HD_ROOT, "ux0:data", "ux0:download", "uma0:data/mp5", "imc0:data/mp5" };
    static const unsigned char k_deep[] = { 1, 0, 1, 1, 1 };
    const Mp5DFindOps ops = { NULL, v_list, v_open, v_close };
    const char* ex = melee_cfg_get("disc_iso");
    if (s_have) return &s_found;
    if (!ex || !ex[0]) { ex = melee_cfg_get("disc_root"); if (ex && !mp5_dfind_has_disc_ext(ex)) ex = NULL; }   /* disc_root= may name a folder: that is the extracted-disc path */
    mp5_dfind(&ops, ex, k_dirs, k_deep, sizeof k_dirs / sizeof k_dirs[0], &s_found);
    s_have = 1;
    if (s_found.res == MP5_FIND_OK)
        melee_vita_log_boot("[disc] found %s: %s, game ID %s, %llu MiB on the card (%u disc files looked at)", s_found.path, mp5_dimg_format_name(s_found.fmt), s_found.game_id,
                            (unsigned long long) (s_found.file_size >> 20), s_found.files_seen);
    else
        melee_vita_log_err("[disc] no usable disc dump (result %d, %u disc files looked at): %s%s%s", (int) s_found.res, s_found.files_seen, s_found.detail, s_found.game_id[0] ? ", ID " : "", s_found.game_id);
    return &s_found;
}

void mp5_disc_find_forget(void) { s_have = 0; }

/* One file of the root folder of a dump (the banner, opening.bnr) for the start-up screens, read through the same image layer the game uses.  0 = ok. */
int mp5_disc_find_read_root_file(const char* path, const char* name, unsigned char* buf, unsigned cap, unsigned* got)
{
    Mp5DImgIO io;
    uint64_t size = 0;
    void* h = NULL;
    Mp5DImg* img = NULL;
    unsigned char hdr[0x440], *fst = NULL;
    int rc = -1;
    if (v_open(NULL, path, &io, &size, &h) < 0) return -1;
    if (mp5_dimg_open(&img, &io, size, 1u << 20, NULL, NULL, 0) != MP5_DIMG_OK) goto done;
    if (mp5_dimg_read(img, hdr, sizeof hdr, 0) < 0) goto done;
    {
        const uint32_t fst_off = ((uint32_t) hdr[0x424] << 24) | ((uint32_t) hdr[0x425] << 16) | ((uint32_t) hdr[0x426] << 8) | hdr[0x427];
        const uint32_t fst_sz = ((uint32_t) hdr[0x428] << 24) | ((uint32_t) hdr[0x429] << 16) | ((uint32_t) hdr[0x42A] << 8) | hdr[0x42B];
        uint32_t count, i;
        const unsigned char* names;
        if (fst_sz < 12 || fst_sz > (4u << 20)) goto done;
        fst = (unsigned char*) malloc(fst_sz);
        if (!fst || mp5_dimg_read(img, fst, fst_sz, fst_off) < 0) goto done;
        if (mp5_fst_validate(fst, fst_sz, mp5_dimg_disc_size(img), NULL, 0) < 0) goto done;   /* the same structural check the finder and the game make: names end inside the table, counts fit */
        count = ((uint32_t) fst[8] << 24) | ((uint32_t) fst[9] << 16) | ((uint32_t) fst[10] << 8) | fst[11];
        names = fst + 12u * count;
        for (i = 1; i < count && 12u * i + 12u <= fst_sz; ++i) {
            const unsigned char* e = fst + 12u * i;
            const uint32_t noff = (((uint32_t) e[1] << 16) | ((uint32_t) e[2] << 8) | e[3]);
            if (e[0] == 0 && 12u * count + noff < fst_sz && strcmp((const char*) names + noff, name) == 0) {
                const uint32_t foff = ((uint32_t) e[4] << 24) | ((uint32_t) e[5] << 16) | ((uint32_t) e[6] << 8) | e[7];
                const uint32_t fsz = ((uint32_t) e[8] << 24) | ((uint32_t) e[9] << 16) | ((uint32_t) e[10] << 8) | e[11];
                if (fsz <= cap && mp5_dimg_read(img, buf, fsz, foff) == 0) { *got = fsz; rc = 0; }
                break;
            }
        }
    }
done:
    free(fst);
    mp5_dimg_close(img);
    v_close(NULL, h);
    return rc;
}

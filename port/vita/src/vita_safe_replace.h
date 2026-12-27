/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Crash-safe .bak file replacement & recovery for Vita (sceIo) and POSIX host builds (adapted from vgx/include/port/safe_replace.h).
 *
 * On Vita, newlib rename() does remove(dst) + sceIoRename() and sceIoRename() refuses to overwrite an existing destination.
 * Removing the target before renaming .tmp onto it leaves a power-loss / card-glitch window where neither file exists.
 * Instead:
 *   1. Write complete contents to <path>.tmp, flush/fsync (ignoring EINVAL/ENOSYS/ENOTSUP on Vita fs drivers), and close.
 *      Any write/sync/close error removes only .tmp; the existing <path> is untouched.
 *   2. If <path> exists (or always on Vita): move <path> -> <path>.bak (removing any older .bak first).
 *   3. Rename <path>.tmp -> <path>. If that fails, restore <path>.bak -> <path>; never delete .tmp while <path> is missing.
 *   4. On load, mp5_safe_recover_file(<path>) restores a missing <path>: from <path>.tmp when that is the complete newer copy, else from
 *      <path>.bak (the last committed version).  <path> is only ever missing between steps 2 and 3, and step 1 finished and synced .tmp
 *      before step 2 began, so a .tmp beside a .bak is the newer complete file; it is still checked (the caller's validator, or without
 *      one: non-empty and the same size as .bak, which holds for every fixed-size file of the port) before it is preferred. */
#ifndef MP5_VITA_SAFE_REPLACE_H
#define MP5_VITA_SAFE_REPLACE_H

#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
static inline void mp5_safe_set_errno(int sce_rc)
{
    if ((uint32_t) sce_rc == 0x8001001Cu) errno = ENOSPC;
    else if ((uint32_t) sce_rc == 0x8001001Eu) errno = EROFS;
    else if (sce_rc < 0 && errno == 0) errno = EIO;
}
#else
#include <sys/stat.h>
#include <unistd.h>
#endif


/* Test-only kill points (host test builds; compiled out when MP5_SAFE_TEST_CUTS is not defined, and the env read is a constant NULL in a release build):
 * MP5_TEST_CARD_CUT=<n> aborts the process at point n of the MP5_TEST_CARD_CUT_SAVE-th (default 1st) replace:
 *   1 = .tmp complete and synced, nothing replaced yet   2 = same, about to move the old file aside   3 = old file moved to .bak, main missing
 *   4 = main replaced, nothing cleaned up. */
#ifdef MP5_SAFE_TEST_CUTS
#include <stdlib.h>
#include "../../include/port/test_env.h"
static inline void mp5_safe_cut(int pt)
{
    static int saves, armed = -1;
    const char* e;
    if (pt == 1) saves++;
    if (armed < 0) { e = MP5_TEST_ENV("MP5_TEST_CARD_CUT"); armed = e ? atoi(e) : 0; }
    if (armed == pt) {
        const char* n = MP5_TEST_ENV("MP5_TEST_CARD_CUT_SAVE");
        if (saves >= (n ? atoi(n) : 1)) { fprintf(stderr, "card: TEST CUT at point %d\n", pt); fflush(stderr); abort(); }
    }
}
#else
#define mp5_safe_cut(pt) ((void) 0)
#endif

static inline int mp5_safe_exists(const char* path)
{
#ifdef __vita__
    SceIoStat st;
    return path != NULL && sceIoGetstat(path, &st) >= 0;
#else
    struct stat st;
    return path != NULL && stat(path, &st) == 0;
#endif
}

/* Is the file there?  1 = yes, 0 = no (the card says so), -1 = the card does not answer: never to be taken for "no", what is written then replaces a good file. */
static inline int mp5_safe_there(const char* path)
{
#ifdef __vita__
    SceIoStat st;
    int rc;
    if (path == NULL) return 0;
    rc = sceIoGetstat(path, &st);
    if (rc >= 0) return 1;
    return rc == (int) 0x80010002 || rc == (int) 0x80010014 ? 0 : -1;   /* ENOENT, ENOTDIR */
#else
    struct stat st;
    if (path == NULL) return 0;
    if (stat(path, &st) == 0) return 1;
    return errno == ENOENT || errno == ENOTDIR ? 0 : -1;
#endif
}

/* Size of a regular file in bytes, or -1 when it does not exist. */
static inline long long mp5_safe_file_size(const char* path)
{
#ifdef __vita__
    SceIoStat st;
    if (path == NULL || sceIoGetstat(path, &st) < 0) return -1;
    return (long long) st.st_size;
#else
    struct stat st;
    if (path == NULL || stat(path, &st) != 0) return -1;
    return (long long) st.st_size;
#endif
}

static inline void mp5_safe_remove_file(const char* path)
{
    if (path == NULL) return;
#ifdef __vita__
    (void) sceIoRemove(path);
#else
    (void) remove(path);
#endif
}

static inline void mp5_safe_remove_sidecars(const char* path)
{
    char side[640];
    if (path == NULL) return;
    if (snprintf(side, sizeof(side), "%s.bak", path) < (int) sizeof(side))
        mp5_safe_remove_file(side);
    if (snprintf(side, sizeof(side), "%s.tmp", path) < (int) sizeof(side))
        mp5_safe_remove_file(side);
}

/* Replaces `path` with the already-complete, synced file `tmp`, preserving the old `path` in `<path>.bak` on Vita (and fallback on POSIX).
 * Returns 1 on success, 0 on failure (leaving `path` or `<path>.bak` intact). */
static inline int mp5_safe_replace_tmp(const char* tmp, const char* path)
{
    char bak[640];
    int had;
    if (tmp == NULL || path == NULL) return 0;
    if (snprintf(bak, sizeof(bak), "%s.bak", path) >= (int) sizeof(bak)) return 0;
    had = mp5_safe_there(path);
    if (had < 0) { errno = EIO; return 0; }   /* the new file stays in .tmp, the old one is not touched */
#ifdef __vita__
    if (had) {
        int rr;
        (void) sceIoRemove(bak);
        rr = sceIoRename(path, bak);
        if (rr < 0) {
            if (mp5_safe_exists(path)) (void) sceIoRemove(tmp);
            mp5_safe_set_errno(rr);
            return 0;
        }
    }
    {
        int rr = sceIoRename(tmp, path);
        if (rr < 0) {
            if (had && mp5_safe_there(path) == 0) (void) sceIoRename(bak, path);
            if (mp5_safe_exists(path)) (void) sceIoRemove(tmp);
            mp5_safe_set_errno(rr);
            return 0;
        }
    }
    return 1;
#else
    /* Host: the same sequence as the Vita (so the host tests exercise it), because a plain rename(tmp, path) would leave no .bak. */
    mp5_safe_cut(2);
    if (had) {
        (void) remove(bak);
        if (rename(path, bak) != 0) {
            if (mp5_safe_exists(path)) (void) remove(tmp);
            return 0;
        }
    }
    mp5_safe_cut(3);
    if (rename(tmp, path) != 0) {
        if (had && mp5_safe_there(path) == 0) (void) rename(bak, path);
        if (mp5_safe_exists(path)) (void) remove(tmp);
        return 0;
    }
    mp5_safe_cut(4);
    return 1;
#endif
}

/* Writes `data[0..len)` to `<path>.tmp`, syncs to storage, and .bak-safely replaces `path`. Returns 1 on success, 0 on failure. */
static inline int mp5_safe_write_file(const char* path, const void* data, size_t len)
{
    char tmp[640];
    int ok = 1;
    if (path == NULL || (len > 0u && data == NULL)) return 0;
    if (snprintf(tmp, sizeof(tmp), "%s.tmp", path) >= (int) sizeof(tmp)) return 0;
#ifdef __vita__
    {
        const SceUID fd = sceIoOpen(tmp, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
        size_t put = 0u;
        int sce_err = 0;
        if (fd < 0) {
            mp5_safe_set_errno((int) fd);
            return 0;
        }
        while (ok && put < len) {
            const size_t chunk = (len - put) > (1u << 20) ? (1u << 20) : (len - put);
            const int r = sceIoWrite(fd, (const uint8_t*) data + put, (SceSize) chunk);
            if (r <= 0) { ok = 0; sce_err = r < 0 ? r : (int) 0x8001001Cu; }
            else put += (size_t) r;
        }
        if (ok) {
            const int sr = sceIoSyncByFd(fd, 0);
            /* Some Vita card drivers answer EINVAL / ENOSYS / ENOTSUP to sceIoSyncByFd; only real I/O errors fail the save. */
            if (sr < 0 && sr != (int) 0x80010016 && sr != (int) 0x80010058 && sr != (int) 0x80010086) {
                ok = 0;
                sce_err = sr;
            }
        }
        {
            const int cr = sceIoClose(fd);
            if (cr < 0) {
                ok = 0;
                if (sce_err == 0) sce_err = cr;
            }
        }
        if (!ok) {
            mp5_safe_remove_file(tmp);
            mp5_safe_set_errno(sce_err);
            return 0;
        }
    }
#else
    {
        FILE* f = fopen(tmp, "wb");
        if (f == NULL) return 0;
        if (len > 0u && fwrite(data, 1u, len, f) != len) ok = 0;
        if (ok && fflush(f) != 0) ok = 0;
        if (ok && fsync(fileno(f)) != 0) {
            const int err = errno;
            if (err != EINVAL && err != ENOSYS && err != ENOTSUP) ok = 0;
        }
        if (fclose(f) != 0) ok = 0;
    }
    if (!ok) {
        mp5_safe_remove_file(tmp);
        return 0;
    }
#endif
    mp5_safe_cut(1);
    return mp5_safe_replace_tmp(tmp, path);
}

static inline int mp5_safe_rename(const char* from, const char* to)
{
#ifdef __vita__
    int r = sceIoRename(from, to);
    if (r < 0) { mp5_safe_set_errno(r); return 0; }
    return 1;
#else
    return rename(from, to) == 0;
#endif
}

/* A caller's check that a candidate file (`.tmp` or `.bak`) holds a complete, valid copy: 1 = usable. */
typedef int (*mp5_safe_valid_fn)(const char* candidate, void* ctx);

/* Recovers `path` if it is missing on load.  Order: a complete `.tmp` (newer: see 4. above), then `.bak`, then (no .bak at all) any `.tmp`
 * the validator accepts.  `valid` may be NULL: then a .tmp counts as complete when it is non-empty and, if a .bak exists, the same size as it.
 * Returns 1 if recovered from .bak, 2 if recovered from .tmp, 0 if `path` already existed or nothing usable was found. */
static inline int mp5_safe_recover_file_ex(const char* path, mp5_safe_valid_fn valid, void* ctx)
{
    char tmp[640], bak[640];
    long long tmp_size, bak_size;
    if (path == NULL || mp5_safe_there(path) != 0) return 0;
    if (snprintf(tmp, sizeof(tmp), "%s.tmp", path) >= (int) sizeof(tmp) || snprintf(bak, sizeof(bak), "%s.bak", path) >= (int) sizeof(bak)) return 0;
    if (mp5_safe_there(tmp) < 0 || mp5_safe_there(bak) < 0) return 0;   /* cannot tell which one is the newest */
    tmp_size = mp5_safe_file_size(tmp);
    bak_size = mp5_safe_file_size(bak);
    if (tmp_size > 0) {
        const int complete = valid != NULL ? valid(tmp, ctx) : (bak_size < 0 || tmp_size == bak_size);
        if (complete && mp5_safe_rename(tmp, path)) return 2;
    }
    if (bak_size >= 0 && (valid == NULL || valid(bak, ctx)) && mp5_safe_rename(bak, path)) return 1;
    if (bak_size < 0 && tmp_size >= 0 && (valid == NULL || valid(tmp, ctx)) && mp5_safe_rename(tmp, path)) return 2;
    return 0;
}

static inline int mp5_safe_recover_file(const char* path)
{
    return mp5_safe_recover_file_ex(path, NULL, NULL);
}

#endif /* MP5_VITA_SAFE_REPLACE_H */

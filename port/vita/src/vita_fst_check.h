/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Structural check of a GameCube disc's file system table (FST), header-only and free of Vita calls so firstrun.c, vita_disc_iso.c and the host test share it.
 * An FST is 12-byte entries (root first) followed by the name pool.  entry: byte 0 = 1 for a directory; bytes 1-3 = name offset in the pool;
 * file: u32 disc offset, u32 length; directory: u32 parent index, u32 index after its last descendant (root: the entry count).
 * Refused (the caller shows the "not a Mario Party 5 disc image" screen): entry count that does not fit the table, a name offset past the pool or a name
 * without its end mark, a name longer than MP5_FST_MAX_NAME, nesting deeper than MP5_FST_MAX_DEPTH, a path longer than MP5_FST_MAX_PATH, a directory
 * whose parent or end index does not agree with the nesting, a file that reaches past the end of the image. */
#ifndef MP5_VITA_FST_CHECK_H
#define MP5_VITA_FST_CHECK_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MP5_FST_MAX_DEPTH 16u      /* directories below the root (the game's deepest is 2) */
#define MP5_FST_MAX_NAME 127u      /* one path component */
#define MP5_FST_MAX_PATH 255u      /* the whole path ("a/b/c") */
#define MP5_FST_MAX_BYTES (8u << 20)

static inline uint32_t mp5_fst_be32(const unsigned char* p) { return (uint32_t) p[0] << 24 | (uint32_t) p[1] << 16 | (uint32_t) p[2] << 8 | p[3]; }

/* 0 = fine; else -1 with a short reason in why (may be NULL).  image_size 0 = unknown (the file-extent check is skipped). */
static inline int mp5_fst_validate(const unsigned char* fst, uint32_t size, uint64_t image_size, char* why, size_t cap)
{
#define FST_FAIL(...) do { if (why && cap) snprintf(why, cap, __VA_ARGS__); return -1; } while (0)
    uint32_t nent, names_off, names_size, i, depth = 0;
    uint32_t dir_idx[MP5_FST_MAX_DEPTH + 1], dir_end[MP5_FST_MAX_DEPTH + 1], path_len[MP5_FST_MAX_DEPTH + 1];
    if (!fst || size < 12u || size > MP5_FST_MAX_BYTES) FST_FAIL("file table size %u is out of range", (unsigned) size);
    if (fst[0] == 0) FST_FAIL("file table root is not a directory");
    nent = mp5_fst_be32(fst + 8);
    if (nent < 2u || (uint64_t) nent * 12u >= size) FST_FAIL("file table lists %u entries but is only %u bytes", (unsigned) nent, (unsigned) size);
    names_off = nent * 12u;
    names_size = size - names_off;
    if (fst[size - 1] != 0) FST_FAIL("file table names do not end");   /* the last name must be terminated inside the table */
    dir_idx[0] = 0; dir_end[0] = nent; path_len[0] = 0;
    for (i = 1; i < nent; ++i) {
        const unsigned char* e = fst + (size_t) i * 12u;
        const uint32_t noff = (uint32_t) e[1] << 16 | (uint32_t) e[2] << 8 | e[3];
        const uint32_t a = mp5_fst_be32(e + 4), b = mp5_fst_be32(e + 8);
        const unsigned char* nm;
        uint32_t nl = 0;
        while (depth > 0 && i >= dir_end[depth]) --depth;      /* left a directory */
        if (noff >= names_size) FST_FAIL("entry %u: name offset 0x%X is past the end of the name table", (unsigned) i, (unsigned) noff);
        nm = fst + names_off + noff;
        while (noff + nl < names_size && nm[nl]) ++nl;
        if (noff + nl >= names_size) FST_FAIL("entry %u: name runs past the end of the table", (unsigned) i);
        if (nl == 0 || nl > MP5_FST_MAX_NAME) FST_FAIL("entry %u: name length %u is not allowed", (unsigned) i, (unsigned) nl);
        if (path_len[depth] + nl + 1u > MP5_FST_MAX_PATH) FST_FAIL("entry %u: path longer than %u characters", (unsigned) i, (unsigned) MP5_FST_MAX_PATH);
        if (e[0] > 1) FST_FAIL("entry %u: bad type %u", (unsigned) i, (unsigned) e[0]);
        if (e[0]) {
            if (a != dir_idx[depth]) FST_FAIL("entry %u: directory parent %u does not match the nesting (%u)", (unsigned) i, (unsigned) a, (unsigned) dir_idx[depth]);
            if (b <= i || b > dir_end[depth]) FST_FAIL("entry %u: directory end %u is outside its parent", (unsigned) i, (unsigned) b);
            if (depth + 1u > MP5_FST_MAX_DEPTH) FST_FAIL("entry %u: directories nested deeper than %u", (unsigned) i, (unsigned) MP5_FST_MAX_DEPTH);
            ++depth;
            dir_idx[depth] = i; dir_end[depth] = b; path_len[depth] = path_len[depth - 1] + nl + 1u;
        } else if (image_size && ((uint64_t) a + b > image_size)) {
            FST_FAIL("entry %u: file extends past the end of the image (copy it again)", (unsigned) i);
        }
    }
    return 0;
#undef FST_FAIL
}

/* Every file of a table that mp5_fst_validate accepted: one(ctx, "data/w01.bin", length).  For an extracted folder, whose files may be missing or half copied. */
static inline void mp5_fst_files(const unsigned char* fst, void (*one)(void* ctx, const char* path, uint32_t length), void* ctx)
{
    const uint32_t nent = mp5_fst_be32(fst + 8);
    const char* names = (const char*) fst + (size_t) nent * 12u;
    uint32_t i, depth = 0, dir_end[MP5_FST_MAX_DEPTH + 1];
    size_t len[MP5_FST_MAX_DEPTH + 1];
    char path[MP5_FST_MAX_PATH + 3];
    dir_end[0] = nent; len[0] = 0;
    for (i = 1; i < nent; ++i) {
        const unsigned char* e = fst + (size_t) i * 12u;
        while (depth > 0 && i >= dir_end[depth]) --depth;
        snprintf(path + len[depth], sizeof path - len[depth], "%s%s", names + ((uint32_t) e[1] << 16 | (uint32_t) e[2] << 8 | e[3]), e[0] ? "/" : "");
        if (e[0]) { ++depth; dir_end[depth] = mp5_fst_be32(e + 8); len[depth] = strlen(path); }
        else one(ctx, path, mp5_fst_be32(e + 8));
    }
}

typedef struct Mp5FolderCheck {
    int64_t (*size_of)(const char* path);   /* < 0 = not there */
    const char* root;                       /* the folder that holds files/ and sys/ */
    unsigned files, bad;
    char first[96];                         /* the first bad one, below the root */
} Mp5FolderCheck;
static inline void mp5_folder_one(void* ctx, const char* path, uint32_t length)
{
    Mp5FolderCheck* c = (Mp5FolderCheck*) ctx;
    char full[560];
    ++c->files;
    snprintf(full, sizeof full, "%s/files/%s", c->root, path);
    if (c->size_of(full) >= (int64_t) length) return;   /* (longer is fine: somebody's changed file) */
    if (!c->bad++) snprintf(c->first, sizeof c->first, "files/%.80s", path);
}

#endif

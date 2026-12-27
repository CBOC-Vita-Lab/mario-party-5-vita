/* LD_PRELOAD for card_save_test.sh: a memory card that does not answer.  A "look" is an open or a stat of a save file.
 * FAULT_FROM=<n> FAULT_LOOKS=<k>: looks n .. n+k-1 fail with EIO.   FAULT_DIR=<n>: the first n folder listings break off with EIO.
 * FAULT_NAME=<text>: which files count (default .gci).
 * FAULT_EMPTY=<n>: from the n-th listing on the folder is empty, without an error.   FAULT_STAT=1: every stat of a save fails. */
#define _GNU_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
static int num(const char *n) { const char *e = getenv(n); return e ? atoi(e) : 0; }
static int looks, lists;
static int ours(const char *p) { const char *n = getenv("FAULT_NAME"); return p && strstr(p, n ? n : ".gci") != NULL; }
static int fails(const char *p) {
    const int from = num("FAULT_FROM");
    if (!ours(p)) return 0;
    ++looks;
    if (!from || looks < from || looks >= from + num("FAULT_LOOKS")) return 0;
    errno = EIO;
    return 1;
}
FILE *fopen(const char *p, const char *m) {
    static FILE *(*r)(const char *, const char *);
    if (!r) r = dlsym(RTLD_NEXT, "fopen");
    return fails(p) ? NULL : r(p, m);
}
int stat(const char *p, struct stat *s) {
    static int (*r)(const char *, struct stat *);
    if (!r) r = dlsym(RTLD_NEXT, "stat");
    if (ours(p) && num("FAULT_STAT")) { errno = EIO; return -1; }
    return fails(p) ? -1 : r(p, s);
}
DIR *opendir(const char *p) {
    static DIR *(*r)(const char *);
    if (!r) r = dlsym(RTLD_NEXT, "opendir");
    ++lists;
    return r(p);
}
struct dirent *readdir(DIR *d) {
    static struct dirent *(*r)(DIR *);
    if (!r) r = dlsym(RTLD_NEXT, "readdir");
    if (lists <= num("FAULT_DIR")) { errno = EIO; return NULL; }
    if (num("FAULT_EMPTY") && lists >= num("FAULT_EMPTY")) return NULL;
    return r(d);
}

#!/bin/bash
# WSGAPS: runs the real Hu3DWsBackdropWiden (src/game/hsfman.c) with the real table (port/runtime/ws_overrides.c) on a mesh dump.
# usage: ws_backdrop_test.sh OUT_BINARY   then: OUT_BINARY MODULE < dump > result   (format: see main below)
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp -d); trap 'rm -rf $T' EXIT
{ cat <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define TARGET_PC 1
#include "game/hsfformat.h"
#include "port/ws_overrides.h"
#include "port/test_env.h"
#define HEAP_MODEL 0
#define OSReport(...) fprintf(stderr, __VA_ARGS__)
#undef MP5_TEST_ENV
#define MP5_TEST_ENV(x) getenv(x)
static const char *g_mod; static int omcurovl;
static void *HuMemDirectMallocNum(int h, s32 size, u32 num) { (void)h; (void)num; return calloc(1, size); }
static void HuMemDirectFree(void *p) { memset(p, 0x5A, 4); }
int PortWsGetMode(void) { return 1; }
const char *PortWsOvlName(int o) { (void)o; return g_mod; }
C
  sed -n '/^typedef struct WsBackVtx_s/,/^#endif/p' $R/src/game/hsfman.c | sed '$d'
  cat <<'C'
static HSFBUFFER *buf(int n, void *d) { HSFBUFFER *b = calloc(1, sizeof *b); b->count = n; b->data = d; return b; }
/* in:  objects; per object: name, vertices, texture coordinates, faces ("type mat" + corners "vertex normal colour st"; a strip: 3 corners, count, corners);
 *      materials: attributes (wrapS, bitmap width, height).   out: the same, faces and vertices after the call */
int main(int argc, char **argv)
{
    int no, mn, i, j, k; HSFDATA h; char nm[64];
    g_mod = argv[1]; memset(&h, 0, sizeof h);
    if (scanf("%d %d", &no, &mn) != 2) return 1;
    h.objectNum = no; h.object = calloc(no, sizeof(HSFOBJECT)); h.materialNum = mn; h.material = calloc(mn + 1, sizeof(HSFMATERIAL)); h.attribute = calloc(mn * 4 + 1, sizeof(HSFATTRIBUTE));
    for (i = 0; i < mn; i++) {
        HSFMATERIAL *m = &h.material[i]; int n; if (scanf("%d", &n) != 1) return 1; m->attrNum = n; m->attr = calloc(n + 1, 4);
        for (j = 0; j < n; j++) { int ws, bx, by; HSFATTRIBUTE *a = &h.attribute[i * 4 + j]; if (scanf("%d %d %d", &ws, &bx, &by) != 3) return 1; m->attr[j] = i * 4 + j; a->wrapS = ws; a->bitmap = calloc(1, sizeof(HSFBITMAP)); a->bitmap->sizeX = bx; a->bitmap->sizeY = by; }
    }
    for (i = 0; i < no; i++) {
        HSFOBJECT *o = &h.object[i]; int vn, sn, fn; if (scanf("%63s %d %d %d", nm, &vn, &sn, &fn) != 4) return 1;
        o->name = strdup(nm); o->type = HSF_OBJ_MESH;
        { HuVecF *v = calloc(vn, sizeof *v); for (j = 0; j < vn; j++) if (scanf("%f %f %f", &v[j].x, &v[j].y, &v[j].z) != 3) return 1; o->mesh.vertex = buf(vn, v);
          o->mesh.mesh.min.x = o->mesh.mesh.min.y = o->mesh.mesh.min.z = 1e30f; o->mesh.mesh.max.x = o->mesh.mesh.max.y = o->mesh.mesh.max.z = -1e30f; Hu3DWsBackdropBox(o); }
        if (sn) { HuVec2f *s = calloc(sn, sizeof *s); for (j = 0; j < sn; j++) if (scanf("%f %f", &s[j].x, &s[j].y) != 2) return 1; o->mesh.st = buf(sn, s); }
        { HSFFACE *f = calloc(fn, sizeof *f);
          for (j = 0; j < fn; j++) { int t, m, c = 0, q; if (scanf("%d %d", &t, &m) != 2) return 1; f[j].typeSrc = t; f[j].mat = m; q = t == 3 ? 4 : 3;
            for (k = 0; k < q; k++) if (scanf("%hd %hd %hd %hd", &f[j].index[k].vertex, &f[j].index[k].normal, &f[j].index[k].color, &f[j].index[k].st) != 4) return 1;
            if (t == 4) { HSFFACEINDEX *d; if (scanf("%d", &c) != 1) return 1; d = calloc(c, sizeof *d); for (k = 0; k < c; k++) if (scanf("%hd %hd %hd %hd", &d[k].vertex, &d[k].normal, &d[k].color, &d[k].st) != 4) return 1; f[j].strip.count = c; f[j].strip.data = d; } }
          o->mesh.face = buf(fn, f); }
    }
    Hu3DWsBackdropWiden(&h);
    for (i = 0; i < mn; i++) { printf("%d", (int)h.material[i].attrNum); for (j = 0; j < (int)h.material[i].attrNum; j++) printf(" %d", (int)h.attribute[i * 4 + j].wrapS); puts(""); }
    for (i = 0; i < no; i++) {
        HSFOBJECT *o = &h.object[i]; HuVecF *v = o->mesh.vertex->data; HSFFACE *f = o->mesh.face->data; int sn = o->mesh.st ? o->mesh.st->count : 0; HuVec2f *s = sn ? o->mesh.st->data : NULL;
        printf("%s %d %d %d\n", o->name, (int)o->mesh.vertex->count, sn, (int)o->mesh.face->count);
        for (j = 0; j < o->mesh.vertex->count; j++) printf("%.9g %.9g %.9g\n", v[j].x, v[j].y, v[j].z);
        for (j = 0; j < sn; j++) printf("%.9g %.9g\n", s[j].x, s[j].y);
        for (j = 0; j < o->mesh.face->count; j++) { int t = f[j].typeSrc & 7, q = t == 3 ? 4 : 3; printf("%d %d", t, f[j].mat);
            for (k = 0; k < q; k++) printf(" %d %d %d %d", f[j].index[k].vertex, f[j].index[k].normal, f[j].index[k].color, f[j].index[k].st);
            if (t == 4) { printf(" %d", (int)f[j].strip.count); for (k = 0; k < (int)f[j].strip.count; k++) printf(" %d %d %d %d", f[j].strip.data[k].vertex, f[j].strip.data[k].normal, f[j].strip.data[k].color, f[j].strip.data[k].st); }
            puts(""); }
    }
    return 0;
}
C
} > $T/t.c
gcc -m32 -O1 -g -fsanitize=undefined -fno-sanitize=alignment -w -std=gnu11 -funsigned-char -fno-strict-aliasing -fwrapv -DTARGET_PC=1 -DBYTESWAPPING=1 -DVERSION=0 -DMTX_USE_C=1 \
  -I$R/port/include -I$R/src -include $R/port/include/port/pc_compat.h -idirafter $R/include $T/t.c $R/port/runtime/ws_overrides.c -lm -o "$1"

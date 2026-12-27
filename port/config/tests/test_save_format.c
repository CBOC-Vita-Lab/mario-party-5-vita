/* Host test of the save file format (run through save_format_test.sh).
 *
 * The reference image is built by a PowerPC compiler (big endian, GameCube struct layout) from include/game/gamework.h, independently of the
 * port's SLPack and SLUnpack code.  It is assembled into a real-format MARIPA5 .gci (three file slots with their in-file backup copies and
 * checksums), imported through the CARD layer under a Dolphin export name, unpacked and compared member by member with native structs that
 * hold the same values, then packed again and compared byte by byte.  After that: damage and interrupted-creation cases.
 *   test_save_format <fixture dir> <save dir> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <dolphin.h>
#include "game/saveload.h"

#define FX_SECTION(n)
#include "fx_data.inc"   /* the same values as native structs */
#include "sl_pack.inc"   /* the SLPack / SLUnpack functions, cut out of src/game/saveload.c */

void host_set_save_dir(const char *d);
void host_log(const char *fmt, ...) { va_list a; va_start(a, fmt); fputs("    [log] ", stdout); vprintf(fmt, a); putchar('\n'); va_end(a); }

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL "); printf(__VA_ARGS__); putchar('\n'); } } while (0)

static u8 ppc_common[3][SL_GC_SIZEOF_GWCOMMON], ppc_system[3][2][SL_GC_SIZEOF_GWSYSTEM], ppc_player[3][2][4][SL_GC_SIZEOF_GWPLAYER],
    ppc_sd[3][SL_GC_SIZEOF_GWSDCOMMON];
static u8 image[SAVE_BUF_SIZE], rd[SAVE_BUF_SIZE];

static void load(const char *dir, const char *name, void *p, size_t n) {
    char path[600]; snprintf(path, sizeof path, "%s/%s.bin", dir, name);
    FILE *f = fopen(path, "rb");
    if (!f || fread(p, 1, n, f) != n || fgetc(f) != EOF) { printf("FAIL fixture %s: not %zu bytes\n", path, n); exit(1); }
    fclose(f);
}
static u16 sum(const u8 *p, u32 n) { u32 v = 0; while (n--) v += *p++; return (u16)~v; }
static void put16(u8 *p, u16 v) { p[0] = v >> 8; p[1] = v; }

#define OFS_SYS  SL_GC_SIZEOF_GWCOMMON
#define OFS_PL   (OFS_SYS + SL_GC_SIZEOF_GWSYSTEM)
#define OFS_SSYS (OFS_PL + 4 * SL_GC_SIZEOF_GWPLAYER)
#define OFS_SPL  (OFS_SSYS + SL_GC_SIZEOF_GWSYSTEM)
#define OFS_SD   (OFS_SPL + 4 * SL_GC_SIZEOF_GWPLAYER)

static void build_image(void) {
    memset(image, 0xFF, sizeof image);
    memset(image, 0, 64); strcpy((char *)image, "Mario Party 5"); strcpy((char *)image + 32, "12/21/2026");
    for (int i = 64; i < SAVE_ICONBANNER_CHECKSUM_OFS; i++) image[i] = (u8)(i * 7);
    put16(image + SAVE_ICONBANNER_CHECKSUM_OFS, sum(image, SAVE_ICONBANNER_SIZE));
    for (int s = 0; s < 3; s++) {
        u8 *b = image + SAVE_BOX_OFS(s);
        memset(b, 0, SAVE_BOX_SIZE);
        memcpy(b, ppc_common[s], SL_GC_SIZEOF_GWCOMMON);
        memcpy(b + OFS_SYS, ppc_system[s][0], SL_GC_SIZEOF_GWSYSTEM);
        memcpy(b + OFS_PL, ppc_player[s][0], 4 * SL_GC_SIZEOF_GWPLAYER);
        memcpy(b + OFS_SSYS, ppc_system[s][1], SL_GC_SIZEOF_GWSYSTEM);
        memcpy(b + OFS_SPL, ppc_player[s][1], 4 * SL_GC_SIZEOF_GWPLAYER);
        memcpy(b + OFS_SD, ppc_sd[s], SL_GC_SIZEOF_GWSDCOMMON);
        put16(b + SAVE_BOX_SIZE - 2, sum(b, SAVE_BOX_SIZE - 2));
        memcpy(image + SAVE_BOXBACKUP_OFS(s), b, SAVE_BOX_SIZE);
    }
}
static void write_gci(const char *path) {
    u8 h[0x40]; memset(h, 0xFF, sizeof h);
    memcpy(h, "GP5E01", 6); h[7] = 2; memset(h + 8, 0, 32); strcpy((char *)h + 8, "MARIPA5");
    memset(h + 0x28, 0, 4); memset(h + 0x2C, 0, 4); h[0x2F] = 64; h[0x34] = 4; h[0x35] = 0;
    put16(h + 0x38, SAVE_BUF_SIZE / 8192); memset(h + 0x3C, 0, 4);
    FILE *f = fopen(path, "wb"); if (!f) { perror(path); exit(1); }
    fwrite(h, 1, sizeof h, f); fwrite(image, 1, sizeof image, f); fclose(f);
}

static void diff(const char *what, int slot, const void *a, const void *b, size_t n) {
    const u8 *x = a, *y = b;
    for (size_t i = 0; i < n; i++) if (x[i] != y[i]) { CHECK(0, "%s, file %d: first difference at offset %zu (%02x, want %02x)", what, slot + 1, i, x[i], y[i]); return; }
}
#define UNPACK_CHECK(T, src, want, label) do { T v; SLUnpack##T(&v, src); diff("unpack " label, s, &v, &(want), sizeof v); \
    u8 g[SL_GC_SIZEOF_##T]; SLPack##T(g, &v); diff("pack " label, s, g, src, sizeof g); } while (0)

static void check_fields(const u8 *data) {
    for (int s = 0; s < 3; s++) {
        const u8 *b = data + SAVE_BOX_OFS(s);
        CHECK(sum(b, SAVE_BOX_SIZE - 2) == ((b[SAVE_BOX_SIZE - 2] << 8) | b[SAVE_BOX_SIZE - 1]), "file %d checksum", s + 1);
        UNPACK_CHECK(GWCOMMON, b, fx_common[s], "GwCommon (records, unlocks, options, story)");
        UNPACK_CHECK(GWSYSTEM, b + OFS_SYS, fx_system[s][0], "party board GwSystem");
        UNPACK_CHECK(GWSYSTEM, b + OFS_SSYS, fx_system[s][1], "story GwSystem");
        for (int p = 0; p < 4; p++) {
            UNPACK_CHECK(GWPLAYER, b + OFS_PL + p * SL_GC_SIZEOF_GWPLAYER, fx_player[s][0][p], "party GwPlayer");
            UNPACK_CHECK(GWPLAYER, b + OFS_SPL + p * SL_GC_SIZEOF_GWPLAYER, fx_player[s][1][p], "story GwPlayer");
        }
        UNPACK_CHECK(GWSDCOMMON, b + OFS_SD, fx_sd[s], "Super Duel (machines, pictures, flags)");
    }
}

static const char *SD;
static char gpath[700];
static u8 work[40960];
static int card_read(void) {
    CARDFileInfo fi;
    CARDUnmount(0);
    CARDMount(0, work, NULL);
    if (CARDOpen(0, "MARIPA5", &fi) != CARD_RESULT_READY) return 0;
    return CARDRead(&fi, rd, SAVE_BUF_SIZE, 0) == CARD_RESULT_READY;
}
static int card_write(const u8 *data) {
    CARDFileInfo fi;
    if (CARDOpen(0, "MARIPA5", &fi) != CARD_RESULT_READY) return 0;
    return CARDWrite(&fi, data, SAVE_BUF_SIZE, 0) == CARD_RESULT_READY && CARDClose(&fi) == CARD_RESULT_READY;
}
static void flip(const char *path, long ofs) {
    FILE *f = fopen(path, "r+b"); if (!f) { perror(path); exit(1); }
    fseek(f, ofs, SEEK_SET); int c = fgetc(f); fseek(f, ofs, SEEK_SET); fputc(c ^ 0x5A, f); fclose(f);
}
static int exists(const char *p) { struct stat st; return !stat(p, &st); }
static void clean(void) {
    const char *suffix[] = { "", ".bak", ".tmp", ".bad" };
    char p[800];
    for (int i = 0; i < 4; i++) { snprintf(p, sizeof p, "%s%s", gpath, suffix[i]); remove(p); }
}

int main(int argc, char **argv) {
    if (argc < 3) return 2;
    SD = argv[2];
    load(argv[1], "fx_common", ppc_common, sizeof ppc_common);
    load(argv[1], "fx_system", ppc_system, sizeof ppc_system);
    load(argv[1], "fx_player", ppc_player, sizeof ppc_player);
    load(argv[1], "fx_sd", ppc_sd, sizeof ppc_sd);
    build_image();

    char imp[700], bak[800], bad[800];
    mkdir(SD, 0777); snprintf(imp, sizeof imp, "%s/slotA", SD); mkdir(imp, 0777);
    snprintf(gpath, sizeof gpath, "%s/slotA/MARIPA5.gci", SD);
    snprintf(imp, sizeof imp, "%s/slotA/01-GP5E-MARIPA5.gci", SD);
    snprintf(bak, sizeof bak, "%s.bak", gpath); snprintf(bad, sizeof bad, "%s.bad", gpath);
    clean(); remove(imp);
    host_set_save_dir(SD);

    printf("== import of a real-format file (Dolphin export name)\n");
    write_gci(imp);
    CHECK(card_read(), "cannot open the imported file");
    CHECK(!memcmp(rd, image, sizeof rd), "imported data differs");
    check_fields(rd);
    remove(imp);

    printf("== export name beside the port's own file: the port's name wins\n");
    write_gci(gpath); image[100] ^= 1; write_gci(imp); image[100] ^= 1;
    CHECK(card_read() && rd[100] == image[100], "the Dolphin-named twin was used");
    remove(imp);

    printf("== one damaged slot copy: the file stays (the game repairs it from the in-file copy)\n");
    CHECK(card_read() && card_write(image) && card_write(image), "write");
    CHECK(exists(bak), "no .bak after two writes");
    flip(gpath, 0x40 + SAVE_BOX_OFS(1) + 100);
    CHECK(card_read() && !exists(bad), "a file the game can repair was replaced");

    printf("== both copies of a slot damaged: the previous save comes back\n");
    flip(gpath, 0x40 + SAVE_BOXBACKUP_OFS(1) + 100);
    CHECK(card_read() && !memcmp(rd, image, sizeof rd), "not restored from .bak");
    CHECK(exists(bad), "damaged file not kept as .bad");

    printf("== both damaged and no usable backup: left for the game's own repair\n");
    clean(); write_gci(gpath);
    flip(gpath, 0x40 + SAVE_BOX_OFS(1) + 100); flip(gpath, 0x40 + SAVE_BOXBACKUP_OFS(1) + 100);
    CHECK(card_read() && !exists(bad), "the only save was moved away");
    check_fields(image);

    printf("== creating a file: nothing on disk before the status is set\n");
    clean(); host_set_save_dir(SD);   /* (as a new start: a save that vanishes during a run is a card that does not answer) */
    CARDFileInfo fi; CARDStat st;
    CARDUnmount(0); CARDMount(0, work, NULL);
    CHECK(CARDCreate(0, "MARIPA5", SAVE_BUF_SIZE, &fi) == CARD_RESULT_READY, "create");
    static u8 erase[SAVE_BUF_SIZE]; memcpy(erase, "ERASE", 6);
    CHECK(CARDWrite(&fi, erase, SAVE_BUF_SIZE, 0) == CARD_RESULT_READY && CARDWrite(&fi, image, SAVE_BUF_SIZE, 0) == CARD_RESULT_READY, "writes");
    CHECK(!exists(gpath), "a half-made file reached the disk");
    CHECK(CARDGetStatus(0, fi.fileNo, &st) == CARD_RESULT_READY, "status");
    CARDSetIconAddress(&st, 64);
    CHECK(CARDSetStatus(0, fi.fileNo, &st) == CARD_RESULT_READY && exists(gpath) && !exists(bak), "commit at SetStatus");
    CHECK(card_read() && !memcmp(rd, image, sizeof rd), "created file differs");

    printf("== the status repeated after a write leaves the previous save in .bak\n");
    rd[SAVE_BOX_OFS(0) + 30] ^= 1;
    CHECK(card_write(rd), "write");
    CHECK(CARDOpen(0, "MARIPA5", &fi) == CARD_RESULT_READY && CARDGetStatus(0, fi.fileNo, &st) == CARD_RESULT_READY &&
          CARDSetStatus(0, fi.fileNo, &st) == CARD_RESULT_READY, "set status");
    { FILE *f = fopen(bak, "rb"); CHECK(f != NULL, "bak"); if (f) { fseek(f, 0x40 + SAVE_BOX_OFS(0) + 30, SEEK_SET);
        CHECK(fgetc(f) == image[SAVE_BOX_OFS(0) + 30], ".bak is not the previous save"); fclose(f); } }

    printf(fails ? "SOME FAILED (%d)\n" : "ALL PASS\n", fails);
    return fails != 0;
}

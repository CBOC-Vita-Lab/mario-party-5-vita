/* Nintendo-owned data blobs, loaded from the player's own disc at boot (release blocker "Nintendo data in the eboot").
 *
 * The PC/Vita build no longer compiles the dtk-extracted *.inc arrays: the symbols (declared with NINDATA_BUF in the game sources)
 * are zeroed buffers of the original size and this file fills them before first use (called from HuSysInit right after DVDInit).
 * The bytes are copied unchanged (big-endian as on the disc), exactly what the .inc arrays held; readers that swap do so as before.
 *   - blobs of the main executable: read from sys/main.dol by virtual address through the DOL section table;
 *   - nintendoData (the boot logo): section 5 (.data) of files/dll/bootDll.rel, offset 0xC0.
 * Small numeric constant tables that are part of program logic stay compiled in (see port/reports/nindata.md). */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <dolphin.h>
#include "host.h"
#include "port/nindata.h"

extern unsigned char ank8x8_4b[], nintendoData[];
extern unsigned char coveropen_en[], fatalerror_en[], loading_en[], nodisc_en[], retryerror_en[], wrongdisc_en[];
extern unsigned char refMapData0[], refMapData1[], refMapData2[], refMapData3[], refMapData4[];
extern unsigned char toonMapData[], toonMapData2[], hiliteData[], hiliteData2[], hiliteData3[], hiliteData4[];
unsigned char *NinDataFaultFont(void);   /* fault.c's file-static Ascii8x8_1bpp */

typedef struct {
    const char *name;
    unsigned char *(*get)(void);   /* only for file-static buffers */
    unsigned char *dst;
    uint32_t size;
    uint32_t vaddr;                /* DOL virtual address (rel == NULL) */
    const char *rel;               /* else: REL file, section index, offset in that section */
    uint32_t sec, off;
} Blob;

#define DOLB(n, sz, va) { #n, NULL, n, sz, va, NULL, 0, 0 }
static Blob s_blobs[] = {
    DOLB(ank8x8_4b, 0x2000, 0x801AD020),
    { "Ascii8x8_1bpp", NinDataFaultFont, NULL, 0x800, 0x801BB05F, NULL, 0, 0 },
    DOLB(refMapData0, 0x1240, 0x801AF800), DOLB(refMapData1, 0x1100, 0x801B0A40), DOLB(refMapData2, 0x2080, 0x801B1B40),
    DOLB(refMapData3, 0x2080, 0x801B3BC0), DOLB(refMapData4, 0x2080, 0x801B5C40),
    DOLB(toonMapData, 0x880, 0x801B7CC0), DOLB(toonMapData2, 0x1080, 0x801B8540),
    DOLB(hiliteData, 0x480, 0x801B95C0), DOLB(hiliteData2, 0x480, 0x801B9A40), DOLB(hiliteData3, 0x480, 0x801B9EC0), DOLB(hiliteData4, 0x480, 0x801BA340),
    DOLB(coveropen_en, 0x1384, 0x801C1A10), DOLB(fatalerror_en, 0x1384, 0x801C2D94), DOLB(loading_en, 0x1384, 0x801C4118),
    DOLB(nodisc_en, 0x1384, 0x801C549C), DOLB(retryerror_en, 0x1384, 0x801C6820), DOLB(wrongdisc_en, 0x1384, 0x801C7BA4),
    { "nintendoData", NULL, nintendoData, 0x307A, 0, "dll/bootDll.rel", 5, 0xC0 },
};

static uint32_t be32(const unsigned char *p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }

/* maps a DOL virtual range to a file offset; 0 = not inside one section */
static uint32_t dol_off(const unsigned char *hdr, uint32_t va, uint32_t n)
{
    for (int i = 0; i < 18; i++) {
        uint32_t o = be32(hdr + 4 * i), a = be32(hdr + 0x48 + 4 * i), s = be32(hdr + 0x90 + 4 * i);
        if (s && n <= s && va >= a && va - a <= s - n) return o + (va - a);
    }
    return 0;
}

static int rel_read(const char *rel, uint32_t sec, uint32_t off, void *dst, uint32_t n)
{
    DVDFileInfo fi;
    unsigned char h[0x20] __attribute__((aligned(32)));
    unsigned char e[64] __attribute__((aligned(32)));
    if (!dst) return -1;
    if (!DVDOpen((char *)rel, &fi)) return -1;
    int rc = -1;
    if (DVDReadPrio(&fi, h, 32, 0, 2) >= 0) {
        uint32_t nsec = be32(h + 0xC), tab = be32(h + 0x10);
        uint64_t ent_off = (uint64_t)tab + 8ull * (uint64_t)sec;
        uint32_t ent_mod = (uint32_t)(ent_off & 31ull);
        s32 eread = (ent_mod > 24u) ? 64 : 32;
        if (sec < nsec && ent_off + 8ull <= 0x80000000ull &&
            ((ent_off & ~31ull) + (uint64_t)eread) <= 0x80000000ull &&
            DVDReadPrio(&fi, e, eread, (s32)(ent_off & ~31ull), 2) >= 0) {
            uint32_t so = be32(e + ent_mod) & ~3u, sl = be32(e + ent_mod + 4);
            if (so && n <= sl && off <= sl - n) {
                uint64_t start = (uint64_t)so + (uint64_t)off;
                uint64_t a = start & ~31ull;
                uint32_t pre = (uint32_t)(start - a);
                uint64_t tot = ((uint64_t)pre + (uint64_t)n + 31ull) & ~31ull;
                if ((uint64_t)so + (uint64_t)off + tot <= 0x80000000ull && tot <= (1u << 20)) {
                    unsigned char *tmp = (unsigned char *)__builtin_alloca((size_t)(tot + 31));   /* small: <= 12.5 KiB + 64 (+31 for 32B alignment) */
                    tmp = (unsigned char *)(((uintptr_t)tmp + 31) & ~(uintptr_t)31);
                    if (DVDReadPrio(&fi, tmp, (s32)tot, (s32)a, 2) >= 0) { memcpy(dst, tmp + pre, n); rc = 0; }
                }
            }
        }
    }
    DVDClose(&fi);
    return rc;
}

int NinDataLoad(void)
{
    static int done;
    unsigned char hdr[0x100];
    int fails = 0, dol_ok;
    if (done) return 0;
    done = 1;
    dol_ok = host_disc_read_dol(0, hdr, sizeof hdr) == 0;
    if (!dol_ok) host_log("[nindata] ERROR: cannot read sys/main.dol from the disc: the OS font and error-screen pictures will be blank");
    for (unsigned i = 0; i < sizeof s_blobs / sizeof s_blobs[0]; i++) {
        Blob *b = &s_blobs[i];
        unsigned char *dst = b->get ? b->get() : b->dst;
        int rc = -1;
        if (!dst) { fails++; host_log("[nindata] ERROR: %s has NULL destination buffer", b->name); continue; }
        if (b->rel) rc = rel_read(b->rel, b->sec, b->off, dst, b->size);
        else if (dol_ok) {
            uint32_t fo = dol_off(hdr, b->vaddr, b->size);
            if (fo) rc = host_disc_read_dol(fo, dst, b->size);
        }
        if (rc < 0) { fails++; host_log("[nindata] ERROR: %s (%u bytes) could not be read from the disc", b->name, (unsigned)b->size); }
    }
    if (!fails) host_log("[nindata] %u disc data blobs loaded", (unsigned)(sizeof s_blobs / sizeof s_blobs[0]));
    return fails ? -1 : 0;
}

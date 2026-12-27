/* SPDX-License-Identifier: GPL-3.0-or-later */
/* P9: replays a real DVD read trace of the host game through the real vita_disc_cache.c and reports how many bytes / reads still reach the "card".
 * Trace lines: "R <entry> <len> <off> <path>" (from gdb on dvd_host.c do_read; see run_cache_replay.sh).  usage: cache_replay trace.txt [budget_mb ...] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "../src/vita_disc_cache.h"

typedef struct { unsigned entry, len, off; char path[256]; unsigned flen; } Rd;
static unsigned long long g_card_bytes, g_card_reads;

int main(int argc, char** argv)
{
    FILE* f = fopen(argv[1], "r");
    static Rd rd[20000];
    int n = 0, a;
    char line[512];
    unsigned long long total = 0;
    static unsigned char buf[16u << 20];
    while (f && fgets(line, sizeof line, f) && n < 20000) {
        struct stat st;
        Rd* r = &rd[n];
        if (sscanf(line, "R %u %u %u %255s", &r->entry, &r->len, &r->off, r->path) != 4) continue;
        r->flen = stat(r->path, &st) == 0 ? (unsigned) st.st_size : 0;
        total += r->len; ++n;
    }
    printf("trace: %d reads, %llu KiB requested\n", n, total >> 10);
    for (a = 2; a < argc || a == 2; ++a) {
        const int mb = a < argc ? atoi(argv[a]) : 32;
        Mp5DiscCacheStats s;
        int i;
        g_card_bytes = g_card_reads = 0;
        mp5_disc_cache_init((uint64_t) mb << 20, 8u << 20);
        for (i = 0; i < n; ++i) {
            const Rd* r = &rd[i];
            unsigned len = r->len;
            if (r->off + len > r->flen) len = r->flen > r->off ? r->flen - r->off : 0;
            if (!len) continue;
            if (mp5_disc_cache_lookup(r->entry, r->off, len, buf)) continue;
            g_card_bytes += len; ++g_card_reads;
            mp5_disc_cache_miss(r->entry, r->flen, r->off, len, buf);
        }
        mp5_disc_cache_stats(&s);
        printf("budget %3d MiB: card reads %5llu (%llu KiB)  hits %u misses %u evictions %u  cache holds %u files %llu KiB  card traffic vs no cache: %.1f%%\n", mb,
               g_card_reads, g_card_bytes >> 10, s.hits, s.misses, s.evictions, s.files, (unsigned long long) (s.used >> 10), 100.0 * (double) g_card_bytes / (double) total);
        mp5_disc_cache_shutdown();
    }
    return 0;
}

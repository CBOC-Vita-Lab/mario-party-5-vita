/* included by disc_resilience_test.c: the whole-file cache */
static int g_loads;
static int ld(void* ctx, uint32_t entry, void* out, uint32_t len) { (void) ctx; ++g_loads; memset(out, (int) (entry & 0xFF), len); return 0; }
static int ld_fail(void* ctx, uint32_t entry, void* out, uint32_t len) { (void) ctx; (void) entry; (void) out; (void) len; return -1; }

static void test_cache(void)
{
    static unsigned char data[1u << 20], out[1u << 20];
    Mp5DiscCacheStats st;
    unsigned i;
    /* --- core: budget 1 MiB, max file 1 MiB --- */
    mp5_disc_cache_init(1u << 20, 1u << 20);
    mp5_disc_cache_stats(&st);
    CHECK(st.budget == (1u << 20) && mp5_disc_cache_enabled());
    memset(data, 0x11, 1000);
    CHECK(!mp5_disc_cache_lookup(1, 0, 10, out));                       /* miss */
    mp5_disc_cache_miss(1, 1000, 0, 1000, data);                         /* a whole read is kept (it is the file's first and last piece) */
    CHECK(mp5_disc_cache_contains(1));
    memset(out, 0, 16); CHECK(mp5_disc_cache_lookup(1, 5, 10, out) && out[0] == 0x11 && out[9] == 0x11);
    CHECK(!mp5_disc_cache_lookup(1, 995, 10, out));                     /* reaching past the file's end is not served */
    /* sequential pieces are collected: 4 x 1000 bytes of a 4000 byte file, each piece different */
    for (i = 0; i < 4; ++i) { memset(data, 0x30 + (int) i, 1000); mp5_disc_cache_miss(2, 4000, i * 1000u, 1000, data); CHECK(mp5_disc_cache_contains(2) == (i == 3)); }
    CHECK(mp5_disc_cache_lookup(2, 900, 200, out) && out[0] == 0x30 && out[99] == 0x30 && out[100] == 0x31 && out[199] == 0x31);
    CHECK(mp5_disc_cache_lookup(2, 3900, 100, out) && out[0] == 0x33);
    /* a read that breaks the sequence drops the partial copy (nothing is cached, nothing leaks into the budget) */
    mp5_disc_cache_stats(&st); { const uint64_t used0 = st.used;
    mp5_disc_cache_miss(3, 4000, 0, 1000, data); mp5_disc_cache_miss(3, 4000, 2000, 1000, data); mp5_disc_cache_miss(3, 4000, 3000, 1000, data);
    mp5_disc_cache_stats(&st); CHECK(!mp5_disc_cache_contains(3) && st.used == used0); }
    /* a file whose pieces start somewhere in the middle is never cached */
    mp5_disc_cache_miss(7, 4000, 1000, 1000, data); mp5_disc_cache_miss(7, 4000, 2000, 1000, data); mp5_disc_cache_miss(7, 4000, 3000, 1000, data);
    CHECK(!mp5_disc_cache_contains(7));
    /* the last piece may be longer than the file (the game reads in 32-byte multiples) */
    mp5_disc_cache_miss(8, 1500, 0, 1000, data); mp5_disc_cache_miss(8, 1500, 1000, 1024, data);
    CHECK(mp5_disc_cache_contains(8) && mp5_disc_cache_lookup(8, 1400, 100, out));
    /* a file over max_file is never cached (bypass) */
    mp5_disc_cache_init(1u << 20, 1u << 19);                              /* max_file is capped at half the budget: 512 KiB */
    mp5_disc_cache_miss(4, 600u << 10, 0, 600u << 10, data);
    mp5_disc_cache_stats(&st);
    CHECK(!mp5_disc_cache_contains(4) && st.bypass == 1);
    /* hit / miss counts */
    mp5_disc_cache_init(1u << 20, 1u << 19);
    memset(data, 0x22, 1000);
    mp5_disc_cache_miss(5, 1000, 0, 1000, data);
    for (i = 0; i < 7; ++i) CHECK(mp5_disc_cache_lookup(5, 0, 100, out));
    CHECK(!mp5_disc_cache_lookup(6, 0, 100, out)); CHECK(!mp5_disc_cache_lookup(6, 0, 100, out));
    mp5_disc_cache_stats(&st);
    CHECK(st.hits == 7 && st.misses == 2 && st.hit_bytes == 700 && st.files == 1);
    /* pinned set: at most half the budget (512 KiB); pinned files are never evicted */
    mp5_disc_cache_init(1u << 20, 1u << 19);
    CHECK(mp5_disc_cache_pin(10, 300u << 10, ld, NULL) == 0);
    CHECK(mp5_disc_cache_pin(11, 300u << 10, ld, NULL) < 0);             /* 600 KiB of pins would pass half the budget */
    CHECK(mp5_disc_cache_pin(12, 200u << 10, ld, NULL) == 0);
    CHECK(mp5_disc_cache_pin(13, 100, ld_fail, NULL) < 0 && !mp5_disc_cache_contains(13));
    /* eviction: 10 x 100 KiB whole reads into a 1 MiB cache that already holds 500 KiB of pins: LRU goes first */
    for (i = 20; i < 25; ++i) mp5_disc_cache_miss(i, 100u << 10, 0, 100u << 10, data);   /* 20..24: 500 KiB, cache is full at 1000 KiB */
    CHECK(mp5_disc_cache_lookup(20, 0, 16, out));                         /* 20 is now the most recently used: 21 is the oldest */
    mp5_disc_cache_miss(25, 100u << 10, 0, 100u << 10, data);   /* needs room: evicts 21 */
    CHECK(!mp5_disc_cache_contains(21) && mp5_disc_cache_contains(20) && mp5_disc_cache_contains(22) && mp5_disc_cache_contains(25));
    CHECK(mp5_disc_cache_contains(10) && mp5_disc_cache_contains(12));    /* pinned stay */
    for (i = 30; i < 50; ++i) mp5_disc_cache_miss(i, 100u << 10, 0, 100u << 10, data);
    mp5_disc_cache_stats(&st);
    CHECK(st.used <= st.budget && st.evictions >= 20 && st.pinned == 2 && mp5_disc_cache_contains(10) && mp5_disc_cache_contains(12) && mp5_disc_cache_contains(49));
    /* budget 0 = off */
    mp5_disc_cache_init(0, 0);
    CHECK(!mp5_disc_cache_enabled() && !mp5_disc_cache_lookup(1, 0, 1, out));
    mp5_disc_cache_miss(1, 100, 0, 100, data); CHECK(!mp5_disc_cache_contains(1));
    mp5_disc_cache_shutdown();

    /* --- through the disc layer: preload pins a whole file; later reads need no card access at all --- */
    mp5_disc_iso_close();
    g_cache_mb = 32;
    CHECK(mp5_disc_iso_open("fake.iso") == 0);
    reset_counters();
    CHECK(mp5_disc_iso_preload("dir/a.bin") == 0);
    CHECK(g_preads == 3);                                                 /* 3 MiB in 1 MiB pieces */
    g_preads = 0;
    CHECK(read_a(out, 8192, 12345) == 0 && expect_a(out, 12345, 8192) && g_preads == 0);
    g_fail_always = 1;                                                    /* the card is gone: a pinned file still reads, silently */
    CHECK(read_a(out, 4096, 3000000) == 0 && expect_a(out, 3000000, 4096) && g_ui_calls == 0);
    g_fail_always = 0;
    /* b.bin (4 KiB) read front to back in four pieces: the fifth read (and every later one) needs no card */
    { DVDFileInfo fi; char p[] = "b.bin"; CHECK(__wrap_DVDOpen(p, &fi));
      g_preads = 0;
      for (i = 0; i < 4; ++i) CHECK(__wrap_DVDReadPrio(&fi, out, 1024, (s32) (i * 1024u), 2) >= 0);
      CHECK(g_preads == 4);
      CHECK(__wrap_DVDReadPrio(&fi, out, 64, 128, 2) >= 0); CHECK(g_preads == 4 && out[0] == (unsigned char) (0xA5u ^ 128u)); }
    mp5_disc_iso_log_stats();
    mp5_disc_iso_close();
}

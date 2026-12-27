/* Mario Party 5 (PS Vita port) multiplayer: the state digest. See mp5net_digest.h and port/reports/mp-design.md section 2.3.
 * Written for this port (new code; the idea follows Melee HD's hdnet per-frame checksum and the MELEE_NET_STATE_LOG field log). */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "dolphin.h"
#include "game/gamework.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/main.h"
#include "mp5net_digest.h"
#include "port/test_env.h"

#if defined(TARGET_VITA)
#include <psp2/kernel/processmgr.h>
static uint64_t now_ns(void) { return sceKernelGetProcessTimeWide() * 1000ull; }
#else
#include <time.h>
static uint64_t now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec; }
#endif

/* ---- things this module reads that other port tasks provide: weak, so the digest links and runs before they land ---- */
extern u32 frand_port_seed_get(void) __attribute__((weak));              /* src/game/frand.c (M0-2) */
extern u32 last_rnd __attribute__((weak));                               /* MusyX sndRand state (snd_service.c, PC/Vita builds) */
extern s32 rnd_seed;                                                     /* src/game/main.c: rand8() state */
extern s32 HuTHPFrameGet(void) __attribute__((weak));                    /* src/game/thpmain.c */
extern uint32_t mp5net_audio_voices(void) __attribute__((weak));         /* optional: active MusyX voices (heavy digest) */

/* ---- hash: 32-bit word-wise FNV-style mix (about 4x faster than byte FNV-1a on a Cortex-A9; same quality for equality tests) ---- */
uint32_t mp5net_digest_hash(const void *p, uint32_t n, uint32_t h)
{
    const uint8_t *b = (const uint8_t *)p;
    while (n >= 4) {
        uint32_t w;
        memcpy(&w, b, 4);                       /* memcpy: safe for unaligned addresses (ARM), compiles to one load */
        h = (h ^ w) * 16777619u;
        h ^= h >> 15;
        b += 4; n -= 4;
    }
    while (n) { h = (h ^ *b++) * 16777619u; h ^= h >> 15; n--; }
    return h;
}
#define HSEED 2166136261u
static uint32_t hash_u32(uint32_t v, uint32_t h) { h = (h ^ v) * 16777619u; return h ^ (h >> 15); }

/* ---- field table ---- */
typedef struct { const char *name; uint32_t off; uint32_t size; } Range;
enum { F_OVL, F_GLOBAL, F_FRAND, F_RNDSEED, F_MUSYX, F_THP, F_PAD0, F_PAD1, F_PAD2, F_PAD3, F_FIXED_SIMPLE };

#define OFF(T, m) ((uint32_t)offsetof(T, m))
/* GwSystem split at its non-bitfield members; the bitfield runs are covered by the ranges around them (the ranges tile the whole struct) */
static const struct { const char *name; uint32_t off; } k_sys[] = {
    {"GwSystem.flags0", 0},
    {"GwSystem.turnNo", OFF(GWSYSTEM, turnNo)},
    {"GwSystem.turnMax", OFF(GWSYSTEM, turnMax)},
    {"GwSystem.starFlag", OFF(GWSYSTEM, starFlag)},
    {"GwSystem.starTotal", OFF(GWSYSTEM, starTotal)},
    {"GwSystem.starPos_boardNo", OFF(GWSYSTEM, starTotal) + 1},
    {"GwSystem.last5Effect", OFF(GWSYSTEM, last5Effect)},
    {"GwSystem.turnPlayerNo", OFF(GWSYSTEM, turnPlayerNo)},
    {"GwSystem.unk", OFF(GWSYSTEM, unk)},
    {"GwSystem.saiMasuId", OFF(GWSYSTEM, saiMasuId)},
    {"GwSystem.mbSaveWork", OFF(GWSYSTEM, mbSaveWork)},
    {"GwSystem.messDelay", OFF(GWSYSTEM, messDelay)},
    {"GwSystem.mgEvent", OFF(GWSYSTEM, messDelay) + 1},
    {"GwSystem.playerMode", OFF(GWSYSTEM, playerMode)},
    {"GwSystem.mgNo", OFF(GWSYSTEM, mgNo)},
    {"GwSystem.subGameNo", OFF(GWSYSTEM, subGameNo)},
    {"GwSystem.bankCoin", OFF(GWSYSTEM, bankCoin)},
    {"GwSystem.masuCapsule", OFF(GWSYSTEM, masuCapsule)},
    {"GwSystem.flag", OFF(GWSYSTEM, flag)},
};
#define N_SYS ((int)(sizeof(k_sys) / sizeof(k_sys[0])))
static const struct { const char *name; uint32_t off; } k_ply[] = {
    {"flags0", 0},
    {"handicap", OFF(GWPLAYER, handicap)},
    {"padNo", OFF(GWPLAYER, padNo)},
    {"capsule", OFF(GWPLAYER, capsule)},
    {"flags1", OFF(GWPLAYER, capsule) + 3},     /* color/moveF/jumpF/... bitfield run (after capsule[3]) up to walkNum */
    {"walkNum", OFF(GWPLAYER, walkNum)},
    {"masuId", OFF(GWPLAYER, masuId)},
    {"masuIdPrev", OFF(GWPLAYER, masuIdPrev)},
    {"masuIdNext", OFF(GWPLAYER, masuIdNext)},
    {"capsuleUse", OFF(GWPLAYER, capsuleUse)},
    {"masuCounts", OFF(GWPLAYER, blueMasuNum)},
    {"coin", OFF(GWPLAYER, coin)},
    {"coinTotalMg", OFF(GWPLAYER, coinTotalMg)},
    {"coinTotal", OFF(GWPLAYER, coinTotal)},
    {"coinMax", OFF(GWPLAYER, coinMax)},
    {"coinBattle", OFF(GWPLAYER, coinBattle)},
    {"mgCoin", OFF(GWPLAYER, mgCoin)},
    {"mgCoinBonus", OFF(GWPLAYER, mgCoinBonus)},
    {"mgScore", OFF(GWPLAYER, mgScore)},
    {"star", OFF(GWPLAYER, star)},
    {"starMax", OFF(GWPLAYER, starMax)},
    {"starStat", OFF(GWPLAYER, starStat)},
    {"coinStat", OFF(GWPLAYER, coinStat)},
};
#define N_PLY ((int)(sizeof(k_ply) / sizeof(k_ply[0])))

/* field index layout: [0, F_FIXED_SIMPLE) simple fields | GwSystem ranges | 4 x GwPlayer ranges | 4 x GwPlayerConf | session clock | objCount | obj slots | obj overflow */
#define I_SYS (F_FIXED_SIMPLE)
#define I_PLY (I_SYS + N_SYS)
#define I_CONF (I_PLY + 4 * N_PLY)
#define I_CLOCK (I_CONF + 4)
#define I_OBJN (I_CLOCK + 1)
#define I_OBJ (I_OBJN + 1)
#define I_OBJOVF (I_OBJ + MP5D_MAX_OBJ)
#define N_FIELDS (I_OBJOVF + 1)
_Static_assert(N_FIELDS <= MP5D_MAX_FIELDS, "raise MP5D_MAX_FIELDS");

static char s_names[MP5D_MAX_FIELDS][36];
static int s_named;

/* ---- state ---- */
static int s_inited, s_enabled;
static FILE *s_log, *s_state;
static int s_stats;
static int s_poke_frame = -1; static char s_poke_what[24];
static OMOBJMAN *s_objman;

static Mp5DigestFrame s_ring[MP5D_RING];
static uint32_t s_ring_n;            /* frames stored (monotonic) */
static uint32_t s_prev_field[MP5D_MAX_FIELDS];
static int s_prev_valid;
static struct { uint32_t frame, hash; uint32_t turn; int ovl; } s_heavy[64]; static int s_heavy_n;
static uint32_t s_last_turn = 0xFFFFFFFFu; static int s_last_ovl = -2, s_last_ovlstat = -2;
static uint64_t s_ns_sum, s_ns_max, s_ns_n;
static uint32_t s_objs_seen_max; static int s_obj_overflow_logged;
static char s_ranges_ok;

static void build_names(void)
{
    int i, p;
    static const char *simple[] = {"ovl", "GlobalCounter", "frand", "rnd_seed", "musyx_last_rnd", "thp_frame", "pad[0]", "pad[1]", "pad[2]", "pad[3]"};
    for (i = 0; i < F_FIXED_SIMPLE; i++) snprintf(s_names[i], sizeof s_names[i], "%s", simple[i]);
    for (i = 0; i < N_SYS; i++) snprintf(s_names[I_SYS + i], sizeof s_names[0], "%s", k_sys[i].name);
    for (p = 0; p < 4; p++) for (i = 0; i < N_PLY; i++) snprintf(s_names[I_PLY + p * N_PLY + i], sizeof s_names[0], "GwPlayer[%d].%s", p, k_ply[i].name);
    for (p = 0; p < 4; p++) snprintf(s_names[I_CONF + p], sizeof s_names[0], "GwPlayerConf[%d]", p);
    snprintf(s_names[I_CLOCK], sizeof s_names[0], "session_clock");
    snprintf(s_names[I_OBJN], sizeof s_names[0], "obj.count");
    for (i = 0; i < MP5D_MAX_OBJ; i++) snprintf(s_names[I_OBJ + i], sizeof s_names[0], "obj[%d]", i);
    snprintf(s_names[I_OBJOVF], sizeof s_names[0], "obj.overflow");
    s_named = N_FIELDS;
}
const char *mp5net_digest_field_name(int idx)
{
    if (!s_named) build_names();
    return (idx >= 0 && idx < s_named) ? s_names[idx] : "?";
}

void mp5net_digest_objman_set(void *objman) { s_objman = (OMOBJMAN *)objman; }

int mp5net_digest_init(void)
{
    const char *e;
    if (s_inited) return s_enabled;
    s_inited = 1;
    build_names();
    if ((e = MP5_TEST_ENV("MP5_NET_DIGEST_LOG")) && *e) {
        s_log = fopen(e, "w");
        if (s_log) { setvbuf(s_log, NULL, _IOFBF, 1 << 16); { int k; fprintf(s_log, "# mp5net digest v1 fields=%d objslots=%d objbase=%d\n", N_FIELDS, MP5D_MAX_OBJ, I_OBJ); for (k = 0; k < I_OBJ; k++) fprintf(s_log, "N %d %s\n", k, s_names[k]); } }
        else fprintf(stderr, "[digest] cannot open digest log %s\n", e);
    }
    if ((e = MP5_TEST_ENV("MP5_NET_STATE_LOG")) && *e) {
        s_state = fopen(e, "w");
        if (s_state) { setvbuf(s_state, NULL, _IOFBF, 1 << 18); fprintf(s_state, "# mp5net state log v1 (raw bytes of every field that changed)\n"); }
        else fprintf(stderr, "[digest] cannot open state log %s\n", e);
    }
    if ((e = MP5_TEST_ENV("MP5_NET_DIGEST_STATS")) && *e && *e != '0') s_stats = 1;
    if ((e = MP5_TEST_ENV("MP5_TEST_DESYNC_AT")) && *e) {
        s_poke_frame = atoi(e);
        snprintf(s_poke_what, sizeof s_poke_what, "%s", strchr(e, ':') ? strchr(e, ':') + 1 : "coin0");
    }
    s_enabled = s_log || s_state || s_stats || s_poke_frame >= 0;
    return s_enabled;
}

/* ---- field computation ---- */
static uint32_t pad_hash(int i)
{
    uint32_t h = HSEED;
    h = hash_u32((uint32_t)HuPadBtn[i] | ((uint32_t)_PadBtn[i] << 16), h);
    h = hash_u32((uint32_t)HuPadBtnDown[i] | ((uint32_t)_PadBtnDown[i] << 16), h);
    h = hash_u32((uint32_t)(uint8_t)HuPadStkX[i] | ((uint32_t)(uint8_t)HuPadStkY[i] << 8) | ((uint32_t)(uint8_t)HuPadSubStkX[i] << 16) | ((uint32_t)(uint8_t)HuPadSubStkY[i] << 24), h);
    h = hash_u32((uint32_t)HuPadTrigL[i] | ((uint32_t)HuPadTrigR[i] << 8) | ((uint32_t)(uint8_t)HuPadErr[i] << 16), h);
    return h;
}

static uint32_t range_hash(const void *base, uint32_t off, uint32_t end)
{
    return mp5net_digest_hash((const uint8_t *)base + off, end - off, HSEED);
}
static void hash_ranges(uint32_t *out, const void *base, const uint32_t *offs, int n, uint32_t total)
{
    int i;
    for (i = 0; i < n; i++) out[i] = range_hash(base, offs[i], i + 1 < n ? offs[i + 1] : total);
}

static uint32_t obj_hash(const OMOBJ *o)
{
    uint32_t w[13], n = 0;
    w[n++] = o->stat; w[n++] = o->mode;
    memcpy(&w[n], &o->trans, 12); n += 3;
    memcpy(&w[n], &o->rot, 12); n += 3;
    memcpy(&w[n], &o->scale, 12); n += 3;
    return mp5net_digest_hash(w, n * 4, HSEED);       /* raw float bits: -0.0 and NaN payloads count (same on all consoles by determinism) */
}

static int objects_hash(uint32_t *f)
{
    OMOBJWORK *ow;
    int i, idx, n = 0, steps = 0;
    for (i = 0; i < MP5D_MAX_OBJ + 1; i++) f[I_OBJ + i] = 0;   /* slots + overflow are contiguous */
    f[I_OBJN] = 0;
    if (!s_objman || !(ow = (OMOBJWORK *)s_objman->property) || !ow->objData || ow->objMax <= 0) return 0;
    /* walk the live list in priority order; the slot index (not the address) names the object, so heap layout does not matter */
    for (idx = ow->objFirst; idx != OM_OBJ_NONE && idx >= 0 && idx < ow->objMax && steps < ow->objMax; steps++) {
        const OMOBJ *o = &ow->objData[idx];
        if (!(o->stat & OM_STAT_DELETED)) {
            uint32_t h = obj_hash(o);
            if (idx < MP5D_MAX_OBJ) f[I_OBJ + idx] = h; else f[I_OBJOVF] = hash_u32(h ^ (uint32_t)idx, f[I_OBJOVF]);
            n++;
        }
        idx = o->next;
    }
    f[I_OBJN] = hash_u32((uint32_t)n, HSEED);
    if ((uint32_t)n > s_objs_seen_max) s_objs_seen_max = (uint32_t)n;
    return n;
}

extern int host_session_clock_active(void) __attribute__((weak));      /* port/runtime/os_host.c */
static uint32_t sys_offs[N_SYS], ply_offs[N_PLY];
static const uint32_t conf_offs[1] = {0};
static void init_ranges(void)
{
    int i;
    for (i = 0; i < N_SYS; i++) sys_offs[i] = k_sys[i].off;
    for (i = 0; i < N_PLY; i++) ply_offs[i] = k_ply[i].off;
    s_ranges_ok = 1;
    for (i = 1; i < N_SYS; i++) if (sys_offs[i] <= sys_offs[i - 1]) s_ranges_ok = 0;      /* offsets must ascend; a layout change shows up here */
    for (i = 1; i < N_PLY; i++) if (ply_offs[i] <= ply_offs[i - 1]) s_ranges_ok = 0;
    if (!s_ranges_ok) fprintf(stderr, "[digest] WARNING: field ranges not ascending: gamework.h layout changed, fix k_sys/k_ply\n");
}

/* fill f[0..N_FIELDS) and return the combined hash */
static uint32_t compute(uint32_t frame, uint32_t *f)
{
    int i, p;
    uint32_t h;
    if (!s_ranges_ok) init_ranges();
    f[F_OVL] = hash_u32((uint32_t)omcurovl, hash_u32((uint32_t)omovlstat, HSEED));
    f[F_GLOBAL] = hash_u32(GlobalCounter, HSEED);
    f[F_FRAND] = hash_u32(frand_port_seed_get ? frand_port_seed_get() : 0, HSEED);
    f[F_RNDSEED] = hash_u32((uint32_t)rnd_seed, HSEED);
    f[F_MUSYX] = hash_u32((&last_rnd) ? last_rnd : 0, HSEED);
    f[F_THP] = hash_u32(HuTHPFrameGet ? (uint32_t)HuTHPFrameGet() : 0, HSEED);
    for (i = 0; i < 4; i++) f[F_PAD0 + i] = pad_hash(i);
    hash_ranges(&f[I_SYS], &GwSystem, sys_offs, N_SYS, (uint32_t)sizeof(GwSystem));
    for (p = 0; p < 4; p++) hash_ranges(&f[I_PLY + p * N_PLY], &GwPlayer[p], ply_offs, N_PLY, (uint32_t)sizeof(GWPLAYER));
    for (p = 0; p < 4; p++) hash_ranges(&f[I_CONF + p], &GwPlayerConf[p], conf_offs, 1, (uint32_t)sizeof(GWPLAYERCONF));
    {   /* what OSGetTime says: the C++ minigames seed their random numbers with it.  Outside a session it is this console's own time */
        const uint64_t t = host_session_clock_active && host_session_clock_active() ? (uint64_t)OSGetTime() : 0;
        f[I_CLOCK] = hash_u32((uint32_t)(t >> 32), hash_u32((uint32_t)t, HSEED));
    }
    objects_hash(f);
    h = hash_u32(frame, HSEED);
    for (i = 0; i < I_OBJ; i++) h = hash_u32(f[i], h);                     /* fixed fields */
    for (i = 0; i < MP5D_MAX_OBJ + 1; i++) if (f[I_OBJ + i]) h = hash_u32(f[I_OBJ + i], hash_u32((uint32_t)i, h));   /* sparse: only live slots */
    return h;
}

/* raw bytes of a field, for the state log */
static int field_raw(int idx, const uint8_t **p, uint32_t *n)
{
    if (idx >= I_SYS && idx < I_PLY) {
        int i = idx - I_SYS;
        *p = (const uint8_t *)&GwSystem + sys_offs[i]; *n = (i + 1 < N_SYS ? sys_offs[i + 1] : (uint32_t)sizeof(GwSystem)) - sys_offs[i];
        return 1;
    }
    if (idx >= I_CONF && idx < I_CLOCK) { *p = (const uint8_t *)&GwPlayerConf[idx - I_CONF]; *n = (uint32_t)sizeof(GWPLAYERCONF); return 1; }
    if (idx >= I_PLY && idx < I_CONF) {
        int pl = (idx - I_PLY) / N_PLY, i = (idx - I_PLY) % N_PLY;
        *p = (const uint8_t *)&GwPlayer[pl] + ply_offs[i]; *n = (i + 1 < N_PLY ? ply_offs[i + 1] : (uint32_t)sizeof(GWPLAYER)) - ply_offs[i];
        return 1;
    }
    if (idx >= I_OBJ && idx < I_OBJ + MP5D_MAX_OBJ && s_objman) {
        OMOBJWORK *ow = (OMOBJWORK *)s_objman->property;
        int s = idx - I_OBJ;
        if (ow && ow->objData && s < ow->objMax) { *p = (const uint8_t *)&ow->objData[s]; *n = (uint32_t)OFF(OMOBJ, mdlcnt); return 1; }   /* stat..scale: contiguous prefix, no pointers beyond objFunc */
    }
    return 0;
}

/* test hook: flip one byte of game state before the digest of frame s_poke_frame */
static void do_poke(uint32_t frame)
{
    const char *w = s_poke_what;
    uint8_t *tgt = NULL; const char *name = "?";
    if (!strncmp(w, "coin", 4) && w[4] >= '0' && w[4] <= '3') { int p = w[4] - '0'; tgt = (uint8_t *)&GwPlayer[p].coin; name = mp5net_digest_field_name(I_PLY + p * N_PLY + 11); }
    else if (!strcmp(w, "turn")) { tgt = (uint8_t *)&GwSystem.turnNo; name = "GwSystem.turnNo"; }
    else if (!strcmp(w, "mgno")) { tgt = (uint8_t *)&GwSystem.mgNo; name = "GwSystem.mgNo"; }
    else if (!strcmp(w, "bonus")) { tgt = (uint8_t *)&GwPlayer[0].mgCoinBonus; name = "GwPlayer[0].mgCoinBonus"; }
    else if (!strcmp(w, "rnd")) { tgt = (uint8_t *)&rnd_seed; name = "rnd_seed"; }
    else { tgt = (uint8_t *)&GwPlayer[0].coin; name = "GwPlayer[0].coin"; }
    *tgt ^= 1;
    fprintf(stderr, "[digest] TEST POKE frame %u: flipped bit 0 of byte 0 of %s\n", frame, name);
    if (s_log) fprintf(s_log, "P %u %s\n", frame, name);
}

static void log_frame(uint32_t frame, uint32_t hash, const uint32_t *f, int force_all)
{
    int i, wrote = 0;
    if (s_log) fprintf(s_log, "L %u %08x\n", frame, hash);
    if (!s_log && !s_state) return;
    for (i = 0; i < N_FIELDS; i++) {
        if (!force_all && s_prev_valid && f[i] == s_prev_field[i]) continue;
        if (s_log) {
            if (!wrote) { fprintf(s_log, "D %u", frame); wrote = 1; }
            fprintf(s_log, " %d:%04x", i, f[i] & 0xFFFF);
        }
        if (s_state) {
            const uint8_t *p; uint32_t n, k;
            fprintf(s_state, "%u %s ", frame, mp5net_digest_field_name(i));
            if (field_raw(i, &p, &n)) { for (k = 0; k < n; k++) fprintf(s_state, "%02x", p[k]); }
            else fprintf(s_state, "#%08x", f[i]);
            fputc('\n', s_state);
        }
    }
    if (wrote) fputc('\n', s_log);
}

uint32_t mp5net_digest_frame(uint32_t frame)
{
    uint64_t t0 = 0;
    Mp5DigestFrame *r;
    uint32_t hash;
    int turn_changed;
    if (!s_inited) mp5net_digest_init();
    if (s_stats) t0 = now_ns();
    if (s_poke_frame >= 0 && frame == (uint32_t)s_poke_frame) do_poke(frame);
    r = &s_ring[s_ring_n % MP5D_RING];
    hash = compute(frame, r->field);
    r->frame = frame; r->hash = hash; r->nfields = (uint16_t)N_FIELDS;
    s_ring_n++;
    if (s_enabled && (s_log || s_state)) {
        log_frame(frame, hash, r->field, 0);
        memcpy(s_prev_field, r->field, sizeof(uint32_t) * N_FIELDS); s_prev_valid = 1;
    }
    turn_changed = ((uint32_t)GwSystem.turnNo != s_last_turn) || (int)omcurovl != s_last_ovl || (int)omovlstat != s_last_ovlstat;
    if (turn_changed) {
        s_last_turn = GwSystem.turnNo; s_last_ovl = (int)omcurovl; s_last_ovlstat = (int)omovlstat;
        mp5net_digest_heavy(frame);
    }
    if (s_stats) {
        uint64_t d = now_ns() - t0;
        s_ns_sum += d; s_ns_n++; if (d > s_ns_max) s_ns_max = d;
    }
    return hash;
}

uint32_t mp5net_digest_heavy(uint32_t frame)
{
    static uint32_t tmp[MP5D_MAX_FIELDS];
    uint32_t h = compute(frame, tmp);
    h = hash_u32(mp5net_digest_hash(&GwCommon, (uint32_t)sizeof(GwCommon), HSEED), h);
    h = hash_u32(mp5net_audio_voices ? mp5net_audio_voices() : 0, h);
    h = hash_u32(HuTHPFrameGet ? (uint32_t)HuTHPFrameGet() : 0, h);
    if (s_heavy_n < 64) { s_heavy[s_heavy_n].frame = frame; s_heavy[s_heavy_n].hash = h; s_heavy[s_heavy_n].turn = GwSystem.turnNo; s_heavy[s_heavy_n].ovl = (int)omcurovl; s_heavy_n++; }
    else { memmove(&s_heavy[0], &s_heavy[1], 63 * sizeof(s_heavy[0])); s_heavy[63].frame = frame; s_heavy[63].hash = h; s_heavy[63].turn = GwSystem.turnNo; s_heavy[63].ovl = (int)omcurovl; }
    if (s_log) fprintf(s_log, "H %u %08x turn=%u ovl=%d\n", frame, h, (unsigned)GwSystem.turnNo, (int)omcurovl);
    return h;
}

const Mp5DigestFrame *mp5net_digest_last(void) { return s_ring_n ? &s_ring[(s_ring_n - 1) % MP5D_RING] : NULL; }
const Mp5DigestFrame *mp5net_digest_ring_get(uint32_t frame)
{
    uint32_t i, n = s_ring_n < MP5D_RING ? s_ring_n : MP5D_RING;
    for (i = 0; i < n; i++) { const Mp5DigestFrame *r = &s_ring[(s_ring_n - 1 - i) % MP5D_RING]; if (r->frame == frame) return r; }
    return NULL;
}
int mp5net_digest_first_diff(const Mp5DigestFrame *a, const Mp5DigestFrame *b)
{
    int i, n = a->nfields < b->nfields ? a->nfields : b->nfields;
    for (i = 0; i < n; i++) if (a->field[i] != b->field[i]) return i;
    return a->nfields != b->nfields ? n : -1;
}
void mp5net_digest_report(FILE *out)
{
    uint32_t i, n = s_ring_n < MP5D_RING ? s_ring_n : MP5D_RING;
    int k;
    for (i = 0; i < n; i++) { const Mp5DigestFrame *r = &s_ring[(s_ring_n - n + i) % MP5D_RING]; fprintf(out, "L %u %08x\n", r->frame, r->hash); }
    for (k = 0; k < s_heavy_n; k++) fprintf(out, "H %u %08x turn=%u ovl=%d\n", s_heavy[k].frame, s_heavy[k].hash, s_heavy[k].turn, s_heavy[k].ovl);
}

/* flush logs and print the cost; call at exit (host_main) */
void mp5net_digest_shutdown(void);
void mp5net_digest_shutdown(void)
{
    if (s_log) { fprintf(s_log, "# end frames=%u objman=%s max_objs=%u\n", (unsigned)s_ring_n, s_objman ? "yes" : "none", s_objs_seen_max); fclose(s_log); s_log = NULL; }
    if (s_state) { fclose(s_state); s_state = NULL; }
    if (s_stats && s_ns_n)
        fprintf(stderr, "[digest] cost: %llu frames, mean %llu ns, max %llu ns per frame (fields=%d, objman=%s, max live objects %u)\n",
                (unsigned long long)s_ns_n, (unsigned long long)(s_ns_sum / s_ns_n), (unsigned long long)s_ns_max, N_FIELDS, s_objman ? "yes" : "none", s_objs_seen_max);
}

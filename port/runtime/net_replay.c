/* MP5 multiplayer M0-3: record / replay of the four synced pad channels + the light digest (design: port/reports/mp-design.md 2.4).
 *
 *   MP5_NET_RECORD=<file>   every game frame, write what PADRead returned (the four PADStatus and the connected mask) and the light digest
 *                           of the frame (hash + the per-field hashes that changed since the last frame).
 *   MP5_NET_REPLAY=<file>   feed PADRead from the file (the pad script / real pads are ignored) and compare the digest of every frame with
 *                           the recorded one. Prints  "REPLAY OK (N frames)"  or  "REPLAY DIVERGED at frame N (field NAME ...)"  (exit status 1).
 *
 * The header stores the session-start settings the run was made with (the MP5_NET_DET*, MP5_CLOCK, MP5_TEST_TURNS ... environment of the
 * recording and an opaque session blob that the engine can fill: seed, epoch, packed GwCommon, seat map). The replay applies the environment
 * values that are NOT already set (so a perturbation run can override one, e.g. MP5_CLOCK) before the game starts, from a constructor.
 *
 * Frame k = the k-th PortFrameEnd. Entry k holds EVERY PADRead of that frame in order (the pad script advances inside the frame, so two reads of one
 * frame can differ: the replay returns the n-th recorded read for the n-th call, and repeats the last one for extra calls) and the digest
 * computed at its end. A frame without a PADRead has no pad data.
 *
 * Hooks: PADRead (vi_pad_host.c) calls mp5net_replay_pad(); PortFrameEnd (host_main.c) calls mp5net_replay_frame(frame, hash) right after
 * mp5net_digest_frame(). Host only (TARGET_PC); the Vita would call the same two functions from its own PADRead / PortFrameEnd.
 * File: little endian, struct bytes as built (32-bit x86 / ARM, same layout); the format is versioned (MP5R v1). */
#define _GNU_SOURCE
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <dolphin.h>
#include "host.h"
#include "../net/mp5net_digest.h"

#define NR_MAGIC 0x5235504du    /* "MP5R" */
#define NR_VERSION 2
#define NR_MAXF 512             /* >= MP5D_MAX_FIELDS */
#define NR_UNFINISHED 0xffffffffu

#ifdef MELEE_VITA_RELEASE   /* player build: no test hooks, no hook names in the binary (port/test_env.h) */
static const char *const k_env[] = { NULL };
#else
static const char *const k_env[] = { "MP5_NET_DET", "MP5_NET_DET_AT", "MP5_NET_DET_EPOCH", "MP5_NET_DET_LEN", "MP5_CLOCK", "MP5_TEST_TURNS",
                                     "MP5_PADS", "MP5_ASPECT", NULL };
#endif

static int s_mode;                 /* 0 off, 1 record, 2 replay */
static FILE *s_f;
static uint32_t s_frame;           /* PortFrameEnd calls so far */
static long s_nframes_off;         /* header offset of the frame count (record) */
static uint32_t s_nframes;         /* recorded (replay: from the header, or counted when unfinished) */
static int s_reported;
static uint8_t *s_blob; static uint32_t s_bloblen;
static uint32_t s_nfields, s_namehash;

/* the frame being run */
#define NR_MAXREADS 16          /* PADRead calls kept per frame (the game calls it twice or three times: pad.c, sreset.c; the pad script advances between them) */
typedef struct { u32 mask; PADStatus pad[PAD_CHANMAX]; } PadSet;
static PadSet s_cur[NR_MAXREADS]; static int s_ncur, s_ridx;   /* record: the PADReads of this frame in order; replay: those of the frame about to run (loaded one frame ahead) */
static uint32_t s_rec_hash; static uint32_t s_rec_field[NR_MAXF]; static int s_rec_valid;  /* replay: the loaded entry */
static uint32_t s_prev_field[NR_MAXF];                                                        /* record: the previous frame's field hashes */
static uint32_t s_rf[NR_MAXF];                                                                 /* replay: reconstructed recorded fields */
static long long s_pad_reads;

/* ---- helpers ---- */
static void put32(uint32_t v) { fwrite(&v, 4, 1, s_f); }
static int get32(uint32_t *v) { return fread(v, 4, 1, s_f) == 1; }
static uint32_t names_hash(uint32_t n) {
    uint32_t h = 2166136261u; int i;
    for (i = 0; i < (int)n; i++) { const char *s = mp5net_digest_field_name(i); while (s && *s) { h ^= (uint8_t)*s++; h *= 16777619u; } h ^= 0xff; h *= 16777619u; }
    return h;
}
static void fail(const char *msg) { fprintf(stderr, "[replay] %s\n", msg); fflush(stderr); _exit(2); }

/* ---- API for the engine / tests ---- */
int mp5net_replay_mode(void) { return s_mode; }
static void on_exit_report(void);
void mp5net_replay_header_set(const void *blob, uint32_t len) {   /* record: before the first frame ends; the blob is stored in the header */
    free(s_blob); s_blob = NULL; s_bloblen = 0;
    if (blob && len) {
        s_blob = malloc(len);
        if (s_blob) { memcpy(s_blob, blob, len); s_bloblen = len; }
    }
}
const void *mp5net_replay_header_get(uint32_t *len) { if (len) *len = s_bloblen; return s_blob; }   /* replay: what the recording stored */

static void write_header(void) {
    /* The field count is not known before the first digest; the header is written lazily at frame 1 (see record_frame). */
    char env[1024]; size_t n = 0; int i;
    env[0] = 0;
    for (i = 0; k_env[i]; i++) {
        const char *v = getenv(k_env[i]);
        if (v && *v && n + 1 < sizeof env) {
            int w = snprintf(env + n, sizeof env - n, "%s=%s\n", k_env[i], v);
            if (w > 0) n += (size_t)w < sizeof env - n ? (size_t)w : sizeof env - n - 1;
        }
    }
    put32(NR_MAGIC); put32(NR_VERSION); put32(sizeof(PADStatus)); put32(s_nfields); put32(s_namehash);
    s_nframes_off = ftell(s_f); put32(NR_UNFINISHED);
    put32((uint32_t)strlen(env)); fwrite(env, 1, strlen(env), s_f);
    put32(s_bloblen); if (s_bloblen) fwrite(s_blob, 1, s_bloblen, s_f);
}

static void finish_record(void) {
    if (!s_f) return;
    fflush(s_f);
    if (s_nframes_off) { fseek(s_f, s_nframes_off, SEEK_SET); put32(s_frame); }
    fclose(s_f); s_f = NULL;
    fprintf(stderr, "[replay] recorded %u frames\n", s_frame);
}

/* ---- replay: read one entry ---- */
static int load_entry(void) {
    uint8_t nreads; uint32_t mask, hash; uint16_t nch; uint32_t i;
    if (fread(&nreads, 1, 1, s_f) != 1 || nreads > NR_MAXREADS) return 0;
    s_ncur = nreads; s_ridx = 0;
    for (i = 0; i < nreads; i++) {
        if (!get32(&mask) || fread(s_cur[i].pad, sizeof(PADStatus), PAD_CHANMAX, s_f) != PAD_CHANMAX) return 0;
        s_cur[i].mask = mask;
    }
    if (!get32(&hash) || fread(&nch, 2, 1, s_f) != 1) return 0;
    for (i = 0; i < nch; i++) {
        uint16_t idx; uint32_t h;
        if (fread(&idx, 2, 1, s_f) != 1 || !get32(&h)) return 0;
        if (idx < NR_MAXF) s_rf[idx] = h;
    }
    s_rec_hash = hash; memcpy(s_rec_field, s_rf, sizeof s_rf); s_rec_valid = 1;
    return 1;
}

static void replay_end(const char *why) {
    if (s_reported) return;
    s_reported = 1;
    if (!why) fprintf(stderr, "REPLAY OK (%u frames)\n", s_frame);
    else fprintf(stderr, "%s\n", why);
    fflush(stderr);
}

static void on_exit_report(void) {
    if (s_mode == 1) finish_record();
    else if (s_mode == 2 && !s_reported) {
        char b[160]; snprintf(b, sizeof b, "REPLAY INCOMPLETE: stopped after %u of %u frames (no divergence so far)", s_frame, s_nframes);
        replay_end(b);
    }
}

/* ---- constructor: open the files, apply the recorded environment (before main, so before any lazily read getenv) ---- */
#ifndef MELEE_VITA_RELEASE   /* release: replay/record stay off (s_mode 0), the MP5_NET_* names are not compiled in */
__attribute__((constructor)) static void replay_ctor(void) {
    const char *rec = MP5_TEST_ENV("MP5_NET_RECORD"), *rep = MP5_TEST_ENV("MP5_NET_REPLAY");
    if (rec && *rec && rep && *rep) fail("MP5_NET_RECORD and MP5_NET_REPLAY are both set");
    if (rec && *rec) {
        s_f = fopen(rec, "wb"); if (!s_f) fail("cannot open MP5_NET_RECORD file");
        s_mode = 1; atexit(on_exit_report);
    } else if (rep && *rep) {
        uint32_t v, ps, elen, blen; char *env; char *p, *nl;
        s_f = fopen(rep, "rb"); if (!s_f) fail("cannot open MP5_NET_REPLAY file");
        if (!get32(&v) || v != NR_MAGIC) fail("not a MP5R replay file");
        if (!get32(&v) || v != NR_VERSION) fail("replay file version not supported");
        if (!get32(&ps) || ps != sizeof(PADStatus)) fail("PADStatus size differs from the recording");
        if (!get32(&s_nfields) || s_nfields > NR_MAXF || !get32(&s_namehash) || !get32(&s_nframes) || !get32(&elen) || elen > 65536) fail("bad replay header");
        env = malloc(elen + 1); if (!env || fread(env, 1, elen, s_f) != elen) fail("bad replay header (env)"); env[elen] = 0;
        if (!get32(&blen) || blen > (1u << 24)) fail("bad replay header (blob)");
        if (blen) { s_blob = malloc(blen); s_bloblen = blen; if (!s_blob || fread(s_blob, 1, blen, s_f) != blen) fail("bad replay header (blob data)"); }
        for (p = env; *p; p = nl ? nl + 1 : p + strlen(p)) {
            char *eq; nl = strchr(p, '\n'); if (nl) *nl = 0;
            eq = strchr(p, '=');
            if (eq) { *eq = 0; if (!getenv(p)) { setenv(p, eq + 1, 1); fprintf(stderr, "[replay] env from recording: %s=%s\n", p, eq + 1); } *eq = '='; }
            if (!nl) break;
        }
        free(env);
        if (s_nframes == NR_UNFINISHED) s_nframes = 0xffffffffu;   /* unfinished recording: run to the end of the data */
        s_mode = 2; atexit(on_exit_report);
        if (!load_entry()) fail("replay file has no frames");
        fprintf(stderr, "[replay] replaying %s (%u frames)\n", rep, s_nframes);
    }
}
#endif

/* ---- PADRead hook: record what the game got, or overwrite it with the recording. Returns the mask PADRead returns. ---- */
u32 mp5net_replay_pad(PADStatus *st, u32 mask) {
    if (s_mode == 1) {
        s_pad_reads++;
        if (s_ncur < NR_MAXREADS) { s_cur[s_ncur].mask = mask; memcpy(s_cur[s_ncur].pad, st, sizeof(PADStatus) * PAD_CHANMAX); s_ncur++; }
    } else if (s_mode == 2 && s_ncur) {
        const PadSet *p = &s_cur[s_ridx < s_ncur ? s_ridx : s_ncur - 1];
        s_ridx++;
        memcpy(st, p->pad, sizeof(PADStatus) * PAD_CHANMAX);
        mask = p->mask;
    }
    return mask;
}

/* ---- PortFrameEnd hook (after mp5net_digest_frame): frame = the frame number passed to the digest, hash = its return value ---- */
void mp5net_replay_frame(uint32_t frame, uint32_t hash) {
    const Mp5DigestFrame *d;
    int i;
    if (!s_mode) return;
    d = mp5net_digest_last();
    if (!d) fail("digest unavailable");
    s_frame++;
    if (s_mode == 1) {
        uint16_t nch = 0; uint16_t idx[NR_MAXF]; uint8_t nreads = (uint8_t)s_ncur;
        if (!s_nfields) {
            s_nfields = d->nfields; if (s_nfields > NR_MAXF) fail("digest has more fields than the replay format holds");
            s_namehash = names_hash(s_nfields); write_header();
        }
        for (i = 0; i < (int)s_nfields; i++) if (d->field[i] != s_prev_field[i]) idx[nch++] = (uint16_t)i;
        fwrite(&nreads, 1, 1, s_f);
        for (i = 0; i < s_ncur; i++) { put32(s_cur[i].mask); fwrite(s_cur[i].pad, sizeof(PADStatus), PAD_CHANMAX, s_f); }
        put32(hash); fwrite(&nch, 2, 1, s_f);
        for (i = 0; i < nch; i++) { fwrite(&idx[i], 2, 1, s_f); put32(d->field[idx[i]]); s_prev_field[idx[i]] = d->field[idx[i]]; }
        s_ncur = 0;
        (void) frame;
        return;
    }
    /* replay: compare, then load the next entry (its pads are needed by the next frame) */
    if (s_reported) return;
    if (d->nfields != s_nfields) {
        char b[200]; snprintf(b, sizeof b, "REPLAY DIVERGED at frame %u (digest layout differs: %u fields now, %u recorded)", frame, d->nfields, s_nfields);
        replay_end(b); mp5net_digest_shutdown(); _exit(1);
    }
    if (hash != s_rec_hash) {
        char b[900]; int n = 0, shown = 0, total = 0;
        int w = snprintf(b, sizeof b, "REPLAY DIVERGED at frame %u (field", frame);
        if (w > 0) n = w < (int)sizeof b ? w : (int)sizeof b - 1;
        for (i = 0; i < (int)s_nfields; i++) if (d->field[i] != s_rec_field[i]) {
            total++;
            if (shown < 6 && n + 1 < (int)sizeof b) {
                w = snprintf(b + n, sizeof b - (size_t)n, "%s %s", shown ? "," : "", mp5net_digest_field_name(i));
                if (w > 0) n += w < (int)sizeof b - n ? w : (int)sizeof b - n - 1;
                shown++;
            }
        }
        if (total > shown && n + 1 < (int)sizeof b) {
            w = snprintf(b + n, sizeof b - (size_t)n, " and %d more", total - shown);
            if (w > 0) n += w < (int)sizeof b - n ? w : (int)sizeof b - n - 1;
        }
        if (!total && n + 1 < (int)sizeof b) {
            w = snprintf(b + n, sizeof b - (size_t)n, " none: only the combined hash differs");
            if (w > 0) n += w < (int)sizeof b - n ? w : (int)sizeof b - n - 1;
        }
        if (n + 1 < (int)sizeof b) snprintf(b + n, sizeof b - (size_t)n, "; recorded hash %08x, now %08x)", s_rec_hash, hash);
        replay_end(b); mp5net_digest_shutdown(); _exit(1);
    }
    if (s_frame >= s_nframes) { replay_end(NULL); mp5net_digest_shutdown(); _exit(0); }
    if (!load_entry()) { s_nframes = s_frame; replay_end(NULL); mp5net_digest_shutdown(); _exit(0); }
}

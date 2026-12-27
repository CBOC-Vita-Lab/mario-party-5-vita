/* Mario Party 5 (PS Vita port) multiplayer: the state digest (desync detector). Design: port/reports/mp-design.md section 2.3.
 *
 * Two levels, both pure functions of game globals:
 *   light  - every frame: the game-visible simulation state (frame, overlay, counters, RNG states, the four pads as the game sees them,
 *            GwSystem, the four GwPlayer, and for every live object of the object manager its stat/mode/trans/rot/scale as raw bits)
 *   heavy  - at a turn / overlay change: the light digest + GwCommon (the session save copy) + MusyX voices + movie frame
 * The digest is a 32-bit hash made of per-FIELD hashes (a field = one GwPlayer member, one object slot, one counter ...). The fields are
 * what lets a log say WHICH state diverged, not only that one did.
 *
 * Env (all optional; nothing is written or checked unless set):
 *   MP5_NET_DIGEST_LOG=<file>    one text line per frame ("L <frame> <hash>"), changed-field lines ("D ...") and heavy lines ("H ...")
 *   MP5_NET_STATE_LOG=<file>     raw field bytes of every field that changed (block buffered), to read the first differing value
 *   MP5_NET_DIGEST_STATS=1       print the cost of the digest (ns per frame: mean, max) at exit
 *   MP5_TEST_DESYNC_AT=<frame>[:<target>]  test hook: flip one byte of game state before the digest of that frame. target is one of
 *                                coin0..coin3 (default coin0), turn, mgno, frand (the RNG state), bonus. The log says what was poked.
 * Tool: port/net/mp5net_digest_diff.py A.log B.log  names the first differing frame and the fields.
 * Hooks: call mp5net_digest_frame() once per frame at the end of the frame (host: PortFrameEnd; Vita: vita_main.c PortFrameEnd). The object
 * manager is not reachable from outside src/game, so omInitObjMan (TARGET_PC) should call mp5net_digest_objman_set(objMan); without it
 * the digest still covers everything else and logs "objman=none".
 * Portable C: builds for the host (x86-32) and the Vita.  TARGET_PC / TARGET_VITA only. */
#ifndef MP5NET_DIGEST_H
#define MP5NET_DIGEST_H

#include <stdio.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MP5D_MAX_OBJ 384          /* object slots hashed individually (more live objects fold into one overflow field) */
#define MP5D_MAX_FIELDS 512       /* fixed fields (about 130) + object slots + overflow */
#define MP5D_RING 64              /* light digests kept for a desync report (design 2.3) */

typedef struct Mp5DigestFrame {
    uint32_t frame;
    uint32_t hash;                           /* the digest: combined over all fields */
    uint16_t nfields;                        /* valid entries of field[] */
    uint32_t field[MP5D_MAX_FIELDS];         /* per-field hashes */
} Mp5DigestFrame;

/* Lazy init from the environment; safe to call repeatedly. Returns 1 when anything (log, stats, poke) is enabled. */
int mp5net_digest_init(void);

/* Compute the light digest of the frame that just ended (and the heavy one when the turn / overlay changed). Returns the light hash.
 * Cost is a few microseconds on the host; measure with MP5_NET_DIGEST_STATS=1. */
uint32_t mp5net_digest_frame(uint32_t frame);
/* The heavy digest of the current state (computed on demand, e.g. at a turn boundary). */
uint32_t mp5net_digest_heavy(uint32_t frame);

/* The newest light digest and its per-field hashes (valid until the next call of mp5net_digest_frame). */
const Mp5DigestFrame *mp5net_digest_last(void);
/* A frame from the ring of the last MP5D_RING frames, or NULL. */
const Mp5DigestFrame *mp5net_digest_ring_get(uint32_t frame);
/* Name of a field index ("GwPlayer[1].coin", "obj[12]", "frand"). */
const char *mp5net_digest_field_name(int idx);
/* First field whose hash differs, or -1. Compares min(a->nfields, b->nfields) plus a nfields mismatch (returns the first extra index). */
int mp5net_digest_first_diff(const Mp5DigestFrame *a, const Mp5DigestFrame *b);
/* Desync report body: the last MP5D_RING light digests and all heavy ones, one per line, no names, no addresses. */
void mp5net_digest_report(FILE *out);

/* The object manager whose live objects are hashed (NULL = none). Set from omInitObjMan, cleared in omDestroyObjMan. */
void mp5net_digest_objman_set(void *objman);

/* Flush the logs and print the cost line (MP5_NET_DIGEST_STATS). Call once at exit. */
void mp5net_digest_shutdown(void);

/* Building block, exposed for tests and the engine: hash of n bytes continuing from seed. */
uint32_t mp5net_digest_hash(const void *p, uint32_t n, uint32_t seed);

#ifdef __cplusplus
}
#endif
#endif

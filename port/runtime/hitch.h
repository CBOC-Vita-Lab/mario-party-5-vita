/* One log line for every game step that takes too long, with where the time went (game thread only).
 * MP5_HITCH_MS: threshold in ms (config.txt on the Vita, environment on the host); default 50, 0 = off. */
#ifndef MP5_HITCH_H
#define MP5_HITCH_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { MP5_HC_DVD, MP5_HC_DECODE, MP5_HC_MODEL, MP5_HC_SPRITE, MP5_HC_SOUND, MP5_HC_CARD, MP5_HC_LOG, MP5_HC_N };

#ifdef MP5_NO_HITCH   /* stand-alone host tests of one runtime file */
static inline uint64_t mp5_hitch_t0(void) { return 0; }
static inline void mp5_hitch_add(int cat, uint64_t t0, unsigned bytes) { (void)cat; (void)t0; (void)bytes; }
#else
uint64_t mp5_hitch_t0(void);                                     /* microseconds */
void mp5_hitch_add(int cat, uint64_t t0, unsigned bytes);        /* any thread; counted on the game thread only */
#endif
void mp5_hitch_step_end(void);                                   /* the game has finished a step (before the vblank wait) */
void mp5_hitch_step_begin(void);                                 /* the next step starts (after the wait) */

#ifdef __cplusplus
}
#endif
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* C heap exhaustion: give memory back and retry; when operator new still cannot be served, an "Out of memory" screen and a log instead of
 * std::terminate.  Also the "[mem]" log line. */
#ifndef MP5_VITA_OOM_H
#define MP5_VITA_OOM_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void mp5_oom_init(void);               /* once in main: the two reserves and the new handler */
int mp5_oom_relief(size_t want);       /* from the malloc wraps after a failure: 1 = something was freed, try again */
void mp5_mem_tick(long long frame, const char* scene, int force);   /* game thread: samples the heap, logs "[mem]" lines */
void mp5_heap_numbers(unsigned* used_kib, unsigned* free_kib);      /* C heap; no allocation */
#ifdef __cplusplus
}
#endif
#endif

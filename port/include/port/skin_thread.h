/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The skinning helper thread (port/runtime/skin_thread.c).  It runs the vertex pass of src/game/EnvelopeExec.c while the game thread
 * goes on; the job queue is there.  On the console the thread exists only when the fourth core is proven (else skinning stays in
 * place).  Switch: MP5_SKIN_WORKER (console: default 1, 0 off; host test exe: default 0). */
#ifndef PORT_SKIN_THREAD_H
#define PORT_SKIN_THREAD_H

int SkinThreadStart(void (*drain)(void));  /* 1 = a worker runs drain() after each kick; asked once, the answer is remembered */
void SkinThreadKick(void);
void SkinThreadNap(void);                  /* a few tens of microseconds, for the rare waits */
unsigned SkinThreadUs(void);               /* free-running microseconds, for the statistics */
/* "[skin] N frames: ..." : passes queued, passes the game thread ran itself at a join, joins that had to wait and for how long, and the
 * time all the passes took (on whichever thread ran them) */
void SkinThreadLog(unsigned frames, unsigned jobs, unsigned byGame, unsigned waits, unsigned waitUs, unsigned passUs);
/* "[skin] verify: ..." (MP5_SKIN_VERIFY=1): passes checked, how much output, bytes that differ from the in-place pass */
void SkinThreadLogVerify(unsigned jobs, unsigned kb, unsigned badBytes);

void SettleThreadLog(const char *line); /* "[settle] ..." (hsfman.c, MP5_PERF) */

#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* P10 test hooks: in-app screenshots on a schedule and the [mark] line contract of the hardware harness.
 *
 * Shots (test builds only):  config.txt  shot_at_s=30,90   -> ux0:data/mp5/shots/shot-30.ppm, shot-90.ppm (binary PPM, P6, the last presented picture,
 * written at the first frame end after that many seconds since the first game frame). Release builds (MELEE_VITA_RELEASE) compile none of it: no
 * code, no "shot_at_s" string (release_check_elf.py forbids it), and mp5_shots_frame() is an empty inline.
 * MP5_PIC_CHECK=<seconds> (same builds): a "[pic]" line about the newest picture every N seconds, with BLACK / UNIFORM / same-as-before warnings.
 *
 * Marks (every build, tiny): melee_vita_mark("script finished") writes the log line  "[mark] script finished t=<s> frame=<n>".
 * Contract with port/vita/tools/hwtest (mp5_perfsum.py markers mark_*): the names are
 *   "script finished"   the pad script ran to its end         (set from the "[pad] ... script finished" stderr line by mp5_mark_from_stderr)
 *   "warp reached"      the autoboot / MP5_WARP target is on screen (vita_warp.c calls melee_vita_mark; its "[warp] reached" stderr line is mapped too)
 *   "shot <file>"       a shot was written;  "shot failed <file>"  it could not be
 */
#ifndef MP5_VITA_SHOTS_H
#define MP5_VITA_SHOTS_H

#ifdef __cplusplus
extern "C" {
#endif

void melee_vita_mark(const char* name);          /* "[mark] <name> t=<s> frame=<n>" */
void mp5_mark_from_stderr(const char* line);     /* maps the runtime's stderr lines (script finished, warp reached) to marks; other lines are ignored */
void mp5_marks_set_frame(long long frame);       /* PortFrameEnd keeps the frame number for the mark lines */

#ifndef MELEE_VITA_RELEASE
void mp5_shots_frame(void);                      /* once per frame, from PortFrameEnd (reads config on the first call) */
/* test entry points (the host test drives these with its own clock and picture) */
int  mp5_shots_parse(const char* list, int* out, int max);   /* "30,90" -> {30,90}; returns the count (bad / negative / duplicate entries skipped) */
void mp5_shots_poll(double seconds);
void mp5_pic_report(const unsigned* abgr, int w, int h, int stridePx, double seconds, long long frame);
int  mp5_shots_write_ppm(const char* path, const unsigned char* rgba_top_first, int w, int h);   /* 0 = ok */
#else
static inline void mp5_shots_frame(void) {}
#endif

#ifdef __cplusplus
}
#endif
#endif

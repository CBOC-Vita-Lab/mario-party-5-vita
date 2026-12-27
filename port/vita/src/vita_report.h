/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Problem report from the console (P6).  Collects what a report holds (the end of log.txt and log.txt.prev, the last crash log, the build id, the Settings,
 * the scene's overlay name, the player name), scrubs it (vita_report_core.h), and either sends it or keeps it on the memory card until Online is available:
 *
 *   ux0:data/mp5/reports/q0.rep .. q7.rep   at most 8 waiting reports (the oldest is replaced by a ninth); one file each; written with the safe replace.
 *
 * Nothing is ever sent without the player pressing A on "Send" (net/ui/report_page.c) or the player's choice on the freeze / crash screen; the one exception
 * would be a documented auto report, and there is none.  Sending needs MP5_REPORT_ONLINE_LIVE (the same switch as the hub's Online row: "Coming soon" until
 * the service is deployed) AND a signed-in Online account.  Until then every report is simply queued, and the screens say so.
 * Host tests build this file with -DMP5_REPORT_HOST (no Vita calls) and -DMP5_REPORT_ONLINE_LIVE=1. */
#ifndef MP5_VITA_REPORT_H
#define MP5_VITA_REPORT_H
#ifdef __cplusplus
extern "C" {
#endif

#ifndef MP5_REPORT_ONLINE_LIVE
#define MP5_REPORT_ONLINE_LIVE 0   /* 1 together with the hub's ROW_ONLINE once mp5.psvita.dev is deployed (DEPLOY-REQUEST.md) */
#endif

/* kinds: what started the report (also a line in the report's events) */
#define MP5_REPORT_MANUAL "manual"   /* Settings > Send a problem report */
#define MP5_REPORT_FREEZE "freeze"   /* the freeze button's screen */
#define MP5_REPORT_FATAL  "fatal"    /* the game stopped with an error screen */
#define MP5_REPORT_STUCK  "stuck"    /* start-up or loading made no progress */

/* Folder for the queue (default MELEE_HD_ROOT "/reports"); tests only. */
void mp5_report_set_dir(const char* dir);
/* Collects, scrubs and writes a report into the queue.  note may be NULL or "" (cut to 400 characters).  1 = saved on the memory card, 0 = the card refused it
 * (mp5_report_error() says why).  Safe to call from the screen thread of a hung game: no game state, no network. */
int mp5_report_queue(const char* kind, const char* note);
int mp5_report_pending(void);              /* reports waiting in the queue */
int mp5_report_online_ready(void);         /* 1 when a waiting report can go now (service live, account signed in, service answering) */
int mp5_report_online_live(void);          /* MP5_REPORT_ONLINE_LIVE: 0 = "Online is not available yet" */
void mp5_report_pump(void);                /* once per frame (cheap; does nothing while the queue is empty or Online is not live): sends the oldest waiting report */
int mp5_report_sent(void);                 /* reports sent in this run */
const char* mp5_report_error(void);        /* a sentence for the player: the last queue / send problem, or "" */
/* one line of the "what is sent" list for the report page (i = 0..; 0 when no more); the same list is in PRIVACY.md */
int mp5_report_what_line(int i, char* out, int n);
/* The player's own words for the note, from the keyboard (net/vendor/vlink/np_keyboard.h) when it is available; the report page uses these */
#ifdef __cplusplus
}
#endif
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* "Send a problem report" page (P6), game-styled like vita/src/ui/settings_page.c.  Opened from Settings (last tab) and, as a queue-only report, from the
 * freeze and crash screens (vita_report.h).  A note from the Vita keyboard (when the system keyboard is available) or a preset line; "Send report" saves the
 * report on the memory card and sends it when Online is available.  Nothing leaves the console without the player pressing A on "Send report". */
#ifndef MP5_REPORT_PAGE_H
#define MP5_REPORT_PAGE_H
#ifdef __cplusplus
extern "C" {
#endif
/* Opens the page and returns when the player leaves it.  Call from a Hudson process (it sleeps with HuPrcVSleep). */
void mp5_report_page_run(void);
#ifdef __cplusplus
}
#endif
#endif

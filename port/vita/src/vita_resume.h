/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Suspend / resume hook list: port/net, the card layer and anything else that must act around a console sleep registers here.
 * Implemented in vita_power.c (host test: port/vita/tests/power_test.c with stubbed kernel calls).
 *   on_suspend: runs INSIDE Sony's power callback: callback-safe only (atomics, actuator / flag writes; no stdio, no logging, no locks that can block long).
 *   on_resume : runs on the power thread (mp5_power), once per genuine system resume (RESUMING / RESUME / AFTER_SYSTEM_RESUME coalesced inside 1.5 s, or a
 *               silent standby gap); may log and take locks.  `epoch` = the system-resume epoch after this resume.
 * Registration is not thread-safe against a running callback: register at boot (before mp5_power_start returns is not required, but before gameplay). */
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define MP5_RESUME_MAX_HOOKS 8
typedef void (*mp5_suspend_fn)(void* user);
typedef void (*mp5_resume_fn)(void* user, uint32_t epoch);
/* either function may be NULL; returns 0, or -1 when the list is full */
int mp5_resume_register(mp5_suspend_fn on_suspend, mp5_resume_fn on_resume, void* user);
uint32_t mp5_resume_epoch(void);       /* genuine system resumes so far (sleep, silent standby) */
uint32_t mp5_app_resume_epoch(void);   /* system resumes + plain PS-button app resumes */
#ifdef __cplusplus
}
#endif

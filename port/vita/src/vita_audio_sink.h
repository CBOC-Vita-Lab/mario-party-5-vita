/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "audio/port_audio.h"
#ifdef __cplusplus
extern "C" {
#endif
/* select with port_audio_set_sink(&s) before the first AIInit (vita_main.c does) */
port_audio_sink port_vita_audio_sink(void);
/* sleep / resume (vita_power.c): the SceAudio port is dead after a system resume.  request_reopen: the audio thread releases and reopens its port at the next
 * grain (callable from any thread, counts requests); on_app_resume: plain PS-button return, the port survives, only logged.  Both are safe before the sink is open. */
void mp5_vita_audio_request_reopen(void);
void mp5_vita_audio_on_app_resume(void);
#ifdef __cplusplus
}
#endif

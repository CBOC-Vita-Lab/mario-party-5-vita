/* SPDX-License-Identifier: GPL-3.0-or-later */
/* In-game ping display (P12b; Melee HD's online ROADMAP "ping HUD").  A small readout in the top right corner while a Same Wi-Fi / online party runs:
 *     (dot) 42 ms            dot: green stable, yellow warning, orange stalling, red reconnecting
 *     Direct  delay 3        second line: path (Direct / Internet / Relay / Nearby) and the input delay in frames (the second line is optional)
 * Like stall_overlay.c it is only PIXELS: mp5_ping_draw() composites onto an RGBA frame or a transparent overlay buffer.  The pure part (smoothing,
 * model, drawing) has no engine dependency and is what the host test drives; the engine glue (mp5_ping_poll) is compiled only with -DMP5_PING_NET.
 * The Settings row is MP5S_PING (Picture page, "Ping Display"); the glue reads it through mp5s_ping_hud(). */
#ifndef MP5_PING_HUD_H
#define MP5_PING_HUD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mp5PingIn {
    int rtt_ms;          /* worst round trip to another console; < 0 = not measured yet */
    int jitter_ms;
    int loss_permille;
    int quality;         /* Mp5netStats.quality: 0 stable, 1 warning, 2 stalling, 3 reconnecting */
    int path_kind;       /* Mp5netConsoleInfo.path_kind: 0 unknown, 1 LAN/direct, 2 internet P2P, 3 relay, 4 ad hoc */
    int delay_frames;    /* the input delay in use */
    int now_ms;          /* a monotonic clock, for the smoothing and the update rate */
} Mp5PingIn;

typedef struct Mp5PingModel {
    int visible;
    int rtt_ms;          /* smoothed; -1 = unknown */
    int quality;
    char line1[24];      /* "42 ms" or "-- ms" */
    char line2[40];      /* "Direct  delay 3" */
} Mp5PingModel;

/* Forgets the smoothing (call when a session starts). */
void mp5_ping_reset(void);
/* Updates the model from the stats.  enabled = the Settings row.  The shown number follows the real one with a smoothing of about 1 s and changes at most twice a second. */
void mp5_ping_update(const Mp5PingIn* in, int enabled, Mp5PingModel* out);
/* Composites the readout onto an RGBA8 buffer (R,G,B,A per pixel, row stride in bytes), designed for 960x544 and scaled by w / 960.  Nothing when !m->visible. */
void mp5_ping_draw(const Mp5PingModel* m, uint8_t* rgba, int w, int h, int stride);

#ifdef MP5_PING_NET
/* Engine glue: call once per displayed frame while a session runs (from the game's per-frame hook, not from inside the lockstep wait).  Fills *out from
 * mp5net_stats / mp5net_console_info and mp5s_ping_hud(); returns out->visible. */
int mp5_ping_poll(int now_ms, Mp5PingModel* out);
#endif

#ifdef __cplusplus
}
#endif
#endif

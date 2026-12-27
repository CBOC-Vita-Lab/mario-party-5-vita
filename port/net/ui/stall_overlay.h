/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Stall banner + Leave (M2-3).  Lockstep waits for every console's input; while it waits the engine calls on_stall about every 16 ms from inside
 * mp5net_tick_begin.  This module turns that into what the player sees and does (design: port/reports/mp-design.md sections 4.1 and 7, Melee audit B11):
 *   500 ms   "Waiting for KIRA..."                                  (a slow load or a hiccup; nothing else yet)
 *   1.5 s    "KIRA's connection was lost." + "Waiting 18 s" + a bar  (the engine says the console is silent; the drop to CPU is 20 s after its last packet)
 *   3 s      the Leave prompt appears: [Vita glyph of GameCube B] Leave  (press B or Start, or hold either for 1 s)
 *   drop     a short notice "KIRA left. A computer player takes over."
 * The banner is only PIXELS: mp5_stall_draw() composites it onto an RGBA frame buffer (the last game frame, or a transparent overlay buffer the Vita
 * present uploads as one texture).  It never calls the game, GX or any game state.  The pure part (model, Leave decision, drawing) has no game or
 * engine dependency and is what the host test drives (port/net/tests/stall_overlay_test.c); the engine glue (mp5_stall_on_stall) is compiled only
 * with -DMP5_STALL_NET.
 * Present path (Vita): see port/reports/mp_m2_3.md "Vita present note". */
#ifndef MP5_STALL_OVERLAY_H
#define MP5_STALL_OVERLAY_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MP5_STALL_SHOW_MS 500    /* banner appears */
#define MP5_STALL_LOST_MS 1500   /* "connection was lost" + countdown (when the engine reports the console silent) */
#define MP5_STALL_LEAVE_MS 3000  /* Leave offered */
#define MP5_STALL_HOLD_MS 1000   /* holding B / Start this long also leaves */

/* GameCube pad button bits (the game's PAD_BUTTON_*) */
#define MP5_STALL_PAD_A 0x0100
#define MP5_STALL_PAD_B 0x0200
#define MP5_STALL_PAD_START 0x1000

typedef struct Mp5StallIn {
    int stalled_ms;      /* how long this wait has lasted (the engine's on_stall argument) */
    int reconnecting;    /* 1 = the engine flagged a console silent (state RECONNECTING, about 1.5 s of silence) */
    const char* name;    /* name of the console we wait for (NULL: "a player") */
    int silent_ms;       /* time since that console's last packet; < 0 = unknown (stalled_ms is used) */
    int drop_ms;         /* silence that turns it into a CPU (20000) */
    unsigned buttons;    /* GameCube pad bits held right now by this console's seats (OR of its local pads) */
} Mp5StallIn;

typedef struct Mp5StallModel {
    int visible;         /* draw the banner */
    int stage;           /* 0 none, 1 waiting, 2 connection lost */
    char title[96];
    char sub[96];
    int drop_left_ms;    /* stage 2: time until the CPU takeover, else -1 */
    int drop_total_ms;
    int leave_offered;
    int hold_ms;         /* how long B / Start has been held (Leave prompt progress), 0..MP5_STALL_HOLD_MS */
    int leave_vs;        /* VS_* id of the Vita control that plays GameCube B (glyph on the prompt) */
    int offer;           /* the rejoin window: [accept glyph] "Rejoin the party"   [leave glyph] "Leave" (mp5_stall_rejoin_update, M5-4) */
    int accept_vs;       /* VS_* id of the Vita control that plays GameCube A (the offer's first prompt) */
    int toast;           /* a "left" notice is up */
    char toast_text[96];
    unsigned stalled_ms; /* for the animation */
} Mp5StallModel;

/* Clears the Leave state and any banner.  Call when a session starts and when a wait ends. */
void mp5_stall_reset(void);
/* Which Vita control the Leave prompt shows (controls_layout.h VS_* of GCB_B under the current layout); default Circle. */
void mp5_stall_set_leave_glyph(int vs);
/* One call per on_stall tick.  Fills *out; returns 1 when the player chose Leave on this tick (the caller then calls mp5net_leave()). */
int mp5_stall_update(const Mp5StallIn* in, Mp5StallModel* out);
/* The wait ended (input arrived / session over): hides the banner; the next wait starts from zero. */
void mp5_stall_end(void);
/* "KIRA left. A computer player takes over." for toast_ms, drawn by the next mp5_stall_draw (model->toast).  Call on MP5NET_EV_PEER_DROPPED. */
void mp5_stall_toast(const char* name, int now_ms, int toast_ms);
/* Advances the toast clock and fills the model's toast fields without a stall (used on normal frames after a drop). */
void mp5_stall_toast_tick(int now_ms, Mp5StallModel* out);
/* "KIRA is back." for toast_ms: the short banner the other consoles see when a dropped player rejoined (M5-4). */
void mp5_stall_toast_back(const char* name, int now_ms, int toast_ms);
/* Which Vita control the Rejoin prompt shows (GameCube A under the current layout); default Cross. */
void mp5_stall_set_accept_glyph(int vs);
/* The rejoin window on the console that was dropped (M5-4), in the game's window style:
 *   waiting = 0   "Connection lost" / "A computer player is playing for you."   [A] Rejoin the party   [B] Leave
 *   waiting = 1   "Rejoining the party" / "You join at the start of the next turn."  (dots)               [B] Leave
 * One call per frame (it gets the pad bits held right now, edge detection inside).  Returns 0 nothing yet, 1 the player chose Rejoin (A), 2 chose Leave
 * (B or Start).  Press edges only: a button held when the window opens does nothing.  mp5_stall_rejoin_reset() when the window opens or closes. */
int mp5_stall_rejoin_update(int waiting, int shown_ms, unsigned buttons, Mp5StallModel* out);
void mp5_stall_rejoin_reset(void);
/* The same toast with other wording (host change, back in sync, a player is back). */
void mp5_stall_toast_text(const char* text, int now_ms, int toast_ms);
/* A banner with its own wording and no Leave prompt (the resync wait). */
void mp5_stall_message(const char* title, const char* sub, int stalled_ms, Mp5StallModel* out);

/* Composites the banner (dim + panel + text + prompt glyph) onto an RGBA8 buffer, bytes R,G,B,A per pixel, row stride in bytes.  The layout is
 * designed for 960x544 and scales with width / 960.  Source-over, so the buffer may be an opaque game frame (dim applied to it) or a transparent
 * overlay (the result is a straight-alpha picture to blend over the screen). Draws nothing when !m->visible && !m->toast. */
void mp5_stall_draw(const Mp5StallModel* m, uint8_t* rgba, int w, int h, int stride);

#ifdef MP5_STALL_NET
/* Engine glue: pass as Mp5netCallbacks.on_stall.  ud unused.  Reads the pad through mp5_stall_pad_source, finds the silent console through
 * mp5net_console_info, calls mp5net_leave() on Leave, and (on the Vita) asks the present layer to redraw the last frame with the overlay. */
void mp5_stall_on_stall(int stalled_ms, void* ud);
/* Mp5netCallbacks.on_event forwarder: call from the game's on_event for MP5NET_EV_PEER_DROPPED (toast) and state changes (reset). */
void mp5_stall_on_event(int event, int arg);
/* The game hook sets how the local pad is read inside a stall (it must NOT consume the lockstep-fed pads): returns GameCube button bits. */
void mp5_stall_set_pad_source(unsigned (*fn)(void));
/* Present hook (set by the present layer, Vita or host): called after the model changed, with the model to draw.  NULL = none. */
void mp5_stall_set_present(void (*fn)(const Mp5StallModel* m));
#endif

#ifdef __cplusplus
}
#endif
#endif

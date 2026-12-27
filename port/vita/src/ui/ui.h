/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Mario Party 5 Vita port: boot / loading / first-run / error screens and the title-art worker (task V2a).
 *
 * The screens are a small standalone drawer that runs BEFORE the game renderer: two CDRAM framebuffers shown with sceDisplaySetFrameBuf from
 * their own thread (the Melee HD / Strikers model), so they work before vitaGL / GXM exist and while shaders compile.  The renderer's present
 * hook asks mp5_ui_present_filter() for every game picture and drops it while the screen owns the display.  All calls are safe to make when the
 * UI is off (config MP5_BOOTUI=0) or on the host (empty inline functions), so platform code calls them unconditionally.
 *
 * Where V1 (the platform owner) calls these, in order:
 *   vita_main.c  main():  after melee_cores_init()          mp5_ui_start();                 (the loading screen is up from here)
 *                         after mp5_config_load/clocks      mp5_ui_stage(MP5_UI_STAGE_DISC);
 *                         instead of find_disc() + exit     if (mp5_ui_firstrun_check()) exit;     (disc / libshacccg / save-folder screens)
 *                         after the disc is mounted         mp5_ui_load_banner();           (opening.bnr; for an ISO call mp5_ui_set_banner_bytes)
 *                         before game_main()                mp5_ui_stage(MP5_UI_STAGE_GAME);
 *   renderer     (vgx_host_vita_mp5.cpp)  at the start of mp5_gxm_init / vitaGL init   mp5_ui_stage(MP5_UI_STAGE_GRAPHICS);
 *                every shader compile                      mp5_ui_shader_compiled(total_so_far);
 *                the present hook, before the blit/swap    if (mp5_ui_present_filter()) return;   (1 = the screen owns: drop the picture)
 *   game         first frame of the first real scene       mp5_ui_game_ready();           (e.g. PortFrameEnd on frame 1, or the title/boot scene entry)
 *                every scene change                        mp5_titleart_scene(MP5_TITLEART_SCENE_TITLE or _OTHER);   (HuPrc scene hook: the title scene is "up")
 *                a board/minigame frame loop starts/ends   mp5_ui_scene(1 / 0);          (no stall screens while a minigame/board runs its own loop)
 *   OSPanic / OSFatal wrap                                  mp5_ui_fatal(message);
 *   exit path                                               mp5_ui_shutdown();
 * Config (ux0:data/mp5/config.txt): MP5_BOOTUI=0 off, MP5_BOOT_HINT=<s>, MP5_BOOTUI_STALL=0|1, MP5_BOOTUI_STALL_MS, MP5_TITLEART=0|1|2, MP5_ART_SOURCE=capture|banner|generic. */
#ifndef MP5_VITA_UI_H
#define MP5_VITA_UI_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Values of BootUiStage (boot.h): the progress bar walks through them and never goes back. */
enum {
    MP5_UI_STAGE_START = 0,
    MP5_UI_STAGE_DISC = 1,       /* mounting the disc */
    MP5_UI_STAGE_GRAPHICS = 2,   /* GXM / vitaGL start, shader pack */
    MP5_UI_STAGE_SHADERS = 3,    /* compiling shaders the pack does not have */
    MP5_UI_STAGE_GAME = 4,       /* the game's own start-up (game_main) */
    MP5_UI_STAGE_FILES = 5,
    MP5_UI_STAGE_READY = 6
};

/* GameScene hook values for mp5_titleart_scene. */
#define MP5_TITLEART_SCENE_OTHER 0
#define MP5_TITLEART_SCENE_TITLE 1   /* the title logo stands still (port/title_hook.h) */

/* Where the home-screen / LiveArea / loading art comes from (config MP5_ART_SOURCE; default capture):
 *   capture  the player's own title screen, captured once at run time (existing installs, and any player's own copy)
 *   banner   the disc's opening.bnr logo on the generic plate (no capture, nothing of the game's scenes is stored)
 *   generic  the shipped generic art only (public builds' default look); never writes the LiveArea files */
typedef enum Mp5ArtSource { MP5_ART_CAPTURE = 0, MP5_ART_BANNER = 1, MP5_ART_GENERIC = 2 } Mp5ArtSource;
int mp5_ui_art_source(void);

#if defined(__vita__)
void mp5_ui_start(void);                              /* first thing after melee_cores_init(): display buffers + thread; the loading screen is up from here */
void mp5_ui_stage(int stage);                         /* MP5_UI_STAGE_* (never backwards) */
void mp5_ui_fraction(float f);                        /* honest fraction (0..1) of the current stage (e.g. files read) */
void mp5_ui_activity(void);                           /* P5: something moved (a disc read, a frame): restarts the "no progress" clocks of the loading screen */
void mp5_ui_shader_compiled(unsigned total);          /* libshacccg compiled one more shader (count so far) */
void mp5_ui_game_ready(void);                         /* the game draws its own pictures: finish the loading screen (bar to the end, fade, hand over) */
int mp5_ui_present_filter(void);                      /* per game picture: 1 = the screen still owns the display, drop the picture; also frees the buffers when done */
int mp5_ui_owned(void);
int mp5_ui_can_prompt(void);                          /* P5: 1 while the screen thread runs (an error screen can be raised from any thread) */
void mp5_ui_scene(int in_game_loop);                  /* 1 while a board / minigame frame loop runs: no stall screens then */
int mp5_ui_error(int err, const char* detail, int can_continue);   /* modal; 1 = continue, 0 = exit, -1 = UI unavailable/shut down (BootUiErr in boot.h) */
void mp5_ui_fatal(const char* message);               /* OSPanic / out of memory: shows the screen, returns when dismissed (the caller exits) */
void mp5_ui_set_banner_bytes(const unsigned char* bytes, unsigned size);   /* the disc's opening.bnr (BNR1/BNR2), e.g. read from an ISO */
void mp5_ui_load_banner(void);                        /* reads opening.bnr from the extracted disc folder found by the probe */
void mp5_ui_shutdown(void);                           /* exit: stop the thread, then free the buffers */

/* First-run checks (firstrun.c).  Shows the error screen itself and returns 1 when the game cannot start (the caller exits the process), else 0.
 * disc: none / not GP5E01 / incomplete ISO (exit); libshacccg.suprx missing and no shader pack (offers Continue); save folder not writable (Continue). */
int mp5_ui_firstrun_check(void);
const char* mp5_ui_disc_root(void);                   /* extracted-disc folder the probe found (sys/ + files/), or NULL (ISO only / none) */
const char* mp5_ui_disc_image(void);                  /* the disc dump file the probe chose (ISO, RVZ, GCZ ...), or NULL */
/* Probes without side effects: 0 = fine, else a BootUiErr with a short detail line. */
int mp5_ui_probe_disc(char* detail, size_t cap);
int mp5_ui_probe_save(char* detail, size_t cap);
int mp5_ui_probe_compiler(char* detail, size_t cap);

/* Title-art worker (boot_titleart.cpp): captures the title screen, writes ur0:appmeta/<TITLEID>/{icon0.png,livearea/contents/{bg0,startup}.png}. */
void mp5_titleart_start(void);
void mp5_titleart_scene(int scene_kind);
void mp5_titleart_set_blocked(int blocked);
int mp5_titleart_wanted(void);                        /* 1 while a capture of the title without "PRESS START" is wanted */
int mp5_titleart_ready(void);
const unsigned char* mp5_titleart_backdrop(int* width, int* height);
unsigned mp5_titleart_backdrop_dim(unsigned screen_row);
#else
static inline void mp5_ui_start(void) {}
static inline void mp5_ui_stage(int s) { (void) s; }
static inline void mp5_ui_fraction(float f) { (void) f; }
static inline void mp5_ui_shader_compiled(unsigned t) { (void) t; }
static inline void mp5_ui_game_ready(void) {}
static inline int mp5_ui_present_filter(void) { return 0; }
static inline int mp5_ui_owned(void) { return 0; }
static inline void mp5_ui_scene(int g) { (void) g; }
static inline int mp5_ui_error(int e, const char* d, int c) { (void) e; (void) d; return c ? 1 : 0; }
static inline void mp5_ui_fatal(const char* m) { (void) m; }
static inline void mp5_ui_set_banner_bytes(const unsigned char* b, unsigned n) { (void) b; (void) n; }
static inline void mp5_ui_load_banner(void) {}
static inline void mp5_ui_shutdown(void) {}
static inline int mp5_ui_firstrun_check(void) { return 0; }
static inline const char* mp5_ui_disc_root(void) { return 0; }
static inline const char* mp5_ui_disc_image(void) { return 0; }
static inline void mp5_titleart_scene(int k) { (void) k; }
static inline void mp5_titleart_start(void) {}
#endif

#ifdef __cplusplus
}
#endif
#endif

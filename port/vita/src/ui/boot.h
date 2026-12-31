/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Mario Party 5 (Vita) boot / loading / error screens: the portable part (pixels only, no Vita or host calls), so the host harness draws the very same
 * pictures the console shows.  Design after the Galaxy and Strikers ports' loading screens (composed in cached memory, a bar that never stands
 * still and never goes back, a slow-start hint, one picture for every screen); the picture is made at run time from the banner of the player's own
 * disc (opening.bnr) and nothing of the game is stored here or in the package.  Vita side: bootui_vita.c.  Docs: docs/BOOTUI.md. */
#ifndef MP5_VITA_BOOT_H
#define MP5_VITA_BOOT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BOOTUI_W 960
#define BOOTUI_H 544

/* which of the two requirements the BUI_ERR_NEED_OC screen names: bit 0 = PSVshellPlus, bit 1 = CapUnlocker (set before the error is raised) */
void bootui_set_oc_missing(int bits);
/* the 6-character game ID of a wrong disc ("GP5P01"), shown by the BUI_ERR_WRONG_REV screen */
void bootui_set_disc_id(const char* id);
/* non-zero on Asian-region Vitas where Circle confirms and Cross cancels: swaps 0/1 button glyphs */
void bootui_set_circle_enter(int on);

typedef enum BootUiErr {
    BUI_ERR_NONE = 0,
    BUI_ERR_NO_DISC,        /* no disc image / game folder found */
    BUI_ERR_BAD_DISC,       /* a file is there but it is not a Mario Party 5 disc image */
    BUI_ERR_WRONG_REV,      /* a GameCube disc of another game or region: the ID found is set with bootui_set_disc_id; the right one is GP5E01 (USA) */
    BUI_ERR_SAVE,           /* the save folder cannot be written */
    BUI_ERR_NO_AUDIO,       /* the sound output could not be opened */
    BUI_ERR_NO_COMPILER,    /* libshacccg.suprx missing and no shader pack: graphics cannot be prepared */
    BUI_ERR_OUT_OF_MEMORY,
    BUI_ERR_NEED_OC,        /* PSVshellPlus (500 MHz CPU / 222 MHz GPU) and/or CapUnlocker (4th core) missing: X = Exit, O = Continue anyway */
    BUI_ERR_DISC_READ,      /* the disc image stopped answering during play (after 24 retries): X = Try again, O = Exit; nobody answering = Exit */
    BUI_ERR_FATAL,          /* anything else that stops the game (detail line = the game's message) */
    BUI_ERR_SAFE_START,     /* a notice, not an error: this start is a Safe Start (launch_guard.h); detail = why and what is off; X/A = Start, O = Exit */
    BUI_ERR_STUCK,          /* P5: start-up / loading made no progress for minutes: X = keep waiting (the clock starts again), O = Exit */
    BUI_ERR_FREEZE,         /* P5: the freeze button (L+R+SELECT held 3 s) was used: X = keep playing, O = close the game; a note is in the log */
    BUI_ERR_DISC_TRUNCATED, /* the right disc image, but the copy stopped early (the last file of its file table ends past the end of the file): copy it again */
    BUI_ERR_DISC_DAMAGED,   /* the disc image opened, but a part of it does not decode / read back (a damaged download or copy): copy it again; Exit only */
    BUI_ERR_SAVE_READ,      /* the save data is there and the card does not give it: X = Try again, O = Go on without saving (the game's own question follows) */
    BUI_ERR_SAVE_DAMAGED,   /* the newest save is damaged: X = Continue (the detail line says with what), O = Exit, nothing changed */
    BUI_ERR_FOLDER,         /* the extracted game folder is not complete: X = Try anyway, O = Exit */
    BUI_ERR_LANGUAGE,       /* the French overlay failed validation: X = Continue in English, O = Exit */
    BUI_ERR_COUNT
} BootUiErr;

/* The boot stages the progress bar walks through. */
typedef enum BootUiStage {
    BUI_STAGE_START = 0,
    BUI_STAGE_DISC,         /* mounting the disc image */
    BUI_STAGE_GRAPHICS,     /* vitaGL + shader pack */
    BUI_STAGE_SHADERS,      /* compiling shaders the pack does not have (first start only) */
    BUI_STAGE_GAME,         /* the game's own start-up */
    BUI_STAGE_FILES,        /* disc-cache warm-up */
    BUI_STAGE_READY,
    BUI_STAGE_COUNT
} BootUiStage;

/* ---- progress model (pure) ---- */
typedef struct BootUiProgress {
    float base, cap, tau;   /* where the bar is anchored, where this stage ends, how fast it creeps there (s) */
    double anchor_s;
    float shown;            /* eased value, never decreasing */
    double shown_s;
    int stage;
    int finished;
} BootUiProgress;

void bootui_progress_init(BootUiProgress* p, double now_s);
void bootui_progress_stage(BootUiProgress* p, double now_s, int stage);                 /* a stage begins: anchors the bar at the end of the previous one */
void bootui_progress_fraction(BootUiProgress* p, double now_s, float f);                /* an honest fraction of the current stage (0..1) lifts the target */
void bootui_progress_finish(BootUiProgress* p, double now_s);
float bootui_progress_value(BootUiProgress* p, double now_s);                          /* 0..1, monotonic */
const char* bootui_stage_label(int stage);                                              /* "Opening the game disc", ... */

/* ---- art ---- */
/* The disc's opening.bnr (GameCube banner, "BNR1"/"BNR2": 96x32 RGB5A3 at +0x20).  Returns 1 when it decoded; a failed or absent banner leaves the
 * plain text title. */
int bootui_set_banner(const uint8_t* file, uint32_t size);
int bootui_has_banner(void);
/* The player's own title-screen backdrop (title_art.cpp: 480x272 RGBA bytes; dim(row) = brightness 0..256 for screen row 0..543): used instead of the banner picture
 * when present.  The pixels are copied. */
int bootui_set_backdrop(const uint8_t* rgba, int w, int h, unsigned (*dim)(unsigned row));
int bootui_has_backdrop(void);

/* The generic plate (stars on the dark blue gradient) with the disc banner at `scale` centred on row `cy`, WITHOUT bar or text: used as the stand-in
 * for a title capture when MP5_ART_SOURCE=banner.  px: 960x544, bytes R,G,B,A.  Returns 0 when there is no banner. */
int bootui_render_plate(uint32_t* px, int scale, int cy);

/* ---- the setup panel (mode 2): a title, a few lines, an optional bar, an optional choice list and up to three button prompts.  Used by the
 * "Prepare the disc for faster loading" screen (disc/mp5_dprep.c fills it, boot_ctl.c shows it). ---- */
#define BOOTUI_PANEL_LINES 7
typedef struct BootUiPanel {
    int accent;                 /* 0 gold (a question), 1 red (a problem), 2 green (done) */
    char title[96];
    char line[BOOTUI_PANEL_LINES][112];
    int nlines;
    float progress;             /* 0..1 draws the bar with bar_text under it; < 0 no bar */
    char bar_text[80];
    char opt[3][64];            /* a choice list (the cursor is `sel`) */
    int nopt, sel;
    int btn_glyph[3];           /* 0 cross, 1 circle, 2 triangle */
    char btn_label[3][48];
    int nbtn;
} BootUiPanel;

/* ---- one picture ---- */
typedef struct BootUiModel {
    int mode;                   /* 0 loading screen, 1 error screen, 2 setup panel (`panel`) */
    const BootUiPanel* panel;   /* mode 2 */
    double t;                   /* seconds, drives the glint / indeterminate bar */
    float progress;             /* 0..1, or < 0: indeterminate (a stall: the length of the wait is not known) */
    const char* label;          /* line under the bar */
    const char* sub;            /* optional second line (dim): counts, elapsed time */
    int hint;                   /* show the slow-start hint */
    const char* hint_text;      /* P5: replaces the slow-start hint's words (the "no progress" screen points at the log); NULL = the usual hint */
    int fade;                   /* 0 none .. 255 black (fade in / out of the whole picture) */
    int err;                    /* BootUiErr for mode 1 */
    const char* detail;         /* error detail line (a path, the game's message) */
    int can_continue;           /* error screens: [X] continue is offered besides [O] exit */
    int report;                 /* P6, error screens: 0 no report offered, 1 [triangle] Send a problem report is offered, 2 the report was saved on the card, 3 it could not be saved */
} BootUiModel;

/* Draws the whole picture (BOOTUI_W x BOOTUI_H, 0xAABBGGRR) into px (the cached part is built on the first call). */
void bootui_compose(uint32_t* px, const BootUiModel* m);
/* Same, but only the part that moves (bar, labels, hint): `px` must already hold a bootui_compose picture of the same screen.  Returns the y range. */
void bootui_compose_bar(uint32_t* px, const BootUiModel* m, int* y0, int* y1);

/* The screen's text, for tests and the console log. */
const char* bootui_err_title(int err);
const char* bootui_err_body(int err);                  /* '|' separates lines */
const char* bootui_slow_hint(void);

#ifdef __cplusplus
}
#endif
#endif

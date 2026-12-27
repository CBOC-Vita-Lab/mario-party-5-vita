/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The "Prepare the disc for faster loading" flow: the decisions and the screen state machine, portable C (the converter, the card and the clock come in through
 * Mp5PrepOps, the picture goes out as a BootUiPanel), so the host test runs the very logic the console runs.  The Vita glue is vita_disc_prep.c.
 *
 *   Decision (mp5_prep_decide): only dumps that read slowly are ever offered a conversion (GCZ, WIA / RVZ with lzma, lzma2 or bzip2); ISO, CISO, NKit and
 *   RVZ / WIA with zstd (or none) never see the screen.  A player who said "play without converting" is not asked again (a marker remembers the file), unless the
 *   About page asks for it.  Free space short: the screen says how much is needed in plain words and nothing runs.
 *
 *   Screen (mp5_prep_frame), one call per picture:
 *     OFFER      X convert / O play without converting
 *     NO_SPACE   the card is too full: how much more is needed; O plays
 *     RUNNING    bar, time left; O stops (the partial copy is kept: .tmp)
 *     CANCELED   X continue / O play without converting (partial kept for later) / Triangle throw the partial copy away
 *     FAILED     X try again / O play without converting
 *     ASK_DELETE the ISO is ready: keep the original (default) or delete it (up / down, X)
 */
#ifndef MP5_VITA_DPREP_H
#define MP5_VITA_DPREP_H

#include <stdint.h>
#include "mp5_dimg.h"
#include "mp5_dconv.h"
#include "../ui/boot.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MP5_PREP_BTN_CROSS 1
#define MP5_PREP_BTN_CIRCLE 2
#define MP5_PREP_BTN_TRIANGLE 4
#define MP5_PREP_BTN_UP 8
#define MP5_PREP_BTN_DOWN 16

/* ---- the persistent notes: "declined=<name>|<size>" (the player chose to play without converting this file) and "requested=1" (About > Convert for faster loading) ---- */
typedef struct Mp5PrepNotes { char declined[200]; int requested; } Mp5PrepNotes;
void mp5_prep_notes_parse(const char* text, Mp5PrepNotes* n);
void mp5_prep_notes_format(const Mp5PrepNotes* n, char* out, unsigned cap);
void mp5_prep_key(const char* name, uint64_t file_size, char* out, unsigned cap);     /* "<name>|<size>" */

/* ---- what is known about the dump ---- */
typedef struct Mp5PrepIn {
    char name[128];            /* the file name, no folder */
    char fmt_name[24];         /* "GCZ", "RVZ (lzma)" ... for the screen */
    int fmt, method;           /* Mp5DImgFormat, Mp5DMethod */
    int slow;                  /* mp5_dconv_recommended */
    uint64_t disc_size, file_size;
    uint64_t free_bytes;       /* UINT64_MAX = unknown (no refusal) */
    uint64_t partial_bytes;    /* the .tmp a stopped run left (0 = none) */
    Mp5PrepNotes notes;
} Mp5PrepIn;

typedef enum Mp5PrepAction { MP5_PREP_NONE = 0, MP5_PREP_OFFER, MP5_PREP_NO_SPACE } Mp5PrepAction;
typedef struct Mp5PrepDecision {
    Mp5PrepAction action;
    uint64_t need, have, short_by;   /* free bytes the run wants / has / lacks */
    uint64_t resume_at;              /* where a continued run starts writing */
    double est_s;                    /* the estimate for the rest, on the Vita's A9 */
    int resumes;                     /* a partial copy exists and will be continued */
} Mp5PrepDecision;

/* A9 estimate (bytes per second) for converting this kind of image: measured on the host (tests/disc_formats_test.sh --bench) and divided by about 16 */
double mp5_prep_rate_bps(int fmt, int method);
void mp5_prep_decide(const Mp5PrepIn* in, int requested_by_player, Mp5PrepDecision* out);
void mp5_prep_fmt_name(int fmt, int method, char* out, unsigned cap);              /* "ISO", "NKit", "CISO", "GCZ", "WIA (lzma)", "RVZ (zstd)" ... */
void mp5_prep_fmt_text_size(uint64_t bytes, char* out, unsigned cap);              /* "1.4 GB" (decimal, rounded UP: a need is never understated) */
void mp5_prep_fmt_time(double seconds, char* out, unsigned cap);                   /* "about 12 minutes", "less than a minute", "about 1 h 20 min" */

/* ---- the flow ---- */
typedef struct Mp5PrepOps {
    void* ctx;
    int (*start)(void* ctx);                                                 /* starts (or continues) the conversion on a worker; 0 = started */
    void (*request_cancel)(void* ctx);                                       /* asks the worker to stop at the next step (the .tmp stays) */
    /* poll: 1 once the worker has ended (*result = Mp5DConvResult); always fills the progress */
    int (*poll)(void* ctx, uint64_t* done, uint64_t* total, int* result, uint64_t* need_bytes);
    uint64_t (*free_bytes)(void* ctx);                                       /* a fresh reading, or UINT64_MAX */
    int (*delete_original)(void* ctx);                                       /* 0 = deleted */
    int (*discard_partial)(void* ctx);                                       /* removes the .tmp */
    void (*save_notes)(void* ctx, const Mp5PrepNotes* n);
    void (*log)(void* ctx, const char* line);                                /* may be NULL */
} Mp5PrepOps;

typedef enum Mp5PrepState { PS_OFFER = 0, PS_NO_SPACE, PS_RUNNING, PS_CANCELED, PS_FAILED, PS_ASK_DELETE, PS_FINISHED } Mp5PrepState;

typedef struct Mp5Prep {
    Mp5PrepOps ops;
    Mp5PrepIn in;
    Mp5PrepDecision dec;
    Mp5PrepState state;
    int canceling;                   /* the stop was asked, the worker has not ended yet */
    int fail_why;                    /* Mp5DConvResult of a failed run */
    uint64_t done, total, start_done;
    double started_s, awake_s, shown_est_s;
    int sel;                         /* ASK_DELETE cursor: 0 keep (default), 1 delete */
    /* the answer */
    int use_converted;               /* play from the new ISO */
    int deleted_original;
    int declined;
    char out_name[128];              /* the ISO's file name, for the delete question */
} Mp5Prep;

void mp5_prep_init(Mp5Prep* p, const Mp5PrepIn* in, const Mp5PrepDecision* dec, const Mp5PrepOps* ops, const char* out_name);
/* One picture: buttons that went down since the last call.  Fills `panel`; *hold_awake = 1 while the worker runs (the screen controller then keeps the console from auto-suspending; it never sends a display tick).  Returns 1 when the flow ended. */
int mp5_prep_frame(Mp5Prep* p, double now_s, int buttons, BootUiPanel* panel, int* hold_awake);

#ifdef __cplusplus
}
#endif
#endif

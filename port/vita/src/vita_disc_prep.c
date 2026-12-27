/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vita_disc_prep.h"
#include "vita_disc_convert.h"
#include "vita_disc_find.h"
#include "vita_cores.h"
#include "vita_fpu.h"
#include "vita_log.h"
#include "vita_paths.h"
#include "disc/mp5_dprep.h"
#include "ui/boot_ctl.h"
#include "ui/ui.h"
#include "mp5_settings.h"

#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/threadmgr.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define NOTES_PATH MELEE_HD_ROOT "/disc_prep.txt"

static const char* base_name(const char* path)
{
    const char* s = strrchr(path, '/');
    const char* c = strrchr(path, ':');
    if (c && (!s || c > s)) s = c;
    return s ? s + 1 : path;
}

static void notes_load(Mp5PrepNotes* n)
{
    char buf[512];
    int fd, r = 0;
    memset(n, 0, sizeof *n);
    fd = sceIoOpen(NOTES_PATH, SCE_O_RDONLY, 0);
    if (fd < 0) return;
    r = sceIoRead(fd, buf, sizeof buf - 1);
    sceIoClose(fd);
    if (r > 0) { buf[r] = 0; mp5_prep_notes_parse(buf, n); }
}

static void notes_save(const Mp5PrepNotes* n)
{
    char buf[512];
    int fd;
    mp5_prep_notes_format(n, buf, sizeof buf);
    if (!buf[0]) { sceIoRemove(NOTES_PATH); return; }
    sceIoMkdir(MELEE_HD_ROOT, 0777);
    fd = sceIoOpen(NOTES_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd < 0) return;
    sceIoWrite(fd, buf, (SceSize) strlen(buf));
    sceIoClose(fd);
}

void mp5_disc_prep_request(void)
{
    Mp5PrepNotes n;
    notes_load(&n);
    n.requested = 1;
    notes_save(&n);
    melee_vita_log_info("[prep] Settings > About: the player asked to convert the disc at the next start");
}

/* ---- the worker ---- */
typedef struct Work {
    char src[300], out[300];
    SceUID th;
    volatile int cancel, ended, result, running;
    volatile uint64_t done, total, need;
} Work;

static int w_progress(uint64_t done, uint64_t total, void* user)
{
    Work* w = (Work*) user;
    w->done = done; w->total = total;
    return w->cancel;
}

static int w_thread(SceSize args, void* argp)
{
    Work* w = *(Work**) argp;
    uint64_t need = 0;
    int r;
    (void) args;
    melee_fpu_thread_init();
    r = mp5_disc_convert(w->src, w_progress, w, w->out, sizeof w->out, &need);
    w->need = need;
    w->result = r;
    __sync_synchronize();
    w->ended = 1;
    return 0;
}

static int o_start(void* c)
{
    Work* w = (Work*) c;
    if (w->th >= 0) { sceKernelWaitThreadEnd(w->th, NULL, NULL); sceKernelDeleteThread(w->th); w->th = -1; }
    w->cancel = 0; w->ended = 0; w->result = 0;
    w->th = sceKernelCreateThread("mp5_discprep", w_thread, melee_cores_priority(MELEE_ROLE_HELPER), 0x20000, 0, melee_cores_mask(MELEE_ROLE_HELPER), NULL);
    if (w->th < 0) return -1;
    { Work* arg = w; if (sceKernelStartThread(w->th, sizeof arg, &arg) < 0) { sceKernelDeleteThread(w->th); w->th = -1; return -1; } }
    w->running = 1;
    return 0;
}
static void o_cancel(void* c) { ((Work*) c)->cancel = 1; }
static int o_poll(void* c, uint64_t* done, uint64_t* total, int* result, uint64_t* need)
{
    Work* w = (Work*) c;
    *done = w->done; *total = w->total;
    if (!w->ended) return 0;
    __sync_synchronize();
    *result = w->result; *need = w->need;
    if (w->th >= 0) { sceKernelWaitThreadEnd(w->th, NULL, NULL); sceKernelDeleteThread(w->th); w->th = -1; }
    w->running = 0;
    return 1;
}
static uint64_t o_free(void* c)
{
    Mp5DiscConvProbe pr;
    return mp5_disc_convert_probe(((Work*) c)->src, &pr) == 0 ? pr.free_bytes : UINT64_MAX;
}
static int o_delete(void* c) { return sceIoRemove(((Work*) c)->src) >= 0 ? 0 : -1; }
static int o_discard(void* c) { return mp5_disc_convert_discard_partial(((Work*) c)->src); }
static void o_notes(void* c, const Mp5PrepNotes* n) { (void) c; notes_save(n); }
static void o_log(void* c, const char* line) { (void) c; melee_vita_log_info("%s", line); }

static int frame_cb(void* ctx, double now, int buttons, BootUiPanel* panel, int* hold)
{
    return mp5_prep_frame((Mp5Prep*) ctx, now, buttons, panel, hold);
}

static void about(const char* path, const Mp5DiscConvProbe* pr)
{
    char fmt[40];
    mp5_prep_fmt_name(pr->fmt, pr->method, fmt, sizeof fmt);
    mp5s_set_disc(base_name(path), fmt, pr->slow);
}

int mp5_disc_prep_run(const char* path, char* new_path, size_t cap)
{
    static Work work;
    Mp5DiscConvProbe pr;
    Mp5PrepIn in;
    Mp5PrepDecision dec;
    Mp5PrepOps ops;
    Mp5Prep prep;
    if (!path || !path[0]) return 0;
    if (mp5_disc_convert_probe(path, &pr) != 0) return 0;
    about(path, &pr);
    memset(&in, 0, sizeof in);
    snprintf(in.name, sizeof in.name, "%s", base_name(path));
    mp5_prep_fmt_name(pr.fmt, pr.method, in.fmt_name, sizeof in.fmt_name);
    in.fmt = pr.fmt; in.method = pr.method; in.slow = pr.slow;
    in.disc_size = pr.disc_size; in.file_size = pr.file_size; in.free_bytes = pr.free_bytes; in.partial_bytes = pr.partial_bytes;
    notes_load(&in.notes);
    mp5_prep_decide(&in, 0, &dec);
    melee_vita_log_info("[prep] %s (%s): slow=%d action=%d need=%llu free=%llu partial=%llu", in.name, in.fmt_name, in.slow, (int) dec.action,
                        (unsigned long long) dec.need, (unsigned long long) pr.free_bytes, (unsigned long long) pr.partial_bytes);
    if (dec.action == MP5_PREP_NONE) return 0;
    if (!mp5_ui_can_prompt()) { melee_vita_log_warn("[prep] the disc would be offered a conversion, but there is no screen: reading it directly (slow)"); return 0; }
    memset(&work, 0, sizeof work);
    work.th = -1;
    snprintf(work.src, sizeof work.src, "%s", path);
    snprintf(work.out, sizeof work.out, "%s", pr.out_path);
    memset(&ops, 0, sizeof ops);
    ops.ctx = &work; ops.start = o_start; ops.request_cancel = o_cancel; ops.poll = o_poll; ops.free_bytes = o_free; ops.delete_original = o_delete;
    ops.discard_partial = o_discard; ops.save_notes = o_notes; ops.log = o_log;
    mp5_prep_init(&prep, &in, &dec, &ops, base_name(pr.out_path));
    if (bootui_ctl_modal(frame_cb, &prep) != 0) {
        if (work.th >= 0) { work.cancel = 1; sceKernelWaitThreadEnd(work.th, NULL, NULL); sceKernelDeleteThread(work.th); work.th = -1; work.running = 0; }
        return 0;
    }
    if (!prep.use_converted) return 0;
    snprintf(new_path, cap, "%s", work.out);
    mp5_disc_find_forget();
    melee_vita_log_info("[prep] the game now reads %s%s", new_path, prep.deleted_original ? " (the original was deleted)" : "");
    if (mp5_disc_convert_probe(new_path, &pr) == 0) about(new_path, &pr);
    return 1;
}

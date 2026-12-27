/* SPDX-License-Identifier: GPL-3.0-or-later */
/* First-run checks of the Mario Party 5 Vita port: the player's disc (extracted folder or ISO, game ID GP5E01), libshacccg.suprx, the save/data folder.
 * Each failure is shown on the boot UI's own error screen with the exact place to put the file (boot.c, bootui_err_body).  Adapted from Melee HD's
 * bootui_vita.c start-up probes.  Probes have no side effects except the one test file of the save probe. */
#include "../vita_clocks.h"
#include "ui.h"
#include "boot.h"
#include "../vita_log.h"
#include "../vita_cores.h"
#include "../vita_psvshell.h"
#include "../vita_options.h"
#include "../vita_paths.h"
#include "../vita_fst_check.h"
#include "../vita_disc_find.h"
#include "../vita_disc_prep.h"
#include "mp5_settings.h"

#include <psp2/appmgr.h>
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/threadmgr.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char s_root[260];       /* the extracted-disc folder that held sys/boot.bin, or "" */
static char s_iso[304];        /* the ISO that passed, or "" */

static int read_at(const char* path, uint64_t off, void* out, int n)
{
    SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
    int got;
    if (fd < 0) return -1;
    if (off && sceIoLseek(fd, (SceOff) off, SCE_SEEK_SET) < 0) { sceIoClose(fd); return -3; }
    got = sceIoRead(fd, out, (SceSize) n);
    sceIoClose(fd);
    return got == n ? 0 : -2;
}

static int exists(const char* path)
{
    SceIoStat st;
    return sceIoGetstat(path, &st) >= 0;
}

/* GP5E01 = Mario Party 5 (USA).  Any other ID (another region, another game) gets the "This is <ID>, GP5E01 is needed" screen. */
static int check_header(const unsigned char* h, const char* where, char* detail, size_t cap)
{
    char id[8];
    int i;
    for (i = 0; i < 6; ++i) id[i] = (h[i] >= 32 && h[i] < 127) ? (char) h[i] : '?';
    id[6] = 0;
    if (memcmp(h, "GP5E01", 6) == 0) return 0;
    snprintf(detail, cap, "found in %s", where);
    bootui_set_disc_id(id);
    return BUI_ERR_WRONG_REV;
}

const char* mp5_ui_disc_root(void) { return s_root[0] ? s_root : NULL; }

const char* mp5_ui_disc_image(void) { return s_iso[0] ? s_iso : NULL; }

static int64_t size_of(const char* path)
{
    SceIoStat st;
    static int left = 20;   /* further tries, for all files together: 3 s */
    int rc;
    for (;;) {              /* (an error is not "missing": asked again) */
        rc = sceIoGetstat(path, &st);
        if (rc >= 0) return (int64_t) st.st_size;
        if (rc == (int) 0x80010002 || rc == (int) 0x80010014 || left <= 0) return -1;
        --left;
        sceKernelDelayThread(150u * 1000u);
    }
}

/* An extracted folder against the disc's own table of files (sys/fst.bin).  A copy that stopped early started fine and ended later, in play: "File Open Error", or a black
 * picture for ever at a missing movie.  0 = complete, or no table to compare with. */
static int probe_folder(const char* root, char* detail, size_t cap)
{
    Mp5FolderCheck c;
    char path[300];
    unsigned char* fst;
    int64_t n;
    memset(&c, 0, sizeof c);
    c.size_of = size_of; c.root = root;
    snprintf(path, sizeof path, "%s/sys/main.dol", root);
    if (size_of(path) <= 0) { ++c.bad; snprintf(c.first, sizeof c.first, "sys/main.dol"); }
    snprintf(path, sizeof path, "%s/sys/fst.bin", root);
    n = size_of(path);
    if (n >= 24 && n <= (int64_t) MP5_FST_MAX_BYTES && (fst = (unsigned char*) malloc((size_t) n)) != NULL) {
        if (read_at(path, 0, fst, (int) n) == 0 && mp5_fst_validate(fst, (uint32_t) n, 0, detail, cap) == 0) mp5_fst_files(fst, mp5_folder_one, &c);
        free(fst);
    }
    melee_vita_log_boot("[firstrun] game folder: %u files looked at, %u missing or short%s%s", c.files, c.bad, c.bad ? ", the first: " : "", c.first);
    detail[0] = 0;
    if (!c.bad) return 0;
    snprintf(detail, cap, "%u file%s, the first: %s", c.bad, c.bad == 1 ? "" : "s", c.first);
    return BUI_ERR_FOLDER;
}

/* The disc: an extracted folder first (disc_root= or the standard places), else a dump file of any common format, found by its contents
 * (vita_disc_find.c: ISO, GCM, NKit ISO, CISO, GCZ, WIA, RVZ in ux0:data/mp5, ux0:data, ux0:download, uma0:/imc0:data/mp5). */
int mp5_ui_probe_disc(char* detail, size_t cap)
{
    unsigned char h[0x440];
    const char* root = melee_cfg_get("disc_root");
    const char* dirs[6];
    char path[300];
    int nd = 0, i, r;
    detail[0] = 0;
    s_root[0] = s_iso[0] = 0;

    if (root) { if (!mp5_dfind_has_disc_ext(root)) dirs[nd++] = root; }
    else { dirs[nd++] = MP5_DISC_DIR_GAME; dirs[nd++] = MP5_DISC_DIR_ROOT; dirs[nd++] = MP5_DISC_DIR_UMA0; dirs[nd++] = MP5_DISC_DIR_IMC0; }
    for (i = 0; i < nd; ++i) {
        snprintf(path, sizeof path, "%s/sys/boot.bin", dirs[i]);
        if (read_at(path, 0, h, 0x440) == 0) {
            r = check_header(h, dirs[i], detail, cap);
            if (r) return r;
            snprintf(path, sizeof path, "%s/files", dirs[i]);
            if (!exists(path)) { snprintf(detail, cap, "%s has sys/ but no files/ folder", dirs[i]); return BUI_ERR_BAD_DISC; }
            snprintf(s_root, sizeof s_root, "%s", dirs[i]);
            return 0;
        }
    }
    {
        const Mp5DFound* f = mp5_disc_find();
        snprintf(detail, cap, "%s", f->detail);
        switch (f->res) {
            case MP5_FIND_OK: snprintf(s_iso, sizeof s_iso, "%s", f->path); detail[0] = 0; return 0;
            case MP5_FIND_WRONG_GAME: bootui_set_disc_id(f->game_id); return BUI_ERR_WRONG_REV;
            case MP5_FIND_TRUNCATED: return BUI_ERR_DISC_TRUNCATED;
            case MP5_FIND_NONE: snprintf(detail, cap, "looked in %s and ux0:download", MP5_DISC_DIR_ROOT); return BUI_ERR_NO_DISC;
            default: return BUI_ERR_BAD_DISC;       /* NOT_DISC, UNSUPPORTED, DAMAGED: the detail line says which and why */
        }
    }
}

int mp5_ui_probe_save(char* detail, size_t cap)
{
    static const char kTmp[] = MELEE_HD_ROOT "/bootui.tmp";
    SceUID fd;
    int w;
    uint64_t max_bytes = 0u, free_bytes = 0u;
    detail[0] = 0;
    sceIoMkdir(MELEE_HD_ROOT, 0777);
    fd = sceIoOpen(kTmp, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
    if (fd < 0) { snprintf(detail, cap, "cannot create a file (0x%08X)", (unsigned) fd); return BUI_ERR_SAVE; }
    w = sceIoWrite(fd, "mp5", 3);
    sceIoClose(fd);
    sceIoRemove(kTmp);
    if (w != 3) { snprintf(detail, cap, "write failed (0x%08X): the card may be full", (unsigned) w); return BUI_ERR_SAVE; }
    if (sceAppMgrGetDevInfo("ux0:", &max_bytes, &free_bytes) >= 0 && free_bytes < (4ull * 1024ull * 1024ull)) {
        snprintf(detail, cap, "ux0: has only %llu MB free (at least 4 MB needed)", (unsigned long long) (free_bytes / (1024ull * 1024ull)));
        return BUI_ERR_SAVE;
    }
    return 0;
}

static int have_shader_pack(void)
{
    return exists("app0:shaders/mp5_gxp.pack") || exists("ux0:data/mp5/shader_cache.gxc");
}

int mp5_ui_probe_compiler(char* detail, size_t cap)
{
    detail[0] = 0;
    if (exists("ur0:data/libshacccg.suprx") || exists("ur0:/data/libshacccg.suprx") || exists("ur0:data/external/libshacccg.suprx")) return 0;
    /* needed even with the bundled pack: the pack does not hold every shader, and a miss without the compiler is not drawn (with a pack or cache the
     * player may still continue, mp5_ui_firstrun_check) */
    snprintf(detail, cap, "missing: ur0:data/libshacccg.suprx");
    return BUI_ERR_NO_COMPILER;
}

/* ---- the disc's banner: opening.bnr, from the extracted folder or by walking the ISO's file table (root entries only) */
void mp5_ui_load_banner(void)
{
    unsigned char buf[0x2000];
    char path[300];
    int n = -1;
    if (s_root[0]) {
        SceIoStat st;
        snprintf(path, sizeof path, "%s/files/opening.bnr", s_root);
        if (sceIoGetstat(path, &st) >= 0 && st.st_size >= 0x1820 && st.st_size <= (SceOff) sizeof buf && read_at(path, 0, buf, (int) st.st_size) == 0) n = (int) st.st_size;
    } else if (s_iso[0]) {
        unsigned got = 0;
        if (mp5_disc_find_read_root_file(s_iso, "opening.bnr", buf, sizeof buf, &got) == 0 && got >= 0x1820) n = (int) got;
    }
    if (n > 0) mp5_ui_set_banner_bytes(buf, (unsigned) n);
    else melee_vita_log_info("[bootui] opening.bnr not read (no disc found yet, or not in the file table): plain title");
}

/* All checks, in the order a player fixes them.  1 = cannot start. */
/* The shipped defaults need 500 MHz / 222 MHz (PSVshellPlus profile) and the fourth core (CapUnlocker).  Returns 1 = the player chose Exit. */
static int oc_requirements_check(void)
{
    char detail[96];
    int missing = 0, mhz = 0;
    int psv_present;
    if (melee_cfg_int("MP5_REQUIRE_OC", 1) == 0) return 0;
    psv_present = mp5_psvshell_present();
    (void) mp5_clocks_wait_decided();   /* the ARM request is made 1 s into the process: measure after it */
    mhz = mp5_measure_arm_mhz();
    if (melee_cfg_int("MP5_ARM_MHZ", 500) >= 470 && (!psv_present || mhz < 470)) missing |= 1;
    if (melee_cfg_int("core3", 1) != 0 && melee_cfg_int("GXV_CORE3", 1) != 0 && !melee_cores_probe_fourth()) missing |= 2;
    melee_vita_log_boot("[firstrun] speed requirements: PSVshell %s, ARM measures %d MHz, fourth core %s", psv_present ? "found" : "not found", mhz,
                        (missing & 2) ? "NOT available" : "ok");
    if (!missing) return 0;
    snprintf(detail, sizeof detail, "ARM clock measures %d MHz%s", mhz, (missing & 2) ? ", 4th core not usable" : "");
    bootui_set_oc_missing(missing);
    {
        const int rc = mp5_ui_error(BUI_ERR_NEED_OC, detail, 1);
        if (rc > 0) {   /* O: continue anyway */
            if (!melee_cfg_int("MP5_AUTOEXIT_FRAMES", 0)) {   /* an unattended run answers by itself: do not remember that */
                mp5s_set(MP5S_BOOTCHECK, 1);   /* Settings > Speed > Speed Check at Start: Off (the player can switch it on again there) */
                (void) mp5s_save();
                melee_cfg_set("MP5_REQUIRE_OC", "0");
            }
            melee_vita_log_boot("[firstrun] continuing at reduced speed (Speed Check at Start set to Off)");
            return 0;
        }
        if (rc < 0) {   /* UI unavailable: continue once without persisting MP5S_BOOTCHECK */
            melee_vita_log_boot("[firstrun] UI unavailable for speed check; continuing once without saving");
            return 0;
        }
    }
    return 1;
}

int mp5_ui_firstrun_check(void)
{
    char detail[200];
    int r;
    r = mp5_ui_probe_disc(detail, sizeof detail);
    if (r) { (void) mp5_ui_error(r, detail, 0); return 1; }
    if (s_root[0]) {
        r = probe_folder(s_root, detail, sizeof detail);
        if (r && !mp5_ui_error(r, detail, 1)) return 1;
    }
    mp5_ui_load_banner();
    if (!s_root[0] && s_iso[0]) {   /* a dump file: a slow format (GCZ, lzma / bzip2 WIA / RVZ) is offered the one-time "Prepare the disc" screen; the About page learns the file */
        char np[304];
        if (mp5_disc_prep_run(s_iso, np, sizeof np)) snprintf(s_iso, sizeof s_iso, "%s", np);
    }
    melee_vita_log_info("[firstrun] disc ok: %s", s_root[0] ? s_root : s_iso);
    r = mp5_ui_probe_compiler(detail, sizeof detail);
    if (r) { if (!mp5_ui_error(r, detail, have_shader_pack())) return 1; }
    r = mp5_ui_probe_save(detail, sizeof detail);
    if (r) { if (!mp5_ui_error(r, detail, 1)) return 1; }
    if (oc_requirements_check()) return 1;
    return 0;
}

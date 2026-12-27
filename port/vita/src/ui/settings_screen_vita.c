/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita driver of the standalone Settings screen: one CDRAM framebuffer, own loop, no game renderer.  See settings_screen.h. */
#include "settings_screen.h"
#include "mp5_settings.h"
#include "pad_map_core.h"
#include "vita_psvshell.h"
#include "vita_power.h"
#include "vita_pace.h"   /* mp5_vita_ui_wait_vblank */
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <stdlib.h>
#include <string.h>

int mp5_settings_screen_wanted(void)
{
    SceCtrlData d;
    memset(&d, 0, sizeof d);
    if (sceCtrlPeekBufferPositive(0, &d, 1) < 1) return 0;
    return (d.buttons & SCE_CTRL_START) && (d.buttons & SCE_CTRL_SELECT);   /* (L + R at start is Safe Start: launch_guard.c) */
}

void mp5_settings_screen_run(void)
{
    const unsigned size = 960u * 544u * 4u;
    SceUID blk = sceKernelAllocMemBlock("mp5set", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, (size + 0xFFFFFu) & ~0xFFFFFu, NULL);
    void* fb = NULL;
    uint32_t* backbuf = NULL;
    Mp5SettingsScreen s;
    uint32_t prev = 0;
    int held_wait = 1, done = 0;
    if (blk < 0 || sceKernelGetMemBlockBase(blk, &fb) < 0 || !fb) { if (blk >= 0) sceKernelFreeMemBlock(blk); return; }
    backbuf = (uint32_t*) malloc(size);
    mp5s_load();
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    mp5_ss_init(&s);
    while (!done) {
        SceCtrlData d;
        SceDisplayFrameBuf f;
        uint32_t now, down;
        memset(&d, 0, sizeof d);
        sceCtrlPeekBufferPositive(0, &d, 1);
        now = d.buttons;
        if (held_wait) { if (!now) held_wait = 0; prev = now; }   /* the SELECT + START that opened the screen must be let go first */
        down = now & ~prev;
        prev = now;
        if (!held_wait && now && mp5_ss_input(&s, down)) done = 1;
        if (backbuf) {
            mp5_ss_draw(backbuf, &s);
            memcpy(fb, backbuf, size);   /* compose in cached heap RAM, one write-only copy to uncached CDRAM */
        } else {
            mp5_ss_draw((uint32_t*) fb, &s);
        }
        memset(&f, 0, sizeof f);
        f.size = sizeof f; f.base = fb; f.pitch = 960; f.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8; f.width = 960; f.height = 544;
        sceDisplaySetFrameBuf(&f, SCE_DISPLAY_SETBUF_NEXTFRAME);
        mp5_vita_ui_wait_vblank();   /* not sceDisplayWaitVblankStart: hangs with the panel off */
        mp5_power_ui_tick();
    }
    free(backbuf);
    /* closing frame: black, so the loading screen starts from a clean display */
    memset(fb, 0, size);
    sceKernelDelayThread(50 * 1000);
    sceKernelFreeMemBlock(blk);
    if (s.restart_now) (void) mp5_restart_app();   /* "Save and Start Again": only returns when the relaunch failed, then the game starts as it is */
}

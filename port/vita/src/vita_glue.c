/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita specifics of the runtime's host services, as link-time wraps (-Wl,--wrap=<name>): the shared runtime files stay as they are.
 *   host_log / OSReport / OSPanic -> ux0:data/mp5/log.txt        PADRead / PADInit -> the Vita pad
 *   VIWaitForRetrace              -> the display's vblank, then the runtime's retrace work, then the renderer's interrupts */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin.h>
#include "host.h"
#include "hitch.h"
#include "gxglue.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_pace.h"
#include "vita_pad_hw.h"
#include "pad_map.h"
#include "ui/ui.h"
#include "ui/boot.h"
extern int host_card_sleep_barrier(unsigned ms);   /* card_host.c */
#include "port_audio.h"
#include <psp2/kernel/processmgr.h>

/* port/runtime/gx_game.c (shared with the host) reads these for its gxglue_init config; on the Vita __wrap_gxglue_init (vgx_host_vita_mp5.cpp)
 * sets the 960x544 render size itself, so 0 here (= use the wrap's size) */
int host_gfx_render_w, host_gfx_render_h;

void __wrap_host_log(const char* fmt, ...)
{
    char line[400];
    va_list a;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    melee_vita_log_boot("[host] %s", line);
}
int __wrap_host_verbose(void)
{
    static int v = -1;
    if (v < 0) v = melee_cfg_int("MP5_VERBOSE", 0);
    return v;
}
void __wrap_OSReport(const char* fmt, ...)
{
    char line[400];
    va_list a;
    if (!__wrap_host_verbose()) return;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    { size_t n = strlen(line); while (n && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0; }
    melee_vita_log_info("OSReport: %s", line);
}
void __wrap_OSPanic(const char* file, int line, const char* msg, ...)
{
    char buf[400];
    va_list a;
    va_start(a, msg);
    vsnprintf(buf, sizeof buf, msg, a);
    va_end(a);
    melee_vita_log_err("FATAL OSPanic %s:%d: %s", file, line, buf);
    melee_vita_log_flush();
    host_fatal_exit(buf);
}
/* The end of a game that cannot go on: the reason on the port's screen, then out.  A player's build leaves cleanly; abort() showed the system's crash dialog after it and
 * wrote a memory dump to the card each time.  Test builds, and a stop with no screen to explain it, keep the dump. */
void host_fatal_exit(const char* msg)
{
    const int shown = mp5_ui_can_prompt();
    mp5_ui_fatal(msg);
#ifdef MELEE_VITA_RELEASE
    if (shown) {
        (void) host_card_sleep_barrier(3000u);
        melee_vita_log_stop();
        sceKernelExitProcess(-1);
    }
#else
    (void) shown;
#endif
    abort();
}
/* card_host.c: the save cannot be read / is damaged */
int host_card_ask(int what, const char* detail)
{
    const int ans = mp5_ui_error(what == HOST_CARD_ASK_READ ? BUI_ERR_SAVE_READ : BUI_ERR_SAVE_DAMAGED, detail, 1);
    if (what == HOST_CARD_ASK_DAMAGED && ans == 0) {   /* Exit: nothing has been touched */
        melee_vita_log_stop();
        sceKernelExitProcess(0);
    }
    return ans;
}

/* scripted pad (ux0:data/mp5/input.txt): the runtime's own PADRead (pad_script.c) answers instead of the hardware */
static int s_script_pad;
void mp5_vita_pad_use_script(int on) { s_script_pad = on; }
extern u32 __real_PADRead(PADStatus* st);

/* V2b + M1-1: the pad mapper (pad_map.c) fills the four GameCube channels (game seats, through the seat map: identity offline; a remote seat reads "no pad" here
 * and the net layer fills it): layouts, rear / front touch, PS TV pads; a handheld Vita is player 1 */
extern u32 mp5net_game_pad(PADStatus* st, u32 mask);   /* net/mp5net_game.c (M0-7): lockstep sync in a multiplayer session, replay / record offline */
extern void mp5_vita_net_init(void);                   /* vita_net.c (M2-5): hub identity, stall banner hooks */
extern void mp5_vita_net_after_pad(void);
BOOL __wrap_PADInit(void) { mp5_vita_pad_init(); mp5_padmap_init(); mp5_vita_net_init(); return TRUE; }
u32 __wrap_PADRead(PADStatus* st)
{
    u32 mask = 0;
    if (s_script_pad) {   /* tests: this way too the wait is over (the banner stayed on for good, and with it a copy of the whole picture every time) */
        mask = __real_PADRead(st);
        mp5_vita_net_after_pad();
        return mask;
    }
    int i;
    memset(st, 0, sizeof(PADStatus) * PAD_CHANMAX);
    for (i = 0; i < PAD_CHANMAX; i++) {
        mp5_gcpad p;
        st[i].err = PAD_ERR_NO_CONTROLLER;
        if (i > 3 || !mp5_padmap_read(i, &p)) continue;
        st[i].err = PAD_ERR_NONE;
        st[i].button = p.buttons;
        st[i].stickX = p.sx; st[i].stickY = p.sy;
        st[i].substickX = p.cx; st[i].substickY = p.cy;
        st[i].triggerL = p.tl; st[i].triggerR = p.tr;
        st[i].analogA = p.ax; st[i].analogB = p.ay;
        mask |= PAD_CHAN0_BIT >> i;
    }
    /* M2-5: the one input point of the game.  In a multiplayer session this replaces the channels by the synced seats (and may wait, with the stall banner);
     * offline it is the pad record / replay hook.  Not a second --wrap of PADRead: this wrap is the only one. */
    mask = mp5net_game_pad(st, mask);
    mp5_vita_net_after_pad();
    return mask;
}
/* rumble: DualShock pads on a PS TV; the handheld has no motor, so the call is accepted and does nothing.  chan is a game SEAT: pad_map routes it through the
 * seat map (pad_seats.c), so a seat owned by another console in a network session never shakes this console's pads. */
void __wrap_PADControlMotor(s32 chan, u32 cmd) { mp5_padmap_motor((int) chan, cmd); }

extern void __real_VIWaitForRetrace(void);
/* One tick of the game (vita_pace.c decides when it is due).  The real retrace work (pad step, DVD / ARQ completions, retrace callbacks) runs right after the
 * wait returns, ungated (Melee's alarm-gate fix).  The mixer is pumped here, once per TICK, not once per game frame: a 30 fps scene (HuSysVWaitSet(2)) calls
 * VIWaitForRetrace twice per frame and the sound must keep its 60 Hz cadence; catch-up ticks pump their share too. */
void __wrap_VIWaitForRetrace(void)
{
    static int s_in_audio;
    mp5_hitch_step_end();
    mp5_vita_pace_wait();
    mp5_hitch_step_begin();
    __real_VIWaitForRetrace();
    if (gxglue_threaded()) gxglue_deliver();   /* the PE finish / token interrupts the front end raised (the game thread runs their handlers) */
    if (!s_in_audio && port_audio_is_init()) {
        const unsigned t0 = (unsigned) sceKernelGetProcessTimeLow();
        s_in_audio = 1;
        port_audio_frame_join();
        if (!port_audio_consume_kicked()) {
            port_audio_frame();
        }
        s_in_audio = 0;
        mp5_vita_stat_audio_us((unsigned) sceKernelGetProcessTimeLow() - t0);
    }
}

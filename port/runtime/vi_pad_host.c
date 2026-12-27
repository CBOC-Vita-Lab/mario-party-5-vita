/* MP5 host runtime: VI (retrace counter on the virtual clock), PAD (scripted), SI/AI/card stubs. */
#include "port/touch_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin.h>
#include "host.h"
#include "hitch.h"
#include "port/play_options.h"

extern void host_clock_advance(OSTime);
extern void host_dvd_deliver(void);
extern void host_arq_deliver(void);
extern void host_deliver_extra(void);
extern void host_pad_step(long long retrace);   /* M0-2: declared before VIWaitForRetrace; the implicit int declaration passed 4 of the 8 bytes (garbage frame number, differing by clock mode) */

static u32 s_retrace, s_field;
static VIRetraceCallback s_pre, s_post;
static void *s_next_fb;
long long host_frame(void) { return s_retrace; }

void VIInit(void) {}
void VIConfigure(const GXRenderModeObj *rm) {}
void VIConfigurePan(u16 x, u16 y, u16 w, u16 h) {}
void VIFlush(void) {}
u32 VIGetTvFormat(void) { return VI_NTSC; }
u32 VIGetDTVStatus(void) { return 0; }
void VISetNextFrameBuffer(void *fb) { s_next_fb = fb; }
void VISetBlack(BOOL b) {}
u32 VIGetNextField(void) { return s_field; }
u32 VIGetRetraceCount(void) { return s_retrace; }
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) { VIRetraceCallback o = s_pre; s_pre = cb; return o; }
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) { VIRetraceCallback o = s_post; s_post = cb; return o; }
void __VIGetCurrentPosition(s16 *x, s16 *y) { *x = 0; *y = 0; }
void VIWaitForRetrace(void) {
#ifndef __vita__   /* the Vita times its steps around the vblank wait (vita_glue.c) */
    mp5_hitch_step_end();
    mp5_hitch_step_begin();
    (void) PortFastTick(0);   /* the PC build has no frame clock: only which steps are drawn follows the setting */
#endif
    if (host_clock_is_virtual()) host_clock_advance(OS_TIMER_CLOCK / 60);
    s_retrace++;
    host_pad_step(s_retrace);
    if (s_pre) s_pre(s_retrace);
    host_dvd_deliver();
    host_arq_deliver();
    if (s_post) s_post(s_retrace);
}

/* ---- PAD: see pad_script.c ---- */
extern void host_pad_step(long long retrace);
extern int host_pad_state(int chan, u16 *button, s8 *sx, s8 *sy, s8 *cx, s8 *cy);
BOOL PADInit(void) { return TRUE; }
BOOL PADReset(u32 mask) { return TRUE; }
BOOL PADRecalibrate(u32 mask) { return TRUE; }
void PADClamp(PADStatus *s) {}
void PADClampCircle(PADStatus *s) {}
void PADControlMotor(s32 chan, u32 cmd) {}
void PADControlAllMotors(const u32 *cmd) {}
void PADSetSpec(u32 spec) {}
void PADSetAnalogMode(u32 m) {}
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback cb) { return NULL; }
extern u32 mp5net_game_pad(PADStatus *st, u32 mask);   /* M0-7 net/mp5net_game.c: the lockstep sync in a multiplayer session; offline it calls mp5net_replay_pad (M0-3 net_replay.c: MP5_NET_RECORD / MP5_NET_REPLAY) */
u32 PADRead(PADStatus *st) {
    u32 mask = 0;
    memset(st, 0, sizeof(PADStatus) * PAD_CHANMAX);
    for (int i = 0; i < PAD_CHANMAX; i++) {
        u16 b; s8 sx, sy, cx, cy;
        if (host_pad_state(i, &b, &sx, &sy, &cx, &cy)) {
            st[i].err = PAD_ERR_NONE; st[i].button = b; st[i].stickX = sx; st[i].stickY = sy; st[i].substickX = cx; st[i].substickY = cy;
            st[i].triggerL = (b & PAD_TRIGGER_L) ? 255 : 0; st[i].triggerR = (b & PAD_TRIGGER_R) ? 255 : 0;
            mask |= PAD_CHAN0_BIT >> i;
        } else st[i].err = PAD_ERR_NO_CONTROLLER;
    }
    if (!st[0].err) st[0].button |= PortTouchPad(&st[0].stickX, &st[0].stickY);   /* touch_ui.c: "tap X Y" of the pad script */
    if (getenv("MP5_PAD_TRACE")) { static u16 last; static unsigned n; n++; if (st[0].button != last) { fprintf(stderr, "[padtrace] frame %lld PADRead#%u pad0 %04x -> %04x\n", host_frame(), n, last, st[0].button); last = st[0].button; } }
    return mp5net_game_pad(st, mask);
}

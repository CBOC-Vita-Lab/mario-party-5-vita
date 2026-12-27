/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita hardware side of the pad mapper (V2b).  Replaces vita_pad_hw.c's fixed single-pad mapping: layouts and rear touch come from config.ini,
 * PS TV pads fill DEVICE slots 0..3 (sceCtrl ports 1..4, as Melee HD), the handheld fills device 0 and owns the rear panel.
 * M1-1: the seat map (pad_seats.c) turns devices into game seats (GameCube channels).  Offline it is the identity, so device n = channel n as before;
 * in a network session this console's devices fill the seats it owns, and rumble follows the seat. */
#include "pad_map.h"
#include "pad_plan_core.h"
#include "pad_seats.h"
#include "mp5_settings.h"
#include "vita_options.h"
#include "controls_layout.h"
#include "../../../include/port/touch_pad.h"
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/kernel/sysmem.h>
#include <string.h>

_Static_assert(SCE_CTRL_CROSS == MPB_CROSS && SCE_CTRL_CIRCLE == MPB_CIRCLE && SCE_CTRL_SQUARE == MPB_SQUARE && SCE_CTRL_TRIANGLE == MPB_TRIANGLE, "button bits");
_Static_assert(SCE_CTRL_L1 == MPB_L1 && SCE_CTRL_R1 == MPB_R1 && SCE_CTRL_L2 == MPB_L2 && SCE_CTRL_R2 == MPB_R2, "shoulder bits");
_Static_assert(SCE_CTRL_START == MPB_START && SCE_CTRL_SELECT == MPB_SELECT && SCE_CTRL_UP == MPB_UP && SCE_CTRL_LEFT == MPB_LEFT, "misc bits");

#define CH_MAX 4
#define TAP_BUFFERS 16             /* about 266 ms of 60 Hz samples: covers the longest game steps */
#define TAP_GAP_US 250000ull

static volatile int s_inited, s_resume_pending;
static int s_pstv, s_back_ready;
static SceTouchPanelInfo s_back, s_front;
static int s_front_ready;
static uint8_t s_paired[CH_MAX + 1], s_type[CH_MAX + 1];   /* indexed by sceCtrl port 1..4 */
static SceCtrlData s_raw[CH_MAX + 1];                        /* this frame's samples of ports 0..4 (read once per frame, at channel 0) */
static uint64_t s_last_stamp[CH_MAX + 1];
static mp5_tap_state s_tap[CH_MAX + 1];
static mp5_plan_out s_plan;
static int s_raw_ok[CH_MAX + 1];
static unsigned s_poll;
static mp5_extra_pad_fn s_extra[CH_MAX];
static uint8_t s_touch, s_rear;
static int s_tap_starts;
static uint8_t s_motor_cmd[CH_MAX], s_motor_sent[CH_MAX];   /* indexed by DEVICE (the pad that shakes), not by seat */
static unsigned s_motor_tick[CH_MAX];
static int8_t s_motor_port[CH_MAX];                          /* sceCtrl port the running rumble of a device was sent to */
static uint32_t s_seat_gen;
static int s_planned;                                        /* frame_update has run at least once (s_plan is valid) */

void mp5_padmap_init(void)
{
    if (__atomic_load_n(&s_inited, __ATOMIC_ACQUIRE)) return;
    mp5s_load();
#ifdef __vita__
    /* MiniVitaTV puts a handheld in PS TV mode: still a Vita by model, with built-in controls and touch panels. */
    s_pstv = sceKernelIsPSVitaTV() > 0 && sceKernelGetModelForCDialog() == SCE_KERNEL_MODEL_VITATV;
#else
    s_pstv = sceKernelIsPSVitaTV() > 0;
#endif
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG_WIDE);   /* ports 1..4: PS TV pads, and a handheld's plugin pads (ds34vita / MiniVitaTV) */
    mp5_plan_reset();
    /* the rear panel exists on a handheld only; the calls fail on a PS TV and rear touch stays off */
    s_back_ready = !s_pstv && sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START) >= 0 &&
                   sceTouchGetPanelInfo(SCE_TOUCH_PORT_BACK, &s_back) >= 0;
    s_front_ready = !s_pstv && sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START) >= 0 &&
                    sceTouchGetPanelInfo(SCE_TOUCH_PORT_FRONT, &s_front) >= 0;
    __atomic_store_n(&s_inited, 1, __ATOMIC_RELEASE);
}

void mp5_vita_pad_power_resume(void)
{
    __atomic_store_n(&s_resume_pending, 1, __ATOMIC_RELEASE);
}

int mp5_padmap_is_pstv(void) { return s_pstv; }

static void refresh_ports(int force)
{
    SceCtrlPortInfo info;
    int i;
    if (!force && (s_poll++ % 6u) != 0u) return;
    memset(&info, 0, sizeof info);
    if (sceCtrlGetControllerPortInfo(&info) < 0) return;
    for (i = 1; i <= CH_MAX; i++) { s_type[i] = info.port[i]; s_paired[i] = info.port[i] != 0; }
}

/* a custom layout with a button on Rear Touch needs the panel read even while the Rear Touch setting is Off */
static int custom_uses_rear(void)
{
    int r;
    if (mp5s_get(MP5S_LAYOUT) != MP5_LAYOUT_CUSTOM) return 0;
    for (r = 0; r < MP5_CUSTOM_BIND_COUNT; r++) if (mp5s_custom_bind_get(r) == VS_REAR) return 1;
    return 0;
}

static uint8_t rear_mask(void)
{
    SceTouchData t;
    int width, n;
    uint8_t m = 0;
    if (!s_back_ready || (mp5s_get(MP5S_REAR) == MP5_REAR_OFF && !custom_uses_rear())) return 0;
    width = s_back.maxDispX - s_back.minDispX;
    memset(&t, 0, sizeof t);
    if (width > 0 && sceTouchPeek(SCE_TOUCH_PORT_BACK, &t, 1) >= 1)
        for (n = 0; n < (int) t.reportNum; n++) m |= ((int) t.report[n].x - s_back.minDispX) * 2 < width ? 1u : 2u;
    return m;
}

void mp5_padmap_tap_starts(int on) { s_tap_starts = on != 0; }

/* One finger on the picture, for the menus (port/runtime/touch_ui.c): in screen pixels, the Screen Zoom setting taken out.  A touch that began in a corner
 * (Start / Cancel) or with two fingers is none; the finger must leave the screen before the next one counts. */
static void menu_finger(const SceTouchData* t, uint8_t corners)
{
    static int skip;
    const int w = s_front.maxDispX - s_front.minDispX, h = s_front.maxDispY - s_front.minDispY;
    if (t->reportNum == 0) {
        if (!skip) PortTouchFinger(0, 0.0f, 0.0f);
        skip = 0;
        return;
    }
    if (skip) return;
    if (corners || t->reportNum > 1 || w <= 0 || h <= 0) { skip = 1; PortTouchDrop(); return; }
    {
        const float z = 100.0f / (float) mp5s_zoom_pct();
        const float x = ((float) t->report[0].x - s_front.minDispX) * 960.0f / (float) w, y = ((float) t->report[0].y - s_front.minDispY) * 544.0f / (float) h;
        PortTouchFinger(1, 480.0f + (x - 480.0f) * z, 272.0f + (y - 272.0f) * z);
    }
}

static uint8_t touch_mask(void)
{
    SceTouchData t;
    int n;
    uint8_t m = 0;
    PortTouchEnable(!s_pstv && s_front_ready && mp5s_get(MP5S_TOUCH) == 0 && !s_tap_starts);
    if (s_pstv || !s_front_ready || (mp5s_get(MP5S_TOUCH) != 0 && !s_tap_starts)) return 0;
    memset(&t, 0, sizeof t);
    if (s_tap_starts) return sceTouchPeek(SCE_TOUCH_PORT_FRONT, &t, 1) >= 1 && t.reportNum > 0 ? MP5_TOUCH_TL : 0;
    if (sceTouchPeek(SCE_TOUCH_PORT_FRONT, &t, 1) < 1) return 0;
    for (n = 0; n < (int) t.reportNum; n++)
        m |= mp5_touch_zones((int) t.report[n].x - s_front.minDispX, (int) t.report[n].y - s_front.minDispY,
                             s_front.maxDispX - s_front.minDispX, s_front.maxDispY - s_front.minDispY);
    menu_finger(&t, m);
    return m;
}

void mp5_padmap_set_extra(int ch, mp5_extra_pad_fn fn) { if (ch > 0 && ch < CH_MAX) s_extra[ch] = fn; }

int mp5_padmap_pad_count(void)
{
    int i, n = 1;
    for (i = 1; i < CH_MAX; i++) n += (s_plan.src[i] >= 0 || s_extra[i]) ? 1 : 0;
    return n;
}

/* The buttons of this step from all samples since the previous step (mp5_tap_latch).  After a hitch (more than TAP_GAP_US) or an intercepted sample
 * (system menu) the old samples are dropped and only the newest one counts.  MP5_PAD_LATCH=0 (config.txt, test builds): newest sample only. */
static uint32_t latch_taps(const SceCtrlData* pads, int count, int newest, uint64_t* last_stamp, mp5_tap_state* tap)
{
    const uint64_t newest_ts = pads[newest].timeStamp;
    const uint64_t since = *last_stamp;
    const int newest_blocked = (pads[newest].buttons & 0x00010000u) != 0u;
    const int gap = (since != 0u) && (newest_ts < since || (newest_ts - since) > TAP_GAP_US);
    uint32_t samples[TAP_BUFFERS];
    uint64_t stamp[TAP_BUFFERS];
    int i, j, n = 0;
    *last_stamp = newest_ts;
    if (newest_blocked || since == 0u || gap || !melee_cfg_int("MP5_PAD_LATCH", 1)) {
        tap->raw = tap->out = newest_blocked ? 0u : pads[newest].buttons;
        tap->pending = 0u;
        return tap->out;
    }
    for (i = 0; i < count; i++) {   /* the new samples, oldest first */
        if (pads[i].timeStamp <= since || (pads[i].buttons & 0x00010000u) != 0u) continue;
        for (j = n; j > 0 && stamp[j - 1] > pads[i].timeStamp; j--) { stamp[j] = stamp[j - 1]; samples[j] = samples[j - 1]; }
        stamp[j] = pads[i].timeStamp;
        samples[j] = pads[i].buttons;
        n++;
    }
    return mp5_tap_latch(tap, samples, n);
}

static int read_ctrl_port(int port, int use_ext2, SceCtrlData* out, uint64_t* last_stamp, mp5_tap_state* tap)
{
    SceCtrlData buf[TAP_BUFFERS];
    int got, newest, i;
    memset(buf, 0, sizeof buf);
    got = use_ext2 ? sceCtrlPeekBufferPositiveExt2(port, buf, TAP_BUFFERS)
                   : sceCtrlPeekBufferPositive(port, buf, TAP_BUFFERS);
    if (got < 1) {
        *last_stamp = 0;
        return 0;
    }
    if (got > TAP_BUFFERS) got = TAP_BUFFERS;
    newest = 0;
    for (i = 1; i < got; i++) {
        if (buf[i].timeStamp > buf[newest].timeStamp) newest = i;
    }
    *out = buf[newest];
    out->buttons = latch_taps(buf, got, newest, last_stamp, tap);
    if (buf[newest].buttons & 0x00010000u) {
        out->buttons = 0;
        out->lx = out->ly = out->rx = out->ry = 128;
        out->lt = out->rt = 0;
    }
    return 1;
}

/* Once per frame (at channel 0): sample port 0 and every paired port 1..4, then let the planner decide who plays which channel. */
static void frame_update(void)
{
    mp5_plan_in in;
    int p;
    if (__atomic_exchange_n(&s_resume_pending, 0, __ATOMIC_ACQ_REL)) {
        int d;
        for (d = 0; d < CH_MAX; d++) {
            s_motor_sent[d] = 0;
            s_motor_tick[d] = 0;
            s_motor_cmd[d] = 0;
        }
        memset(s_last_stamp, 0, sizeof s_last_stamp);
        sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
        sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG_WIDE);
        if (s_front_ready) sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START);
        if (s_back_ready) sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START);
        refresh_ports(1);
    } else {
        refresh_ports(0);
    }
    memset(&in, 0, sizeof in);
    in.pstv = (uint8_t) s_pstv;
    in.mode = (uint8_t) mp5s_get(MP5S_PADS);
    memset(s_raw, 0, sizeof s_raw);
    if (!s_pstv) {
        s_raw_ok[0] = read_ctrl_port(0, 0, &s_raw[0], &s_last_stamp[0], &s_tap[0]);
    } else {
        s_raw_ok[0] = 0;
        s_last_stamp[0] = 0;
    }
    if (!s_pstv && s_raw_ok[0]) { s_rear = rear_mask(); s_touch = touch_mask(); }
    else { s_rear = 0; s_touch = 0; }
    for (p = 1; p <= CH_MAX; p++) {
        s_raw_ok[p] = 0;
        if (!s_paired[p]) { s_last_stamp[p] = 0; continue; }
        if (!read_ctrl_port(p, 1, &s_raw[p], &s_last_stamp[p], &s_tap[p])) { refresh_ports(1); continue; }
        s_raw_ok[p] = 1;
        in.paired[p] = 1;
        in.buttons[p] = s_raw[p].buttons;
    }
    in.buttons[0] = s_raw[0].buttons;
    mp5_plan_step(&in, &s_plan);
    s_planned = 1;
    if (s_pstv) s_raw_ok[0] = 0;
}

/* Devices with a pad now (bit d = device d), what mp5_seats_begin_session binds. */
unsigned mp5_padmap_device_mask(void)
{
    unsigned m = 0;
    int d;
    mp5_padmap_init();
    if (!s_planned) frame_update();
    for (d = 0; d < CH_MAX; d++) if (s_plan.src[d] >= 0 || (d > 0 && s_extra[d])) m |= 1u << d;
    return m;
}

static void motor_stop_dev(int dev)
{
    if (s_motor_sent[dev] && s_motor_port[dev] > 0) {
        SceCtrlActuator a;
        memset(&a, 0, sizeof a);
        sceCtrlSetActuator(s_motor_port[dev], &a);
    }
    s_motor_sent[dev] = 0; s_motor_tick[dev] = 0; s_motor_cmd[dev] = 0;
}

/* A binding changed (session began / ended, lobby swapped pads): rumble that was running for the old owner stops at once. */
static void seat_sync(void)
{
    uint32_t g = mp5_seats_generation();
    int d;
    if (g == s_seat_gen) return;
    s_seat_gen = g;
    for (d = 0; d < CH_MAX; d++) motor_stop_dev(d);
}

/* Reads the pad of DEVICE dev (0..3) into a GameCube pad; 1 when it is there. */
static int read_device(int dev, mp5_gcpad* out)
{
    mp5_hw_sample hw;
    mp5_map_opts op;
    int custom_binds[MP5_CUSTOM_BIND_COUNT], i;
    const SceCtrlData* d;
    int src = s_plan.src[dev];
    if (src < 0 || !s_raw_ok[src]) return (dev > 0 && s_extra[dev]) ? s_extra[dev](dev, out) : 0;
    d = &s_raw[src];
    memset(&hw, 0, sizeof hw);
    hw.buttons = d->buttons;
    hw.lx = d->lx; hw.ly = d->ly; hw.rx = d->rx; hw.ry = d->ry;
    hw.pstv = (uint8_t) (s_pstv || src != 0);         /* a pad on ports 1..4 is a DualShock, even next to a handheld */
    if (hw.pstv) { hw.lt = d->lt; hw.rt = d->rt; }
    if (!s_pstv && dev == 0) {                         /* the Vita itself: rear panel, front touch, and the triggers of a merged pad (ds34vita) */
        hw.rear = s_rear;
        hw.touch = s_touch;
        if (s_plan.mirror > 0 && s_raw_ok[s_plan.mirror]) {
            hw.lt = s_raw[s_plan.mirror].lt;
            hw.rt = s_raw[s_plan.mirror].rt;
            hw.buttons |= s_raw[s_plan.mirror].buttons & (MPB_L2 | MPB_R2 | MPB_L3 | MPB_R3);
        }
    }
    op.layout = mp5s_get(MP5S_LAYOUT); op.rear = mp5s_get(MP5S_REAR);
    op.stick_pct = mp5s_stick_scale_pct(); op.dpad_stick = mp5s_get(MP5S_DPAD) == 0;
    op.deadzone_pct = mp5s_deadzone_pct();
    for (i = 0; i < MP5_CUSTOM_BIND_COUNT; i++) custom_binds[i] = mp5s_custom_bind_get(i);
    op.custom_binds = (op.layout == MP5_LAYOUT_CUSTOM) ? custom_binds : NULL;
    mp5_pad_map_ex(&hw, &op, out);
    if (!s_pstv && dev == 0) {                         /* menus: a tap as presses of this pad */
        int8_t sx = out->sx, sy = out->sy;
        const uint16_t b = PortTouchPad(&sx, &sy);
        out->buttons |= b;
        out->sx = sx; out->sy = sy;
        if (b & MPG_A) out->ax = 255;
        if (b & MPG_B) out->ay = 255;
        if (b & MPG_L) out->tl = 255;
        if (b & MPG_R) out->tr = 255;
    }
    return 1;
}

/* Fills one game SEAT (GameCube channel 0..3); returns 1 when a local pad plays it, 0 for a remote seat or a seat without a pad.  Call once per PADRead,
 * seat 0 first (it samples the hardware for the frame).  Offline the seat is the device: unchanged from V2b. */
int mp5_padmap_read(int ch, mp5_gcpad* out)
{
    int dev;
    if (ch < 0 || ch >= CH_MAX) return 0;
    mp5_padmap_init();
    if (ch == 0) frame_update();
    seat_sync();
    dev = mp5_seats_dev(ch);
    return dev >= 0 ? read_device(dev, out) : 0;
}

static void motor_dev(int dev, unsigned cmd)
{
    int port;
    s_motor_cmd[dev] = (uint8_t) cmd;
    /* PS TV: device n drives port n+1.  Handheld: player 1's rumble goes to the pad that is merged into it; the Vita itself has no motor. */
    port = s_plan.src[dev];
    if (!s_pstv && dev == 0) port = s_plan.mirror;
    if (port <= 0 || !s_paired[port]) { motor_stop_dev(dev); return; }
    {
        SceCtrlActuator a;
        int on = cmd == 1u && mp5s_get(MP5S_VIBRATION) == 0;
        memset(&a, 0, sizeof a);
        if (on) {
            if (s_motor_sent[dev] && s_motor_port[dev] == port && ++s_motor_tick[dev] < 20u) return;   /* pads time a command out: re-sent every 20 calls while it lasts */
            a.small = (s_type[port] == SCE_CTRL_TYPE_DS3) ? 1 : 200;     /* DualShock 3's small motor is binary */
            a.large = 200;
            s_motor_sent[dev] = 1; s_motor_tick[dev] = 0; s_motor_port[dev] = (int8_t) port;
            sceCtrlSetActuator(port, &a);
        } else if (s_motor_sent[dev]) {
            s_motor_sent[dev] = 0;
            sceCtrlSetActuator(s_motor_port[dev] > 0 ? s_motor_port[dev] : port, &a);
        }
    }
}

/* PADControlMotor(seat, cmd).  Per-seat routing: the command reaches the pad that plays that seat; a seat of another console (or without a pad) is ignored,
 * so a console never shakes for someone else's character. */
void mp5_padmap_motor(int ch, unsigned cmd)
{
    int dev;
    if (ch < 0 || ch >= CH_MAX) return;
    seat_sync();
    dev = mp5_seats_dev(ch);
    if (dev < 0) return;
    motor_dev(dev, cmd);
}

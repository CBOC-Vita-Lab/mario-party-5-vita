/* pad_map.c + pad_seats.c + pad_plan_core.c against fake sceCtrl: seat-routed reads and per-seat rumble on a PS TV with four pads. */
#include "pad_map.h"
#include "pad_seats.h"
#include <psp2/ctrl.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
static SceCtrlPortInfo g_info; static SceCtrlData g_pad[5]; static int g_act[5], g_acts; static int g_pstv = 1;
int sceCtrlSetSamplingMode(int m) { (void) m; return 0; }
int sceCtrlSetSamplingModeExt(int m) { (void) m; return 0; }
int sceCtrlGetControllerPortInfo(SceCtrlPortInfo* i) { *i = g_info; return 0; }
int sceCtrlPeekBufferPositive(int p, SceCtrlData* d, int n) { (void) n; *d = g_pad[p]; return 1; }
int sceCtrlPeekBufferPositiveExt2(int p, SceCtrlData* d, int n) { (void) n; *d = g_pad[p]; return 1; }
int sceCtrlSetActuator(int p, const SceCtrlActuator* a) { g_act[p] = a->large; g_acts++; return 0; }
int sceTouchSetSamplingState(int a, int b) { (void) a; (void) b; return -1; }
int sceTouchGetPanelInfo(int a, void* b) { (void) a; (void) b; return -1; }
void PortTouchFinger(int down, float x, float y) { (void) down; (void) x; (void) y; }
void PortTouchDrop(void) {}
void PortTouchEnable(int on) { (void) on; }
uint16_t PortTouchPad(int8_t* sx, int8_t* sy) { (void) sx; (void) sy; return 0; }
int sceTouchPeek(int a, void* b, int c) { (void) a; (void) b; (void) c; return 0; }
int sceKernelIsPSVitaTV(void) { return g_pstv; }
int melee_cfg_int(const char* key, int fallback) { (void) key; return fallback; }
static void frame(void) { mp5_gcpad p; mp5_padmap_read(0, &p); }
int main(void)
{
    mp5_gcpad p;
    int i;
    for (i = 1; i <= 4; i++) { g_info.port[i] = SCE_CTRL_TYPE_DS3 + 1; g_pad[i].lx = g_pad[i].ly = g_pad[i].rx = g_pad[i].ry = 128; }
    g_pad[2].buttons = SCE_CTRL_CROSS;                       /* pad on port 2 = device 1 holds A */
    g_pad[4].buttons = SCE_CTRL_SQUARE;                      /* pad on port 4 = device 3 holds X */
    mp5_padmap_init(); frame();
    /* offline identity: seat n reads device n, rumble of seat 1 goes to port 2 */
    for (i = 0; i < 4; i++) assert(mp5_padmap_read(i, &p) == 1);
    mp5_padmap_read(1, &p); assert(p.buttons & MPG_A);
    mp5_padmap_motor(1, 1); assert(g_act[2] == 200 && !g_act[1] && !g_act[3]);
    mp5_padmap_motor(1, 0); assert(g_act[2] == 0);
    assert(mp5_padmap_device_mask() == 0xF);
    /* session: this console owns seats 1 and 3: devices 0 and 1 fill them (pad on port 1 -> seat 1, port 2 -> seat 3) */
    assert(mp5_seats_begin_session(0xA, mp5_padmap_device_mask()) == 2);
    frame();
    assert(mp5_padmap_read(0, &p) == 0 && mp5_padmap_read(2, &p) == 0);               /* remote seats: nothing local */
    assert(mp5_padmap_read(3, &p) == 1 && (p.buttons & MPG_A));                        /* seat 3 = device 1 = port 2 (holds A) */
    assert(mp5_padmap_read(1, &p) == 1 && !(p.buttons & MPG_A));                       /* seat 1 = device 0 = port 1 */
    memset(g_act, 0, sizeof g_act);
    mp5_padmap_motor(0, 1); mp5_padmap_motor(2, 1); assert(!g_act[1] && !g_act[2] && !g_act[3] && !g_act[4]);   /* remote seats never shake */
    mp5_padmap_motor(1, 1); assert(g_act[1] == 200 && !g_act[2]);                       /* seat 1 -> port 1 */
    mp5_padmap_motor(3, 1); assert(g_act[2] == 200);                                    /* seat 3 -> port 2 */
    /* a lobby swap stops the rumble that belonged to the old binding */
    assert(mp5_seats_assign(1, 1));
    mp5_padmap_read(1, &p); assert(g_act[1] == 0 && g_act[2] == 0);
    assert(mp5_padmap_read(1, &p) == 1 && (p.buttons & MPG_A));
    /* session end: identity again, rumble stopped */
    mp5_padmap_motor(1, 1); assert(g_act[2] == 200);
    mp5_seats_end_session(); mp5_padmap_read(0, &p); assert(g_act[2] == 0);
    for (i = 0; i < 4; i++) assert(mp5_padmap_read(i, &p) == 1);
    /* PS TV with pads on ports 1 and 3 only: offline gap stays a gap; session owning seats 0,1 compacts them */
    g_info.port[2] = 0; g_info.port[4] = 0; frame();
    assert(mp5_padmap_read(0, &p) == 1 && mp5_padmap_read(1, &p) == 0 && mp5_padmap_read(2, &p) == 1);
    assert(mp5_padmap_device_mask() == 0x5 && mp5_seats_begin_session(0x3, 0x5) == 2);
    assert(mp5_padmap_read(1, &p) == 1 && mp5_padmap_read(2, &p) == 0);
    puts("seat pads ok");
    return 0;
}

/* MP5 host runtime: scripted VITA pad (V2b).  The pad script command
 *     vita [pP] BUTTONS [lx ly rx ry] [key=value ...]  [hold N] [gap N]
 * feeds a Vita sample through the same mapper the console build uses (vita/src/pad_map_core.c + ui/controls_layout.c), so the game sees exactly the GameCube
 * pad a Vita would produce.  BUTTONS: CROSS CIRCLE SQUARE TRIANGLE L R (handheld shoulders) L1 R1 L2 R2 START SELECT UP DOWN LEFT RIGHT L3 R3 NONE joined by +.
 * Sticks are raw 0..255 (128 centre, y down) like sceCtrl.  Keys: layout=0|1 (Standard, Nintendo-style), rear=0|1|2, rearbits=1|2|3 (touch halves held),
 * pstv=1, lt=N, rt=N (analog triggers), dpad=0|1 (D-pad Moves, default 1), stick=60..150, touch=1|2|3 (front corner zones).  Defaults come from the settings file
 * ($MP5_CONFIG) where one exists, so a config with control_layout=nintendo is honoured.  Every mapped result is logged as "[vita-pad]". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <dolphin.h>
#include "host.h"
#include "../config/mp5_settings.h"
#include "../vita/src/pad_map_core.c"
#include "../vita/src/ui/controls_layout.c"

static uint32_t vbtn(const char* t)
{
    static const struct { const char* n; uint32_t v; } tb[] = {
        { "CROSS", MPB_CROSS }, { "CIRCLE", MPB_CIRCLE }, { "SQUARE", MPB_SQUARE }, { "TRIANGLE", MPB_TRIANGLE }, { "L", MPB_L2 }, { "R", MPB_R2 },
        { "L1", MPB_L1 }, { "R1", MPB_R1 }, { "L2", MPB_L2 }, { "R2", MPB_R2 }, { "START", MPB_START }, { "SELECT", MPB_SELECT },
        { "UP", MPB_UP }, { "DOWN", MPB_DOWN }, { "LEFT", MPB_LEFT }, { "RIGHT", MPB_RIGHT }, { "L3", MPB_L3 }, { "R3", MPB_R3 }, { "NONE", 0 } };
    uint32_t v = 0; char buf[128]; unsigned i;
    snprintf(buf, sizeof buf, "%s", t);
    for (char* p = strtok(buf, "+|"); p; p = strtok(NULL, "+|")) {
        int ok = 0;
        for (i = 0; i < sizeof tb / sizeof *tb; i++) if (!strcasecmp(p, tb[i].n)) { v |= tb[i].v; ok = 1; }
        if (!ok) host_log("vita pad: unknown button '%s'", p);
    }
    return v;
}

int host_vita_emul(int pad, char** t, int n, u16* b, s8* sx, s8* sy, s8* cx, s8* cy)
{
    mp5_hw_sample hw;
    mp5_map_opts op;
    mp5_gcpad o;
    int custom_binds[MP5_CUSTOM_BIND_COUNT];
    int i, nums = 0, v[4] = { 128, 128, 128, 128 };
    memset(&hw, 0, sizeof hw);
    op.layout = mp5s_get(MP5S_LAYOUT); op.rear = mp5s_get(MP5S_REAR); op.stick_pct = mp5s_stick_scale_pct(); op.dpad_stick = mp5s_get(MP5S_DPAD) == 0;
    op.deadzone_pct = mp5s_deadzone_pct();
    for (i = 0; i < MP5_CUSTOM_BIND_COUNT; i++) custom_binds[i] = mp5s_custom_bind_get(i);
    op.custom_binds = custom_binds;
    if (n > 0) hw.buttons = vbtn(t[0]);
    for (i = 1; i < n; i++) {
        char* eq = strchr(t[i], '=');
        if (!strcmp(t[i], "hold") || !strcmp(t[i], "gap")) { i++; continue; }
        if (!eq) { if ((isdigit((unsigned char) t[i][0]) || t[i][0] == '-') && nums < 4) v[nums++] = atoi(t[i]); continue; }
        *eq = 0;
        if (!strcmp(t[i], "layout")) op.layout = atoi(eq + 1);
        else if (!strcmp(t[i], "rear")) op.rear = atoi(eq + 1);
        else if (!strcmp(t[i], "rearbits")) hw.rear = (uint8_t) atoi(eq + 1);
        else if (!strcmp(t[i], "pstv")) hw.pstv = (uint8_t) atoi(eq + 1);
        else if (!strcmp(t[i], "lt")) hw.lt = (uint8_t) atoi(eq + 1);
        else if (!strcmp(t[i], "rt")) hw.rt = (uint8_t) atoi(eq + 1);
        else if (!strcmp(t[i], "dpad")) op.dpad_stick = atoi(eq + 1) != 0;
        else if (!strcmp(t[i], "stick")) op.stick_pct = atoi(eq + 1);
        else if (!strcmp(t[i], "deadzone")) op.deadzone_pct = atoi(eq + 1);
        else if (!strcmp(t[i], "touch")) hw.touch = (uint8_t) atoi(eq + 1);
        *eq = '=';
    }
    hw.lx = (uint8_t) v[0]; hw.ly = (uint8_t) v[1]; hw.rx = (uint8_t) v[2]; hw.ry = (uint8_t) v[3];
    if (hw.rear == 0 && op.rear == 0) hw.rear = 0;
    mp5_pad_map_ex(&hw, &op, &o);
    *b = o.buttons; *sx = o.sx; *sy = o.sy; *cx = o.cx; *cy = o.cy;
    fprintf(stderr, "[vita-pad] pad %d: vita %06x sticks %d %d %d %d -> GC %04x stick %d %d c %d %d trig L %d R %d (layout %d dpad %d)\n", pad, (unsigned) hw.buttons,
            v[0], v[1], v[2], v[3], o.buttons, o.sx, o.sy, o.cx, o.cy, o.tl, o.tr, op.layout, op.dpad_stick);
    return 1;
}

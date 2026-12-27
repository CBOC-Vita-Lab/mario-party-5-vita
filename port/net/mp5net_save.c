/* mp5net_save: see mp5net_save.h.  Pure data code: unit-tested on the host without the game (tests/save_merge_test.c). */
#include <stdio.h>
#include <string.h>
#include "mp5net_save.h"

static struct {
    int active;
    GWCOMMON base;
    u32 played[4];
    u16 chars;
} S;

int mp5net_save_active(void) { return S.active; }

void mp5net_save_begin(const GWCOMMON *session_start)
{
    memset(&S, 0, sizeof S);
    memcpy(&S.base, session_start, sizeof S.base);
    S.active = 1;
}

void mp5net_save_note_minigame(int mg_no)
{
    if (!S.active || mg_no < 0 || mg_no >= 128) return;
    S.played[mg_no >> 5] |= 1u << (mg_no & 31);
}

void mp5net_save_note_char(int char_no)
{
    if (!S.active || char_no < 0 || char_no >= 10) return;
    S.chars |= (u16)(1u << char_no);
}

static int add(char *rep, int cap, int *len, const char *s)
{
    int n = (int)strlen(s);
    if (!rep || cap <= 0) return 0;
    if (*len + n + 2 >= cap) return 0;
    if (*len) rep[(*len)++] = ' ';
    memcpy(rep + *len, s, (size_t)n);
    *len += n;
    rep[*len] = 0;
    return 1;
}

static u16 clamp16(u32 v, u32 max) { return (u16)(v > max ? max : v); }

int mp5net_save_merge(GWCOMMON *own, const GWCOMMON *end, char *report, int cap)
{
    int changed = 0, len = 0, b, c, i;
    char t[48];
    if (report && cap > 0) report[0] = 0;
    if (!S.active) return 0;
    /* minigames played: unlock them in the console's own save */
    for (i = 0; i < 4; i++) {
        u32 add_bits = S.played[i] & ~own->mgUnlock[i];
        if (add_bits) {
            own->mgUnlock[i] |= add_bits;
            changed++;
            snprintf(t, sizeof t, "mgUnlock[%d]", i);
            add(report, cap, &len, t);
        }
    }
    if (end->totalStar > S.base.totalStar) {   /* Star Bank stars earned this party */
        u32 v = (u32)own->totalStar + (u32)(end->totalStar - S.base.totalStar);
        own->totalStar = clamp16(v, 65535);
        changed++;
        add(report, cap, &len, "totalStar");
    }
    /* plays per board (the party counts for every console) */
    for (b = 0; b < 10; b++) {
        if (end->playNum[b] > S.base.playNum[b]) {
            u32 d = (u32)(end->playNum[b] - S.base.playNum[b]);
            u16 v = clamp16((u32)own->playNum[b] + d, 9999);
            if (v != own->playNum[b]) { own->playNum[b] = v; changed++; snprintf(t, sizeof t, "playNum[%d]", b); add(report, cap, &len, t); }
        }
    }
    /* minigame records: the party moved the record away from its starting value; keep the better of the two in the direction it moved */
    for (i = 0; i < 12; i++) {
        u32 a = S.base.mgRecord[i], e = end->mgRecord[i], o = own->mgRecord[i], v = o;
        if (e > a) { if (e > o) v = e; }
        else if (e < a) { if (e < o) v = e; }
        if (v != o) { own->mgRecord[i] = v; changed++; snprintf(t, sizeof t, "mgRecord[%d]", i); add(report, cap, &len, t); }
    }
    /* the characters this console's seats played */
    for (c = 0; c < 10; c++) {
        if (!(S.chars >> c & 1)) continue;
        for (b = 0; b < 10; b++) {
            if (end->charPlayNum[b][c] > S.base.charPlayNum[b][c]) {
                u32 d = (u32)(end->charPlayNum[b][c] - S.base.charPlayNum[b][c]);
                u16 v = clamp16((u32)own->charPlayNum[b][c] + d, 999);
                if (v != own->charPlayNum[b][c]) { own->charPlayNum[b][c] = v; changed++; snprintf(t, sizeof t, "charPlayNum[%d][%d]", b, c); add(report, cap, &len, t); }
            }
            if (end->boardMaxStar[b][c] > own->boardMaxStar[b][c] && end->boardMaxStar[b][c] > S.base.boardMaxStar[b][c]) {
                own->boardMaxStar[b][c] = end->boardMaxStar[b][c]; changed++;
                snprintf(t, sizeof t, "boardMaxStar[%d][%d]", b, c); add(report, cap, &len, t);
            }
            if (end->boardMaxCoin[b][c] > own->boardMaxCoin[b][c] && end->boardMaxCoin[b][c] > S.base.boardMaxCoin[b][c]) {
                own->boardMaxCoin[b][c] = end->boardMaxCoin[b][c]; changed++;
                snprintf(t, sizeof t, "boardMaxCoin[%d][%d]", b, c); add(report, cap, &len, t);
            }
        }
    }
    S.active = 0;
    return changed;
}

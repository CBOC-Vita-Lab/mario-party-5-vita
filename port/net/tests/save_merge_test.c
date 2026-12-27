/* M2-4 unit test: mp5net_save_merge changes ONLY the listed fields.  Build: tests/save_merge_test.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp5net_save.h"

static unsigned long long rs = 88172645463325252ull;
static unsigned rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (unsigned)(rs >> 16); }
static void fill(void *p, size_t n) { unsigned char *q = p; size_t i; for (i = 0; i < n; i++) q[i] = (unsigned char)rnd(); }

int main(void)
{
    int it, fails = 0;
    for (it = 0; it < 2000; it++) {
        GWCOMMON base, end, own, before;
        char rep[400];
        int b, c, i, changed;
        fill(&base, sizeof base); fill(&own, sizeof own);
        for (b = 0; b < 10; b++) for (c = 0; c < 10; c++) { base.boardMaxStar[b][c] = rnd() % 30; own.boardMaxStar[b][c] = rnd() % 30; base.charPlayNum[b][c] = rnd() % 50; own.charPlayNum[b][c] = rnd() % 900; }
        for (b = 0; b < 10; b++) { base.playNum[b] = rnd() % 100; own.playNum[b] = rnd() % 9990; }
        memcpy(&end, &base, sizeof end);
        /* the party: a few plays, records, stars */
        for (i = 0; i < 3; i++) { b = rnd() % 10; end.playNum[b]++; c = rnd() % 10; end.charPlayNum[b][c]++; end.boardMaxStar[b][c] += rnd() % 40; end.boardMaxCoin[b][c] += rnd() % 99; }
        for (i = 0; i < 12; i++) if (rnd() % 3 == 0) end.mgRecord[i] = (rnd() & 1) ? base.mgRecord[i] + rnd() % 500 : base.mgRecord[i] / 2;
        end.totalStar = base.totalStar + (rnd() % 4);
        /* things that must never travel */
        fill(end.name, sizeof end.name); end.languageNo ^= 1; end.rumbleF ^= 1; end.sdPoint[0] += 5; end.storyNo++; end.mgUnlock[0] = 0xFFFFFFFFu; end.partySaveMode ^= 1; end.partyContinue = 1;
        memcpy(&before, &own, sizeof own);
        mp5net_save_begin(&base);
        mp5net_save_note_minigame(rnd() % 100); mp5net_save_note_minigame(rnd() % 100);
        mp5net_save_note_char(rnd() % 10);
        changed = mp5net_save_merge(&own, &end, rep, sizeof rep);
        /* every byte outside the allowed arrays must be equal */
        {
            GWCOMMON a = own, o = before;
            memset(a.mgUnlock, 0, sizeof a.mgUnlock); memset(o.mgUnlock, 0, sizeof o.mgUnlock);
            memset(a.mgRecord, 0, sizeof a.mgRecord); memset(o.mgRecord, 0, sizeof o.mgRecord);
            memset(a.charPlayNum, 0, sizeof a.charPlayNum); memset(o.charPlayNum, 0, sizeof o.charPlayNum);
            memset(a.playNum, 0, sizeof a.playNum); memset(o.playNum, 0, sizeof o.playNum);
            memset(a.boardMaxStar, 0, sizeof a.boardMaxStar); memset(o.boardMaxStar, 0, sizeof o.boardMaxStar);
            memset(a.boardMaxCoin, 0, sizeof a.boardMaxCoin); memset(o.boardMaxCoin, 0, sizeof o.boardMaxCoin);
            a.totalStar = o.totalStar = 0;
            if (memcmp(&a, &o, sizeof a)) { printf("FAIL it %d: a field outside the earnings list changed\n", it); fails++; }
        }
        for (i = 0; i < 4; i++) if ((own.mgUnlock[i] & before.mgUnlock[i]) != before.mgUnlock[i]) { printf("FAIL it %d: unlock bit lost\n", it); fails++; }
        for (b = 0; b < 10; b++) for (c = 0; c < 10; c++) {
            if (own.boardMaxStar[b][c] < before.boardMaxStar[b][c] || own.boardMaxCoin[b][c] < before.boardMaxCoin[b][c]) { printf("FAIL it %d: record went down\n", it); fails++; }
            if (own.charPlayNum[b][c] != before.charPlayNum[b][c] && own.charPlayNum[b][c] < before.charPlayNum[b][c]) { printf("FAIL it %d: plays went down\n", it); fails++; }
        }
        if (changed == 0 && memcmp(&own, &before, sizeof own)) { printf("FAIL it %d: changed 0 but bytes differ\n", it); fails++; }
        if (it == 0) printf("sample report: %s (%d changes)\n", rep, changed);
        /* not active again: a second merge does nothing */
        if (mp5net_save_merge(&own, &end, NULL, 0) != 0) { printf("FAIL it %d: second merge changed something\n", it); fails++; }
    }
    printf("save_merge_test: %d failures in 2000 random parties\n", fails);
    return fails != 0;
}

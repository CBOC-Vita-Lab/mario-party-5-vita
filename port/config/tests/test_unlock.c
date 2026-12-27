/* Unlock Everything (runtime/unlock_all.c + GW_UNLOCKED in include/game/gamework.h) against the game's own gamework.c: reads count as unlocked while the
 * setting is on, the player's flags never change, what is earned meanwhile stays, a network session is left alone.  Run: unlock_test.sh */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/gamework.h"
#include "mp5_settings.h"
#undef assert
#define assert(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); exit(1); } } while (0)

static int s_session;
int host_card_session_active(void) { return s_session; }
/* what gamework.c needs from the rest of the game */
s32 _CheckFlag(u32 f) { return 0; }
void _InitFlag(void) {}
s16 HuPadStatGet(s16 p) { return 0; }
s16 curSlotNo, curBoxNo;
void SLSdSave(s16 a, s16 b, GWSDCOMMON *c) {}
void HuPadRumbleAllStop(void) {}

static int count(void) { int i, n = 0; for (i = 0; i < 128; i++) n += GWMgUnlockGet(GW_MGNO_BASE + i) == TRUE; return n; }
int main(void)
{
    static GWCOMMON c0;
    static GWSDCOMMON s0;
    int i;
    unlink("/tmp/mp5_test_unlock.ini"); mp5s_set_path("/tmp/mp5_test_unlock.ini"); mp5s_load();
    memset(&GwCommon, 0, sizeof GwCommon); memset(&GwSdCommon, 0, sizeof GwSdCommon);
    GWMgUnlockSet(GW_MGNO_BASE + 3); GWMgUnlockSet(GW_MGNO_BASE + 77);
    GwSdCommon.partFlag[1] = 5;
    /* Off: exactly the flags */
    for (i = 0; i < 128; i++) assert(GWMgUnlockGet(GW_MGNO_BASE + i) == (i == 3 || i == 77));
    assert(!GW_UNLOCKED(GwCommon.w07Unlock) && !GW_UNLOCKED(GwCommon.veryHardUnlock) && GW_SDPART_FLAG(1) == 5);
    c0 = GwCommon; s0 = GwSdCommon;
    /* On: everything reads as unlocked, at once, and not one byte of the player's data changes */
    mp5s_set(MP5S_UNLOCK, 1);
    assert(count() == 128 && GW_UNLOCKED(GwCommon.w07Unlock) == TRUE && GW_UNLOCKED(GwCommon.veryHardUnlock) == TRUE && GW_UNLOCKED(GwCommon.m562VeryHardUnlock) == TRUE);
    for (i = 0; i < 4; i++) assert((GW_SDPART_FLAG(i) & 0x1FFF) == 0x1FFF);
    assert(!memcmp(&c0, &GwCommon, sizeof c0) && !memcmp(&s0, &GwSdCommon, sizeof s0));
    /* earned while it is on: kept */
    GWMgUnlockSet(GW_MGNO_BASE + 40); GwCommon.w07Unlock = TRUE;
    /* a network session keeps its own rule */
    s_session = 1; assert(count() == 3 && !GW_UNLOCKED(GwCommon.veryHardUnlock)); s_session = 0;
    mp5s_set(MP5S_UNLOCK, 0);
    assert(count() == 3 && GWMgUnlockGet(GW_MGNO_BASE + 40) && GW_UNLOCKED(GwCommon.w07Unlock) && !GW_UNLOCKED(GwCommon.veryHardUnlock) && GW_SDPART_FLAG(1) == 5 && GW_SDPART_FLAG(0) == 0);
    puts("unlock everything ok"); return 0;
}

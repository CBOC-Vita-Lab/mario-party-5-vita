/* Unit test + cost benchmark for mp5net_digest.c (host only; not part of the game build).
 * build+run: port/net/mp5net_digest_test.sh      Stubs stand in for the game globals; a toy object manager has 200 live objects. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dolphin.h"
#include "game/gamework.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/main.h"
#include "mp5net_digest.h"

GWCOMMON GwCommon; GWSYSTEM GwSystem; GWPLAYER GwPlayer[GW_PLAYER_MAX];
u16 HuPadBtn[4], HuPadBtnDown[4], HuPadBtnRep[4], _PadBtn[4], _PadBtnDown[4];
s8 HuPadStkX[4], HuPadStkY[4], HuPadSubStkX[4], HuPadSubStkY[4], HuPadErr[4];
u8 HuPadTrigL[4], HuPadTrigR[4];
u32 GlobalCounter; s32 rnd_seed = 0xD9ED; OMOVL omcurovl; s32 omovlstat;
u32 last_rnd = 1; static u32 s_frand = 1; u32 frand_port_seed_get(void) { return s_frand; }

static HUPROCESS s_man; static OMOBJWORK s_ow; static OMOBJ s_objs[256];
static void objs_init(int n)
{
    int i;
    memset(&s_ow, 0, sizeof s_ow); memset(s_objs, 0, sizeof s_objs);
    s_ow.objMax = 256; s_ow.objData = s_objs; s_ow.objFirst = n ? 0 : OM_OBJ_NONE; s_ow.objLast = n ? n - 1 : OM_OBJ_NONE;
    for (i = 0; i < 256; i++) { s_objs[i].stat = OM_STAT_DELETED; s_objs[i].next = s_objs[i].prev = OM_OBJ_NONE; }
    for (i = 0; i < n; i++) { s_objs[i].stat = OM_STAT_ACTIVE; s_objs[i].next = (i + 1 < n) ? i + 1 : OM_OBJ_NONE; s_objs[i].prev = i - 1; s_objs[i].scale.x = s_objs[i].scale.y = s_objs[i].scale.z = 1; }
    s_man.property = &s_ow;
    mp5net_digest_objman_set(&s_man);
}
/* one scripted frame of "game": everything is a function of f */
static void step(uint32_t f)
{
    int i;
    s_frand = s_frand * 16807u % 2147483647u; GlobalCounter = f; rnd_seed = rnd_seed * 0x41C64E6D + 0x3039; last_rnd *= 2822053219u;
    HuPadBtn[0] = (f / 40) % 2 ? 0x100 : 0; HuPadStkX[0] = (s8)(f % 50);
    GwSystem.turnNo = 1 + f / 3000; GwSystem.mgNo = f / 500; GwPlayer[1].coin = 10 + (f / 97) % 40; GwPlayer[2].star = f / 1900;
    omcurovl = (OMOVL)(f / 1500); omovlstat = 0;
    for (i = 0; i < 200; i++) { s_objs[i].trans.x = (float)(f + i) * 0.37f; s_objs[i].trans.y = (float)i; s_objs[i].rot.y = (float)(f % 360); s_objs[i].mode = (f + i) & 7; }
}
static int run(const char *log, int frames, const char *poke)
{
    int f;
    if (log) setenv("MP5_NET_DIGEST_LOG", log, 1); else unsetenv("MP5_NET_DIGEST_LOG");
    if (poke) setenv("MP5_TEST_DESYNC_AT", poke, 1); else unsetenv("MP5_TEST_DESYNC_AT");
    memset(&GwSystem, 0, sizeof GwSystem); memset(GwPlayer, 0, sizeof GwPlayer); memset(HuPadBtn, 0, sizeof HuPadBtn);
    rnd_seed = 0xD9ED; last_rnd = 1; s_frand = 1; objs_init(200);
    for (f = 1; f <= frames; f++) { step(f); mp5net_digest_frame(f); }
    return 0;
}
int main(int argc, char **argv)
{
    int bad = 0, i;
    const Mp5DigestFrame *b;
    static Mp5DigestFrame copy;
    uint32_t h1;
    if (argc >= 2) {            /* run mode: test <frames> [poke]: the env (MP5_NET_DIGEST_LOG ...) is set by the caller */
        int frames = atoi(argv[1]), f;
        if (argc >= 3) setenv("MP5_TEST_DESYNC_AT", argv[2], 1);
        rnd_seed = 0xD9ED; last_rnd = 1; s_frand = 1; objs_init(200);
        for (f = 1; f <= frames; f++) { step(f); mp5net_digest_frame(f); }
        mp5net_digest_shutdown();
        return 0;
    }
    /* every range tiles its struct and every field reacts to a change */
    objs_init(5); step(10); mp5net_digest_frame(10); copy = *mp5net_digest_last(); h1 = copy.hash;
    for (i = 0; i < (int)sizeof(GwSystem); i++) {
        ((u8 *)&GwSystem)[i] ^= 1; mp5net_digest_frame(10); b = mp5net_digest_last();
        if (b->hash == h1 || mp5net_digest_first_diff(&copy, b) < 0) { printf("FAIL: GwSystem byte %d change not seen\n", i); bad++; }
        ((u8 *)&GwSystem)[i] ^= 1;
    }
    for (i = 0; i < (int)sizeof(GWPLAYER) * 4; i++) {
        ((u8 *)GwPlayer)[i] ^= 1; mp5net_digest_frame(10); b = mp5net_digest_last();
        if (b->hash == h1) { printf("FAIL: GwPlayer byte %d change not seen\n", i); bad++; }
        ((u8 *)GwPlayer)[i] ^= 1;
    }
    mp5net_digest_frame(10); if (mp5net_digest_last()->hash != h1) { printf("FAIL: not a pure function of the state\n"); bad++; }
    GwPlayer[2].coin += 1; mp5net_digest_frame(10); b = mp5net_digest_last();
    i = mp5net_digest_first_diff(&copy, b); printf("field of a GwPlayer[2].coin change: %d = %s\n", i, mp5net_digest_field_name(i));
    if (strcmp(mp5net_digest_field_name(i), "GwPlayer[2].coin")) { printf("FAIL: wrong field name\n"); bad++; }
    GwPlayer[2].coin -= 1;
    s_objs[3].trans.x += 1.f; mp5net_digest_frame(10); i = mp5net_digest_first_diff(&copy, mp5net_digest_last()); printf("object move: %s\n", mp5net_digest_field_name(i));
    if (strcmp(mp5net_digest_field_name(i), "obj[3]")) { printf("FAIL: object field\n"); bad++; }
    printf("%s (%d failures)\n", bad ? "FAILED" : "unit checks OK", bad);
    return bad != 0;
}

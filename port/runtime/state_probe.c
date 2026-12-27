/* MP5 host runtime: one-line game state for the run logs ("[state] ..."), used by the scripted runs (port/tests/playthrough.sh).
 * Test hook (host only): MP5_TEST_TURNS=N lowers the party turn count to N once the board is entered, so a scripted run reaches the
 * party results in minutes instead of hours (the game itself is untouched otherwise). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <dolphin.h>
#include "game/gamework.h"
#include "game/object.h"
#include "host.h"
#include "port/test_env.h"
#include "game/memory.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/wipe.h"
/* MP5_SKIP_STATE_LOG=<file> (port/tests/skipdraw_test.sh): one hash per frame of the state the draw path advances and the digest
 * does not cover: every model's motion times / tick / attr, texture animation and scrolling, sprite animation, the wipe counter. */
static unsigned s_hh;
static void hh(const void *p, unsigned n)
{
    const unsigned char *b = p;
    while (n--) s_hh = (s_hh ^ *b++) * 16777619u;
}
static void draw_state_log(long long frame)
{
    static FILE *f;
    static int init;
    int i;
    unsigned models, anims, sprites;
    if (!init) { const char *e = MP5_TEST_ENV("MP5_SKIP_STATE_LOG"); init = 1; f = e && *e ? fopen(e, "w") : NULL; }
    if (!f) return;
    s_hh = 2166136261u;
    for (i = 0; i < 512; i++) {
        HU3DMODEL *m = &Hu3DData[i];
        if (!m->hsf) continue;
        { /* MP5_SKIP_STATE_DUMP=<frame>: the hashed fields of every model at that frame, to find what differs */
            static long long dump = -2;
            if (dump == -2) { const char *e = MP5_TEST_ENV("MP5_SKIP_STATE_DUMP"); dump = e && *e ? atoll(e) : -1; }
            if (frame == dump) fprintf(stderr, "[dump] m%d attr=%08x mot=%08x tick=%u t=%g/%g/%g/%g pos=%g,%g,%g rot=%g,%g,%g scl=%g,%g,%g cenv=%d hook=%d\n", i,
                (unsigned) m->attr, (unsigned) m->motAttr, (unsigned) m->tick, m->motWork.time, m->motOvlWork.time, m->motShiftWork.time, m->motShapeWork.time,
                m->pos.x, m->pos.y, m->pos.z, m->rot.x, m->rot.y, m->rot.z, m->scale.x, m->scale.y, m->scale.z, m->hsf->cenvNum, !!(m->attr & HU3D_ATTR_HOOKFUNC));
        }
        hh(&i, sizeof i); hh(&m->attr, sizeof m->attr); hh(&m->motAttr, sizeof m->motAttr); hh(&m->tick, sizeof m->tick);
        hh(&m->motWork.time, 4); hh(&m->motOvlWork.time, 4); hh(&m->motShiftWork.time, 4); hh(&m->motShapeWork.time, 4);
        hh(&m->pos, sizeof m->pos); hh(&m->rot, sizeof m->rot); hh(&m->scale, sizeof m->scale);
    }
    models = s_hh; s_hh = 2166136261u;
    for (i = 0; i < 256; i++) { HU3DTEXANIM *a = &Hu3DTexAnimData[i]; if (a->modelId != HU3D_MODELID_NONE) { hh(&a->time, sizeof a->time); hh(&a->anmNo, sizeof a->anmNo); } }
    for (i = 0; i < 16; i++) { HU3DTEXSCROLL *s = &Hu3DTexScrData[i]; if (s->modelId != HU3D_MODELID_NONE) { hh(&s->pos, sizeof s->pos); hh(&s->rot, sizeof s->rot); } }
    anims = s_hh; s_hh = 2166136261u;
    for (i = 1; i < HUSPR_MAX; i++) { HUSPRITE *s = &HuSprData[i]; if (s->data && !(s->attr & HUSPR_ATTR_FUNC)) { hh(&s->time, sizeof s->time); hh(&s->animNo, sizeof s->animNo); hh(&s->attr, sizeof s->attr); } }
    hh(&wipeData.time, sizeof wipeData.time); hh(&wipeData.mode, sizeof wipeData.mode);
    sprites = s_hh;
    fprintf(f, "%lld models=%08x texanim=%08x sprites=%08x\n", frame, models, anims, sprites);
}
extern const char *host_ovl_current(void);
/* WS3 host test hook: MP5_TEST_OVL=<module>[:evtno[:stat]] jumps from the mode select straight to that module (screen inventory only: staff roll, save plates, ...) */
#undef DLL
#define DLL(name) #name,
static const char *const s_testOvlName[] = {
#include "ovl_table.h"
    0
};
#undef DLL
void host_state_print(long long frame) {
    fprintf(stderr, "[state] f%lld ovl=%s board=%d turn=%d/%d turnPlayer=%d mgNo=%d | p0 coin=%d star=%d | p1 coin=%d star=%d | p2 coin=%d star=%d | p3 coin=%d star=%d\n", frame,
        host_ovl_current(), GwSystem.boardNo, GwSystem.turnNo, GwSystem.turnMax, GwSystem.turnPlayerNo, GwSystem.mgNo,
        GwPlayer[0].coin, GwPlayer[0].star, GwPlayer[1].coin, GwPlayer[1].star, GwPlayer[2].coin, GwPlayer[2].star, GwPlayer[3].coin, GwPlayer[3].star);
}
/* every frame, from PortFrameEnd */
extern void PortTestMgLaunch(int no);
/* MP5_TEST_MASU=3,8,7,4: before every player's turn every second plain space of the board becomes the next type of the list (MASU_TYPE_*: 3 Bowser, 8 Donkey Kong,
 * 7 VS, 4 event), so that a short run meets the board's events.  MP5_TEST_CAPSULES=1 (or a list of capsule numbers): every player's empty places are filled with
 * capsules, every kind in turn. */
static void board_events(long long frame)
{
    extern int MBMasuNumGet(int layer), MBMasuTypeGet(int layer, int id), MBPlayerCapsuleAdd(int playerNo, int capsuleNo);
    extern void MBMasuTypeSet(int layer, int id, int type);
    static const signed char all[] = { 0, 1, 2, 3, 4, 5, 6, 10, 11, 12, 13, 14, 15, 16, 17, 20, 21, 22, 23, 24, 25, 30, 31, 32, 33, 34, 35, 36, 37, 38 };
    static const char *masu, *caps;
    static int init, last = -1, wait, masuNo, capNo;
    int now, i, n, list[64];
    const char *q;
    if (!init) { init = 1; masu = MP5_TEST_ENV("MP5_TEST_MASU"); caps = MP5_TEST_ENV("MP5_TEST_CAPSULES"); }
    if ((!masu && !caps) || strncmp(host_ovl_current(), "w", 1) || GwSystem.turnNo < 1) { last = -1; return; }
    now = GwSystem.turnNo * 8 + GwSystem.turnPlayerNo;
    if (now != last) { last = now; wait = 20; return; }
    if (wait == 0 || --wait) return;
    if (masu) {
        for (n = 0, q = masu; q && n < 64; q = strchr(q, ','), q = q ? q + 1 : q) list[n++] = atoi(q);
        for (i = 1; i <= MBMasuNumGet(0); i++) {
            int t = MBMasuTypeGet(0, i);
            if ((i & 1) && (t == 1 || t == 2 || t == 3 || t == 4 || t == 7 || t == 8)) MBMasuTypeSet(0, i, list[masuNo % n]);
        }
        fprintf(stderr, "[probe] f%lld: turn %d player %d: spaces are type %d\n", frame, GwSystem.turnNo, GwSystem.turnPlayerNo, list[masuNo % n]);
        masuNo++;
    }
    if (caps) {
        if (strchr(caps, ',')) for (n = 0, q = caps; q && n < 64; q = strchr(q, ','), q = q ? q + 1 : q) list[n++] = atoi(q);
        else for (n = 0; n < (int)sizeof all; n++) list[n] = all[n];
        for (i = 0; i < 4; i++) {
            int k;
            for (k = 0; k < 3 && MBPlayerCapsuleAdd(i, list[capNo % n]) >= 0; k++) { fprintf(stderr, "[probe] f%lld: player %d gets capsule %d\n", frame, i, list[capNo % n]); capNo++; }
        }
    }
}

/* Story Mode test hooks, so that a script gets to every ending without playing well.  MP5_TEST_STORYEND=wlwtwww: one letter for each board that is played, in
 * order; on turn MP5_TEST_STORYTURN (2) of it, w: the three Koopa Kids lose their coins (board won), l: the player loses them (board lost), t: that turn is the
 * last one.  A letter for the final minigame follows the boards: w gives it to the player. */
static void story_events(long long frame)
{
    static const char *plan;
    static int init, turnAt, no, done;
    const char *ovl = host_ovl_current();
    int story = ovl[0] == 'w' && ovl[1] == '0' && ovl[2] && ovl[3] == 's', i;
    if (!init) { const char *e = MP5_TEST_ENV("MP5_TEST_STORYTURN"); init = 1; plan = MP5_TEST_ENV("MP5_TEST_STORYEND"); turnAt = e && *e ? atoi(e) : 2; }
    if (!plan) return;
    if (!strcmp(ovl, "storyresultdll") || !strcmp(ovl, "storymodedll")) { if (done) { done = 0; no++; } }
    if (!strcmp(ovl, "m562dll") && no < (int) strlen(plan) && plan[no] == 'w') GwPlayer[0].mgCoinBonus = 10;
    if (!story || GwSystem.turnNo < turnAt || no >= (int) strlen(plan)) return;
    if (!done) { done = 1; fprintf(stderr, "[probe] f%lld: story board %d ends '%c' (turn %d)\n", frame, GwCommon.storyNo, plan[no], GwSystem.turnNo); }
    if (plan[no] == 'w') for (i = 1; i < 4; i++) GwPlayer[i].coin = 0;
    else if (plan[no] == 'l') GwPlayer[0].coin = 0;
    else if (GwSystem.turnMax > turnAt) GwSystem.turnMax = (u8) turnAt;
}

/* MP5_TEST_HATENA=1: whoever ends a walk is put on the board's next "?" space, so that every event of a board (w01-w07) runs in a short party;
 * =2: all four players of a turn on the same one, =3: every third one */
void PortTestHatena(int playerNo)
{
    extern int MBMasuNumGet(int layer), MBMasuTypeGet(int layer, int id);
    extern u32 MBMasuFlagGet(int layer, int id);
    extern void MBMasuPosGet(int layer, int id, HuVecF *pos), MBPlayerPosSetV(int playerNo, HuVecF *pos);
    static int mode = -1, cur, turn = -1;
    HuVecF pos;
    int i, k, num, step;
    if (mode < 0) { const char *e = MP5_TEST_ENV("MP5_TEST_HATENA"); mode = e && *e ? atoi(e) : 0; }
    if (!mode || (num = MBMasuNumGet(0)) < 1) return;
    if (mode != 2 || turn != GwSystem.turnNo || !cur) {
        for (step = mode == 3 ? 3 : 1; step > 0; step--) {
            for (k = 0, i = cur; k < num; k++) {
                i = i % num + 1;
                if ((MBMasuTypeGet(0, i) == 4 || MBMasuTypeGet(0, i) == 6) && (MBMasuFlagGet(0, i) & 0xFFFF)) break; /* 6: a "?" that is not drawn */
            }
            if (k >= num) return;
            cur = i;
        }
    }
    turn = GwSystem.turnNo;
    GwPlayer[playerNo].masuId = cur;
    MBMasuPosGet(0, cur, &pos);
    MBPlayerPosSetV(playerNo, &pos);
    fprintf(stderr, "[probe] turn %d player %d: put on ? space %d, flags %x\n", GwSystem.turnNo, playerNo, cur, (unsigned) MBMasuFlagGet(0, cur));
}

/* MP5_TEST_FAST_CHECK=1 (Settings > Computer Turns): for every board event in a computer's turn with a person in the party, how many steps it took and in how
 * many of them the turn ran fast (must be none), and what it did to the persons.  The same for the steps in which the game reads a person's button in somebody
 * else's turn (the Chain Chomp's victim).  Read by port/tests/fast_events_test.sh. */
extern int PortFastRunning(void);
static struct { int on, depth, no, player, steps, fast, coin[4], star[4], masu[4], mode[4]; s8 caps[4][3]; } s_ev;
static int s_person = -1, s_person_steps, s_person_fast;
static int fast_check(void) { static int on = -1; if (on < 0) { const char *e = MP5_TEST_ENV("MP5_TEST_FAST_CHECK"); on = e && *e == '1'; } return on; }
static void person_done(void)
{
    if (s_person >= 0) fprintf(stderr, "[fastcheck] person %d acts: steps %d fast %d\n", s_person, s_person_steps, s_person_fast);
    s_person = -1; s_person_steps = s_person_fast = 0;
}
static void event_done(const char *how)
{
    int i; char hit[64] = "";
    for (i = 0; i < 4; i++) {
        const GWPLAYER *p = &GwPlayer[i];
        if (!p->comF && (p->coin != s_ev.coin[i] || p->star != s_ev.star[i] || p->masuId != s_ev.masu[i] || p->saiMode != s_ev.mode[i] || memcmp(p->capsule, s_ev.caps[i], 3)))
            snprintf(hit + strlen(hit), sizeof hit - strlen(hit), "%d", i);
    }
    fprintf(stderr, "[fastcheck] event %d player %d: steps %d fast %d person changed %s (%s)\n", s_ev.no, s_ev.player, s_ev.steps, s_ev.fast, *hit ? hit : "-", how);
    s_ev.on = s_ev.depth = 0;
}
void PortTestEvent(BOOL start, int capsule, int player)
{
    int i, persons = 0;
    if (!fast_check()) return;
    if (!start) { if (s_ev.on && --s_ev.depth == 0) event_done("done"); return; }
    if (s_ev.on) { s_ev.depth++; return; }
    for (i = 0; i < 4; i++) persons += !GwPlayer[i].comF;
    if (!persons || GwSystem.turnPlayerNo < 0 || !GwPlayer[GwSystem.turnPlayerNo].comF) return;
    s_ev.on = s_ev.depth = 1; s_ev.no = capsule; s_ev.player = player; s_ev.steps = s_ev.fast = 0;
    for (i = 0; i < 4; i++) { const GWPLAYER *p = &GwPlayer[i]; s_ev.coin[i] = p->coin; s_ev.star[i] = p->star; s_ev.masu[i] = p->masuId; s_ev.mode[i] = p->saiMode; memcpy(s_ev.caps[i], p->capsule, 3); }
}
static int s_person_now;
void PortTestPersonActs(int player)
{
    if (!fast_check() || GwPlayer[player].comF || GwSystem.turnPlayerNo == player) return;
    s_person = player; s_person_now = 1;
}
static void fast_check_frame(void)
{
    if (s_ev.on) {
        if (strncmp(host_ovl_current(), "w", 1)) event_done("minigame");
        else { s_ev.steps++; s_ev.fast += PortFastRunning() != 0; }
    }
    if (s_person_now) { s_person_steps++; s_person_fast += PortFastRunning() != 0; } else person_done();
    s_person_now = 0;
}

/* MP5_TEST_CAPSULE_USE=1: a computer whose walk ends uses the next kind of MP5_TEST_CAPSULES on the spot (every kind in turn with MP5_TEST_CAPSULES=1); everybody has
 * coins and capsules that can be taken */
void PortTestCapsuleUse(int player)
{
    extern BOOL MBCapsuleExec(int playerNo, int capsuleNo, BOOL circuitF, BOOL masuF);
    extern void MBPlayerCoinSet(int playerNo, int coin);
    extern int MBPlayerCapsuleAdd(int playerNo, int capsuleNo);
    static int init, no, n, list[64];
    int i;
    if (!init) {
        const char *e = MP5_TEST_ENV("MP5_TEST_CAPSULE_USE"), *q = MP5_TEST_ENV("MP5_TEST_CAPSULES");
        init = 1;
        if (e && *e == '1' && q) {
            if (strchr(q, ',')) for (; q && n < 64; q = strchr(q, ','), q = q ? q + 1 : q) list[n++] = atoi(q);
            else for (i = 0; i <= 38; i++) if (!(i >= 7 && i <= 9) && !(i >= 18 && i <= 19) && !(i >= 26 && i <= 29)) list[n++] = i;
        }
    }
    if (!n || !GwPlayer[player].comF) return;
    for (i = 0; i < 4; i++) { if (GwPlayer[i].coin < 40) MBPlayerCoinSet(i, 40); while (GwPlayer[i].capsule[1] < 0 && MBPlayerCapsuleAdd(i, 0) >= 0) {} }
    i = list[no++ % n];
    fprintf(stderr, "[probe] turn %d player %d uses capsule %d\n", GwSystem.turnNo, player, i);
    if (i == 36) {   /* the miracle capsule cannot be used alone: three in one hand set it off */
        extern void MB3MiracleGetExec(int playerNo);
        GwPlayer[player].capsule[0] = GwPlayer[player].capsule[1] = GwPlayer[player].capsule[2] = 36;
        MB3MiracleGetExec(player);
        return;
    }
    MBCapsuleExec(player, i, TRUE, FALSE);
}

void host_probe_frame(long long frame) {
    draw_state_log(frame);
    fast_check_frame();
    { /* MP5_TEST_STORY=<0-6>: the first board of Story Mode is this one (its own modules w01s-w07s); otherwise the order is drawn at random */
        static int board = -2;
        if (board == -2) { const char *e = MP5_TEST_ENV("MP5_TEST_STORY"); board = e && *e ? atoi(e) : -1; }
        if (board >= 0 && !strcmp(host_ovl_current(), "storymodedll")) GwCommon.storyBoardNo[0] = board;
    }
    { /* MP5_TEST_SDWIN=1: player 1 has won when a Super Duel battle comes back to the room, so that a script reaches the tournament's end */
        static int win = -1, inSd;
        if (win < 0) { const char *e = MP5_TEST_ENV("MP5_TEST_SDWIN"); win = e && *e && *e != '0'; }
        if (win) {
            if (!strcmp(host_ovl_current(), "sd00dll")) inSd = 1;
            else if (inSd) { inSd = 0; GwSdBattle.winnerNo = 0; }
        }
    }
    { /* MP5_TEST_SDPICT=<1-10>: that many photos of won tournaments on Super Duel's wall */
        static int num = -1, inOvl;
        if (num < 0) { const char *e = MP5_TEST_ENV("MP5_TEST_SDPICT"); num = e && *e ? atoi(e) : 0; if (num > 10) num = 10; }
        if (num > 0) {
            if (!strcmp(host_ovl_current(), "sdroomdll")) {
                if (++inOvl == 60) {
                    int i;
                    for (i = 0; i < num; i++) {
                        GWSDPICTURE *pic = &GwSdCommon.picture[i];
                        memset(pic, 0, sizeof *pic);
                        pic->number = (u16) (i * 111 + 1); pic->type = (u8) (i % 3); pic->diff = (u8) (i / 3 % 3);
                        pic->machine.charNo = (s8) i; pic->machine.partNo[0] = pic->machine.partNo[1] = pic->machine.partNo[2] = pic->machine.partNo[3] = (u8) i;
                        memcpy(pic->machine.name, "WWWWWWWW", 8);
                    }
                }
            } else inOvl = 0;
        }
    }
    { /* settings_native: MP5_TEST_HEAPLOG=<n>: every n frames print used bytes / blocks of the game heaps (leak checks, e.g. the pause-menu soak) */
        static int every = -2;
        if (every == -2) { const char *e = MP5_TEST_ENV("MP5_TEST_HEAPLOG"); every = e && *e ? atoi(e) : 0; }
        if (every > 0 && frame % every == 0) {
            int h;
            fprintf(stderr, "[heaplog] f%lld ovl=%s", frame, host_ovl_current());
            for (h = 0; h < HEAP_MAX; h++) fprintf(stderr, " h%d=%d/%d", h, (int) HuMemUsedMallocSizeGet((HEAPID) h), (int) HuMemUsedMallocBlockGet((HEAPID) h));
            fprintf(stderr, "\n");
        }
    }
    { /* ws2: MP5_TEST_MG_DIRECT=<mgDataTbl index>: leave the mode select for that minigame's instructions (no board) */
        static int direct = -2, inOvl;
        if (direct == -2) { const char *e = MP5_TEST_ENV("MP5_TEST_MG_DIRECT"); direct = e && *e ? atoi(e) : -1; }
        if (direct >= 0) {
            if (!strcmp(host_ovl_current(), "mdseldll")) { if (++inOvl == 400) { PortTestMgLaunch(direct); direct = -1; } } else inOvl = 0;
        }
    }
    { /* ws3: MP5_TEST_OVL */
        static int done, inOvl;
        const char *e = done ? 0 : MP5_TEST_ENV("MP5_TEST_OVL");
        if (e && *e) {
            if (!strcmp(host_ovl_current(), "mdseldll")) {
                if (++inOvl == 300) {
                    char nm[64]; int evt = 0, stat = 0, i;
                    nm[0] = 0; sscanf(e, "%63[^:]:%d:%d", nm, &evt, &stat);
                    for (i = 0; s_testOvlName[i]; i++) if (!strcasecmp(s_testOvlName[i], nm)) break;
                    done = 1;
                    if (s_testOvlName[i]) { fprintf(stderr, "[probe] f%lld: test ovl %s (%d) evt %d stat %d\n", frame, nm, i, evt, stat); omOvlGotoEx((OMOVL) i, 1, evt, stat); }
                }
            } else inOvl = 0;
        }
    }
    { /* modes1: MP5_TEST_UNLOCK=1 unlocks every minigame, w07, very-hard and (=2) sd points, once in the mode select, so the locked Mini-Game sub-modes (Mini-Game Island, Decathlon, Wars, Tournament...) can be played by a pad script */
        static int done, inOvl;
        const char *e = done ? 0 : MP5_TEST_ENV("MP5_TEST_UNLOCK");
        if (e && *e && *e != '0') {
            if (!strcmp(host_ovl_current(), "mdseldll")) {
                if (++inOvl == 100) {
                    int i; done = 1;
                    for (i = 0; i < 4; i++) GwCommon.mgUnlock[i] = 0xFFFFFFFFu;
                    GwCommon.w07Unlock = 1; GwCommon.veryHardUnlock = 1; GwCommon.m562VeryHardUnlock = 1;
                    if (*e == '2') for (i = 0; i < 4; i++) GwCommon.sdPoint[i] = 99999;
                    fprintf(stderr, "[probe] f%lld: test unlock (%s)\n", frame, e);
                }
            } else inOvl = 0;
        }
    }
    board_events(frame);
    story_events(frame);
    static int turns = -1;
    if (turns < 0) { const char *e = MP5_TEST_ENV("MP5_TEST_TURNS"); turns = e ? atoi(e) : 0; }
    if (turns > 0 && GwSystem.turnMax > turns && !strncmp(host_ovl_current(), "w", 1) && GwSystem.turnNo >= 1 && GwSystem.turnNo <= turns) {
        fprintf(stderr, "[probe] f%lld: test turns: turnMax %d -> %d\n", frame, GwSystem.turnMax, turns);
        GwSystem.turnMax = (u8) turns;
    }
}

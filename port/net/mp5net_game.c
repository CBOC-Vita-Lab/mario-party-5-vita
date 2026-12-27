/* MP5 multiplayer: game hooks.  Session rules:
 *   Party Mode + Minigame Mode only, everything unlocked online (the rule block forces unlock_all and it is applied to GwCommon at entry), the next
 *   console hosts when the host drops (engine), a dropped player is a CPU after 20 s (engine; tests shorten it), the party goes on.
 *
 * What this file does (one place, so the game itself has a single line, in omDLLStart):
 *   1. PADRead sync       mp5net_game_pad(): once per retrace (the game's one input point, pad.c PadReadVSync) it hands this console's local seats
 *                         to mp5net_tick_begin and returns the four SYNCED channels; a seat that is not a human reads "no controller" (the game
 *                         runs a CPU); local pads go through the seat map on the Vita (mp5_seats_*, mp5_padmap_read) = this console's own seats.
 *   2. begin / end        mp5net_game_ovl_start(): at the start of mdparty / mdmini the begin barrier (mp5hub_begin, stall banner while waiting),
 *                         then on EVERY console on the same logical frame: session GwCommon, card redirect, session clock + seeds
 *                         (mp5net_det_enter), seat map, neutral pads; when the overlay becomes the mode select again: finish + restore everything.
 *   3. CPU takeover       a seat whose console was dropped reads CPU from frame F+1 (engine); on exactly that frame the players on that seat
 *                         become CPUs the way the game does it itself (board/pauseoption.c:1440: GwPlayer.comF + GwPlayerConf.type = GW_TYPE_COM).
 *   4. memory card        host_card_session_begin/end (runtime/card_host.c): an in-memory card that is the same on every console; the player's own
 *                         card, saveBuf, GwCommon and the save flag are put back at the end.  Nothing of the party is written to the player's slots.
 *   5. rumble             routed by the seat map (pad_seats.c / pad_map.c, M1-1): a console only shakes for its own seats.  Here: seat map begin / end.
 *   6. stall banner       the Mp5netCallbacks (on_stall -> stall_overlay model, Leave, "left" toast), per M2-3 notes.
 *   7. host test entry    MP5_NET_ROLE=host|guest (below), no UI: lobby + start + launch driven from the PADRead hook, like Melee's HDNET_TEST_*.
 *
 * Host test entry (all optional except ROLE):
 *   MP5_NET_ROLE=host|guest        enables it.  The game boots with its own pad script to the mode select; then the lobby opens (plain UDP link)
 *   MP5_NET_PORT=<udp port>        this console's UDP port (several instances on one machine need different ports; host default 24505)
 *   MP5_NET_HOST=<ip[:port]>       guest: the host's address (default 127.0.0.1:24505)
 *   MP5_NET_SEATS=<1..4>           seats this console brings (default 1)
 *   MP5_NET_CONSOLES=<2..4>        host: start when this many consoles are in the room (default 2)
 *   MP5_NET_MODE=party|minigame    what the host starts (default party)
 *   MP5_NET_SEED=<n> MP5_NET_EPOCH=<unix s>   session seed / epoch (host; default 0x13579bdf and 1767225600)
 *   MP5_NET_NAME=<name> MP5_NET_VERSION=<text> MP5_NET_FP=<fingerprint> MP5_NET_DELAY=<0 auto|1..16> MP5_NET_DROP_MS=<ms> (default 20000)
 *   MP5_NET_SETTLE=<frames>        frames to stay at the mode select before the lobby opens (default 150)
 *   MP5_NET_SESSION_SAVE=<file>    where the session card mirrors its writes (default <save dir>/../net/session.sav, Vita ux0:data/mp5/net/session.sav)
 *   MP5_NET_EXIT=1                 quit the process when the session ended and the game is back at the mode select
 *   MP5NET_CK_LOG=<file>           (engine) one "frame digest" line per frame: two consoles' files must be identical
 *   MP5_NET_DIGEST_LOG / MP5_NET_STATE_LOG   (M0-1) field-level digest logs for hunting a desync
 *
 * Vita notes (compile-by-inspection here, no vitasdk in this session):
 *   - vita_glue.c __wrap_PADRead: `return mp5net_game_pad(st, mask);` after filling st through the seat map (as it does now).
 *   - the Vita build must list mp5net_game.c, mp5net_core.cpp, mp5net_hub.cpp (-DMP5HUB_VLINK) and the vendored transports with mp5_game.
 *   - mp5net_game_set_stall_pad_source(): a function returning the GameCube button bits of this console's seats read straight from pad_map
 *     (mp5_padmap_read for the local seats), because inside a stall the lockstep pads are not advancing.
 *   - mp5net_game_set_stall_present(): vgx_host_vita_mp5.cpp re-presents the last EFB and draws the overlay (M2-3 note).
 *   - disc_id (Mp5netConfig) is 0 (unchecked) until the DVD layer can hash the FST + main.dol size. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <dolphin.h>
#include "game/object.h"
#include "game/gamework.h"
#include "game/main.h"
#include "game/pad.h"
#include "game/saveload.h"
#include "game/flag.h"
#include "game/audio.h"
#include "mp5net_game.h"
#include "mp5net_hub.h"
#include "mp5net_digest.h"
#include "mp5net_save.h"
#include "game/process.h"
#include "stall_overlay.h"
#include "port/test_env.h"

extern void mp5net_det_enter(u32 seed, OSTime epoch, int hist_ovl);
extern void mp5net_det_leave(void);
extern void mp5net_det_resync(u32 seed);                          /* M5-2: reseed the generators after a turn-boundary resync */
extern u32 mp5net_replay_pad(PADStatus *st, u32 mask);          /* M0-3 (runtime/net_replay.c): record / replay of the pads the game sees */
extern void host_log(const char *fmt, ...);
extern void host_request_quit(void);
extern void HuTHPFrameReset(void);                              /* game/thpmain.c */
extern void hdnet_sleep_us(unsigned us);                        /* vendor/hdnet_tx_udp.cpp (C linkage) */
extern void port_audio_cadence_reset(void);                    /* audio/port_audio.c (M0-7): restart the 200-cycles-per-60-frames phase */
extern void port_audio_set_lockstep(int on);                   /* audio/port_audio.c: per-tick mix for the session */
extern void host_card_session_begin(const char *path);          /* runtime/card_host.c (M0-7) */
extern void host_card_session_end(void);
extern int host_card_session_active(void);
extern int host_pad_state(int chan, u16 *button, s8 *sx, s8 *sy, s8 *cx, s8 *cy);   /* runtime/pad_script.c (the scripted pad of the host build) */
#ifdef TARGET_VITA
extern int mp5_seats_begin_session(unsigned owned_seats, unsigned present_devs);   /* vita/src/pad_seats.c (M1-1) */
extern void mp5_seats_end_session(void);
extern unsigned mp5_padmap_device_mask(void);
#endif

#define NSEAT 4
#define VERSION_DEFAULT "1.0"
#define GC_UNIX_OFFSET 946684800ull   /* seconds between 1970 and 2000 (OSTime epoch) */

/* ---- state ------------------------------------------------------------------------------------------------------------------------------- */
static struct {
    int armed;              /* MP5G_KIND_*: begin when that overlay starts */
    int active;             /* session between begin and end */
    int lockstep;           /* the engine is running (a lone survivor goes on with lockstep = 0) */
    int frame_open;         /* tick_begin done for the current frame, tick_end not yet */
    int32_t frame;          /* lockstep frame in progress */
    int flush;              /* retraces still to answer with neutral pads before lockstep frame 0 (clears the pad history of the local console) */
    int have_cache;
    u32 cache_retrace;
    PADStatus cache[NSEAT];
    u32 cache_mask;
    u32 last_digest_frame;  /* digest frame already sent as a checksum */
    int first_seat, nseats;
    int kind;
    u32 end_dll;            /* overlay whose start ends the session */
    char end_text[160];
    /* saved local state, restored at the end */
    GWCOMMON gw_saved;
    u8 *savebuf_saved;
    BOOL save_enable_saved;
    int saved_ok;
    int merge_pending;      /* the party ended: the earnings were merged into GwCommon, the save still has to be written (from a game process at the mode select) */
    int merge_proc_up;
    int last_mg;            /* GwSystem.mgNo noted for the save merge */
    int rejoin_continue;    /* M5-4: the party menu is about to run, take its Continue path at once (this console rejoins) */
    int gone_step[NSEAT];   /* steps since this seat became a CPU (0 = it did not, or its last window is long answered): gone_pad */
    int rejoin_ready;       /* after a rejoin, in the party menu: 1 this console has loaded what the board needs (its pads carry PAD_READY from now on) */
    unsigned rejoin_seen;   /* seats whose pads carried it */
    int rejoin_go;          /* ... all of them: the board starts on this step everywhere */
    int rejoin_hold;        /* after a rejoin the consoles reach the party menu by different ways: no digests until the board starts, where all generators are set again */
    u32 rejoin_seed;
    unsigned rejoin_fix;    /* consoles whose seats must be human again after the menu's SLBoardLoad */
} G;

static Mp5netCallbacks s_cb;
static void (*s_present)(const Mp5StallModel *);
static unsigned (*s_stall_pad)(void);
static Mp5StallModel s_toast_model;
static int s_toast_up;

int mp5net_game_active(void) { return G.active; }
const char *mp5net_game_end_text(void) { return G.end_text; }
void mp5net_game_set_stall_present(void (*present)(const Mp5StallModel *m)) { s_present = present; }
void mp5net_game_set_stall_pad_source(unsigned (*pad_bits)(void)) { s_stall_pad = pad_bits; }

static u32 fnv32(const char *s, u32 h)
{
    for (; *s; s++) { h ^= (u8)*s; h *= 16777619u; }
    return h;
}

/* ---- stall banner glue (M2-3 notes) -------------------------------------------------------------------------------------------------------- */
static unsigned default_stall_pad(void)
{
    unsigned bits = 0;
    int k;
    for (k = 0; k < G.nseats && k < NSEAT; k++) {
        u16 b; s8 sx, sy, cx, cy;
        if (host_pad_state(k, &b, &sx, &sy, &cx, &cy)) bits |= b;
    }
    return bits;
}

static int now_ms_clock(void) { static int t; return t += 16; }

static void on_stall_cb(int stalled_ms, void *ud)
{
    static int s_last = -1;
    static int s_logged;
    Mp5StallIn in;
    Mp5StallModel m;
    Mp5netConsoleInfo ci;
    int i, found = -1, me = mp5net_my_slot();
    (void)ud;
    if (mp5net_state() == MP5NET_REJOINING) {   /* this console was dropped and asked to come back: waiting for the party's next turn (M5-4) */
        if (mp5_stall_rejoin_update(1, stalled_ms, s_stall_pad ? s_stall_pad() : default_stall_pad(), &m) == 2) {
            host_log("mp5net: the player gave up rejoining");
            mp5net_leave();
            mp5_stall_rejoin_reset();
            return;
        }
        if (s_present) s_present(&m);
        else if (!s_logged) { s_logged = 1; host_log("mp5net: rejoin banner: %s | %s", m.title, m.sub); }
        return;
    }
    if (mp5net_resync_waiting()) {   /* waiting at the turn boundary for the others: no Leave, the game's own words */
        mp5_stall_message("Getting back in sync", "The party goes on in a moment.", stalled_ms, &m);
        if (s_present) s_present(&m);
        else if (!s_logged) { s_logged = 1; host_log("mp5net: stall banner: %s | %s", m.title, m.sub); }
        return;
    }
    if (stalled_ms < s_last) { mp5_stall_reset(); s_logged = 0; }
    s_last = stalled_ms;
    memset(&in, 0, sizeof in);
    in.stalled_ms = stalled_ms;
    in.reconnecting = mp5net_state() == MP5NET_RECONNECTING;
    in.silent_ms = -1;   /* the engine does not expose the peer's last-packet age yet (M2-3 open item 1): the wait time stands in */
    in.drop_ms = 20000;
    for (i = 0; i < MP5NET_MAX_CONSOLES; i++) {
        if (i == me || !mp5net_console_info(i, &ci)) continue;
        if (ci.present && !ci.dropped && !ci.leaving && !ci.connected) { found = i; break; }
        if (found < 0 && ci.present && !ci.dropped && !ci.leaving) found = i;   /* talking but slow: the first other console */
    }
    in.name = (found >= 0 && mp5net_console_info(found, &ci)) ? ci.name : NULL;
    in.buttons = s_stall_pad ? s_stall_pad() : default_stall_pad();
    if (mp5_stall_update(&in, &m)) {   /* the player chose Leave */
        mp5net_log("game: Leave chosen in the stall banner");
        mp5net_leave();
        mp5_stall_end();
        return;
    }
    if (m.visible) {
        if (s_present) s_present(&m);
        else if (!s_logged || m.stage != s_logged) { s_logged = m.stage ? m.stage : 1; host_log("mp5net: stall banner: stage %d, console %d%s", (int)m.stage, found, m.leave_offered ? ", Leave offered" : "");   /* (its text has the player's name) */ }
    }
}

static void on_event_cb(int event, int arg, void *ud)
{
    Mp5netConsoleInfo ci;
    (void)ud;
    if (event == MP5NET_EV_PEER_DROPPED) {
        if (mp5net_console_info(arg, &ci)) {
            mp5_stall_toast(ci.name, now_ms_clock(), 4000);
            s_toast_up = 1;
            host_log("mp5net: console %d left. A computer player takes over.", arg);
        }
        mp5_stall_end();
    } else if (event == MP5NET_EV_STATE) {
        if (arg == MP5NET_RUNNING || arg == MP5NET_ENDED) mp5_stall_end();
    } else if (event == MP5NET_EV_RECONNECTED) {
        mp5_stall_end();
    } else if (event == MP5NET_EV_PEER_REJOINED) {
        if (arg == mp5net_my_slot()) {
            mp5_stall_toast_text("You are back in the party.", now_ms_clock(), 4000);
            host_log("mp5net: this console is back in the party");
        } else if (mp5net_console_info(arg, &ci)) {
            mp5_stall_toast_back(ci.name, now_ms_clock(), 4000);
            host_log("mp5net: console %d is back. Its seats are its players' again.", arg);
        }
        s_toast_up = 1;
    } else if (event == MP5NET_EV_HOST_CHANGED) {
        char t[96];
        host_log("mp5net: console %d is the acting host now", arg);
        if (arg == mp5net_my_slot()) snprintf(t, sizeof t, "You are the host now.");
        else if (mp5net_console_info(arg, &ci)) snprintf(t, sizeof t, "%s is the host now.", ci.name[0] ? ci.name : "A player");
        else t[0] = 0;
        if (t[0]) { mp5_stall_toast_text(t, now_ms_clock(), 4000); s_toast_up = 1; }
    } else if (event == MP5NET_EV_DESYNC && mp5net_lockstep()) {
        mp5_stall_toast_text("The game got out of sync. It is fixed at the end of this turn.", now_ms_clock(), 5000);
        s_toast_up = 1;
    }
}

const Mp5netCallbacks *mp5net_game_callbacks(void)
{
    s_cb.on_event = on_event_cb;
    s_cb.on_stall = on_stall_cb;
    s_cb.ud = NULL;
    return &s_cb;
}

int mp5net_game_toast(Mp5StallModel *out)
{
    if (!s_toast_up) return 0;
    mp5_stall_toast_tick(now_ms_clock(), &s_toast_model);
    if (!s_toast_model.toast) { s_toast_up = 0; return 0; }
    if (out) *out = s_toast_model;
    return 1;
}

/* ---- session GwCommon (host rule block; all content unlocked online) ------------------------------------------------------------------- */
/* The party's GwCommon is built, not copied from anybody's save: defaults + the host's party options (rule block) + everything unlocked.  It is the same
 * on every console by construction.  Console-local preferences that do not reach the simulation stay (language, sound output mode, rumble). */
static void gw_apply_session(const Mp5HubRules *r)
{
    GWCOMMON c;
    int i;
    memcpy(&c, &GwCommonOrig, sizeof c);
    c.languageNo = GwCommon.languageNo;
    c.soundOutputMode = GwCommon.soundOutputMode;
    c.rumbleF = GwCommon.rumbleF;
    memcpy(&c.magic[0], "SAVE", 4);
    if (r) {
        c.partyMgInstF = r->mg_inst & 1;
        c.partyMgComF = r->mg_com & 1;
        c.partyMgPack = r->mg_pack < GW_MGPACK_MAX ? r->mg_pack : GW_MGPACK_ALL;          /* another console's values: only ones the game has */
        c.partyMessSpeed = r->mess_speed < GW_MESS_SPEED_MAX ? r->mess_speed : GW_MESS_SPEED_NORMAL;
        c.partySaveMode = r->save_mode & 3;
    }
    /* unlock_all (what GWSaveCompleteSet does to GwCommon) */
    for (i = 0; i < 4; i++) c.mgUnlock[i] = (u32)-1;
    for (i = 0; i < 10; i++) { c.playNum[i] = 1; c.storyPlayNum[i] = 1; }
    c.w07Unlock = 1;
    c.veryHardUnlock = 1;
    c.m562VeryHardUnlock = 1;
    c.partyContinue = 0;   /* an online party never offers to continue a saved party (each console's own card would answer differently) */
    c.storyContinue = 0;
    memcpy(&GwCommon, &c, sizeof c);
}

/* ---- seats, CPU takeover ------------------------------------------------------------------------------------------------------------ */
static int seat_is_human_at_start(int s) { return mp5net_seat_console(s) >= 0; }

static void takeover_seat(int seat)
{
    int p, dif = 1, n = 0;
    if (seat >= 0 && seat < NSEAT) G.gone_step[seat] = 1;
    for (p = 0; p < GW_PLAYER_MAX; p++) if (GwPlayer[p].comF) { dif = GwPlayer[p].dif; break; }   /* the party's own CPU level, else Normal */
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        if (GwPlayerConf[p].padNo != seat && GwPlayer[p].padNo != seat) continue;
        if (GwPlayer[p].comF && GwPlayerConf[p].type == GW_TYPE_COM) continue;
        GwPlayer[p].comF = TRUE;
        GwPlayerConf[p].type = GW_TYPE_COM;
        GwPlayer[p].dif = dif;
        GwPlayerConf[p].dif = dif;
        n++;
    }
    host_log("mp5net: seat %d becomes a CPU (%d player(s), level %d) at lockstep frame %d", seat, n, dif, (int)G.frame);
}

static void takeover_all_remote(void)
{
    int s;
    for (s = 0; s < NSEAT; s++)
        if (s < G.first_seat || s >= G.first_seat + G.nseats) takeover_seat(s);
}

/* M5-4: the opposite of takeover_seat for every seat of the consoles in `mask` (the bits of mp5net_rejoin_last_mask): the players on them are human again, the way
 * the game itself has them before a drop (GwPlayer.comF off, GwPlayerConf.type = GW_TYPE_MAN).  Called on every console at the same point. */
static void restore_seats(unsigned mask)
{
    int c, seat, p, n = 0;
    Mp5netConsoleInfo ci;
    for (c = 0; c < MP5NET_MAX_CONSOLES; c++) {
        if (!(mask >> c & 1) || !mp5net_console_info(c, &ci) || ci.first_seat < 0) continue;
        for (seat = ci.first_seat; seat < ci.first_seat + ci.nseats && seat < NSEAT; seat++) {
            for (p = 0; p < GW_PLAYER_MAX; p++) {
                if (GwPlayerConf[p].padNo != seat && GwPlayer[p].padNo != seat) continue;
                GwPlayer[p].comF = FALSE;
                GwPlayerConf[p].type = GW_TYPE_MAN;
                n++;
            }
        }
    }
    host_log("mp5net: %d player(s) are human again (consoles %x)", n, mask);
}

static void neutral_game_pads(void)
{
    int i;
    for (i = 0; i < NSEAT; i++) {
        HuPadBtn[i] = 0; HuPadBtnDown[i] = 0; HuPadBtnRep[i] = 0;
        HuPadStkX[i] = HuPadStkY[i] = HuPadSubStkX[i] = HuPadSubStkY[i] = 0;
        HuPadTrigL[i] = HuPadTrigR[i] = 0;
        HuPadDStk[i] = HuPadDStkRep[i] = 0;
        HuPadErr[i] = seat_is_human_at_start(i) ? PAD_ERR_NONE : PAD_ERR_NO_CONTROLLER;
    }
}

/* ---- the PADRead hook ----------------------------------------------------------------------------------------------------------------- */
static void clean_status(PADStatus *st) { memset(st, 0, sizeof(PADStatus) * NSEAT); }
static void seat_absent(PADStatus *s) { memset(s, 0, sizeof *s); s->err = PAD_ERR_NO_CONTROLLER; }
static void seat_neutral(PADStatus *s) { memset(s, 0, sizeof *s); s->err = PAD_ERR_NONE; }
/* A player who drops while the board waits for HIM (a question, a text, the map, a target, the pause screen he opened) leaves something open that nobody can
 * answer: such a place asks once, when it opens, whether a CPU plays there.  So for a minute after the takeover his pad presses A and B in turn (the marked answer,
 * or back), and while the pause screen is open B and START (back, close).  Whatever opens later knows the CPU and does not look at this pad.  Counted in steps of
 * the lockstep, on the board only: the same on every console. */
extern BOOL MBPauseProcCheck(void);
static void gone_pad(int seat, PADStatus *st)
{
    enum { EVERY = 45, HOLD = 4, LAST = 3600 };
    int n = G.gone_step[seat], k;
    if (!n) return;
    G.gone_step[seat] = n < LAST ? n + 1 : 0;
    if (n % EVERY >= HOLD || n < EVERY || omcurovl < DLL_w01dll || omcurovl > DLL_w20dll) return;
    k = (n / EVERY) & 1;
    seat_neutral(st);
    if (MBPauseProcCheck()) st->button = k ? PAD_BUTTON_B : PAD_BUTTON_START;
    else st->button = k ? PAD_BUTTON_A : PAD_BUTTON_B;
}

/* A bit no GameCube pad sends.  How long the party menu loads before it starts the board differs per console (one still has the files in memory, one does not),
 * but what the pads say arrives on the same lockstep step everywhere: the step on which the last console says "ready" is the one all of them start the board on. */
#define PAD_READY 0x8000u
static Mp5Pad pad_to_wire(const PADStatus *s)
{
    Mp5Pad p;
    memset(&p, 0, sizeof p);
    if (s->err != PAD_ERR_NONE) return p;   /* an owned seat without a pad is a neutral human (never a CPU) */
    p.button = s->button;
    p.sx = s->stickX; p.sy = s->stickY; p.cx = s->substickX; p.cy = s->substickY;
    p.lt = s->triggerL; p.rt = s->triggerR;
    return p;
}

static void wire_to_pad(const Mp5Pad *p, PADStatus *s)
{
    memset(s, 0, sizeof *s);
    s->err = PAD_ERR_NONE;
    s->button = p->button & (u16)~PAD_READY;
    s->stickX = p->sx; s->stickY = p->sy; s->substickX = p->cx; s->substickY = p->cy;
    s->triggerL = p->lt; s->triggerR = p->rt;
    /* analogA / analogB stay 0: sessions do not carry them (design section 1) */
}

#ifdef TARGET_VITA
#define LOCAL_RAW(k) (G.first_seat + (k))   /* the Vita's pad mapper (seat map) fills the seats this console owns */
#else
#define LOCAL_RAW(k) (k)                     /* the host's scripted pad k plays this console's k-th seat */
#endif

static void session_close(const char *why);   /* below */

/* ---- end-of-party save merge (M2-4, mp5net_save.c; design 3.4) ----------------------------------------------------------------------------- */
static void save_merge_proc(void)
{
    HuPrcVSleep();
    HuPrcVSleep();
    SLCommonSet();   /* the game's own save path with its own "Saving..." window; only the earnings differ from the player's save */
    if (SLSaveFlagGet()) {
        int ok = SLSave();
        host_log("MP5NET-SAVE: own save written (%s)", ok ? "ok" : "failed");
    } else host_log("MP5NET-SAVE: saving is off on this console; the earnings stay in memory");
    G.merge_pending = 0;
    G.merge_proc_up = 0;
    HuPrcEnd();
}

static void save_merge_after_party(const GWCOMMON *party_end)
{
    char rep[512];
    GWCOMMON before;
    int n, i, diff = 0;
    memcpy(&before, &GwCommon, sizeof before);
    n = mp5net_save_merge(&GwCommon, party_end, rep, sizeof rep);
    for (i = 0; i < (int)sizeof before; i++) if (((u8 *)&before)[i] != ((u8 *)&GwCommon)[i]) diff++;
    host_log("MP5NET-SAVE: merged %d field(s) into this console's save: %s (%d bytes of GwCommon differ from before the party)", n, rep[0] ? rep : "(nothing earned)", diff);
    G.merge_pending = n > 0;
}

static void save_merge_service(void)
{
    if (!G.merge_pending || G.merge_proc_up || omcurovl != DLL_mdseldll) return;
    G.merge_proc_up = 1;
    if (!HuPrcCreate(save_merge_proc, 100, 0x6000, 0)) {   /* no memory: the mode select must not wait for a save that will not run */
        host_log("MP5NET-SAVE: no process for the save; the earnings stay in memory");
        G.merge_pending = 0;
        G.merge_proc_up = 0;
    }
}

/* The mode select waits for this (src/REL/mdselDll/mdsel.c).  A failed save ends it too: save_merge_proc clears the flag when SLSave returns. */
int mp5net_game_save_pending(void) { return G.merge_pending; }

static void note_party_progress(void)
{
    int p, s;
    for (p = 0; p < NSEAT; p++) {
        s = GwPlayerConf[p].padNo;
        if (GwPlayerConf[p].type == GW_TYPE_MAN && s >= G.first_seat && s < G.first_seat + G.nseats) mp5net_save_note_char(GwPlayerConf[p].charNo);
    }
}
static void abort_to_mode_select(const char *why);

static u32 mask_of(const PADStatus *st)
{
    u32 m = 0;
    int i;
    for (i = 0; i < NSEAT; i++) if (st[i].err == PAD_ERR_NONE) m |= PAD_CHAN0_BIT >> i;
    return m;
}

static void test_step(void);
/* The digest's own combined hash (d->hash) folds in the GAME frame number (host: s_nframe), which differs between consoles that entered the session at
 * different times.  The lockstep checksum is the fold of the per-field hashes only (no frame number): identical iff every field is identical. */
static uint32_t session_ck(const Mp5DigestFrame *d)
{
    return mp5net_digest_hash(d->field, (uint32_t)d->nfields * (uint32_t)sizeof(d->field[0]), 0x4d503543u);
}
extern u32 frand_port_seed_get(void);
extern s32 rnd_seed;
extern s32 msmStreamGetStatus(int);
extern u32 sndStreamCallbackFrq(u32 msTime);
extern void msmSysPeriodicPhaseReset(void);   /* src/msm/msmsys.c (TARGET_PC) */
/* The sound engine still has the menu's streams winding down when the begin barrier opens, and how far they got depends on how long each console sat in the
 * menus. Run the mixer (and the DVD/ARAM queues it feeds on) in place until every stream is done, then restart every free-running phase counter, so that all
 * consoles start the first lockstep frame with the same sound state (D4/D6). Costs a few milliseconds of mixing, no game frame runs. */
extern void port_audio_frame(void);
extern void port_audio_frame_join(void);
extern void host_dvd_deliver(void);
extern void host_arq_deliver(void);
extern unsigned char salFrame, salAuxFrame;
extern void synthKillAllVoices(unsigned char musiconly);
extern void vidInit(void);
extern void synthInitAllocationAids(void);
extern void voiceInitLastStarted(void);
static void audio_quiesce(void)
{
    int n, i, busy;
    port_audio_frame_join();
    /* a console that was dropped comes from the middle of the board music: nothing would end that, and a stream that loses its voice below while it still plays
     * stays "stopping" in its slot for the rest of the party (every later fade then ends a step apart from the other consoles) */
    HuAudAllStop();
    for (n = 0; n < 1200; n++) {
        busy = 0;
        for (i = 0; i < 16; i++) {
            s32 st = msmStreamGetStatus(i);
            if (st < 0) break;
            if (st != 0) busy = 1;
        }
        if (!busy) break;
        host_dvd_deliver();
        host_arq_deliver();
        port_audio_frame();
    }
    if (n == 1200) host_log("mp5net: a sound stream did not end: the consoles may hear and wait differently from here on");
    /* every stream is done: kill whatever voice is left, let the kills reach the mixer, then restart MusyX's voice allocation lists (free-list order, voice ids,
     * last-started table) so voice numbers do not depend on what each console played in the menus */
    synthKillAllVoices(0);
    for (i = 0; i < 12; i++) { host_dvd_deliver(); host_arq_deliver(); port_audio_frame(); }
    vidInit();
    synthInitAllocationAids();
    voiceInitLastStarted();
    if (MP5_TEST_ENV("MP5_NET_TRACE")) host_log("mp5net trace: audio quiesce: %d mixer frames, streams %d %d %d %d %d %d", n, (int)msmStreamGetStatus(0), (int)msmStreamGetStatus(1), (int)msmStreamGetStatus(2), (int)msmStreamGetStatus(3), (int)msmStreamGetStatus(4), (int)msmStreamGetStatus(5));
    port_audio_cadence_reset();
    /* MusyX streamHandle() skips STREAM_UPDATE_DELAY calls between refill checks with a counter that nothing resets: period 0 drains it to 0 within a few
     * mixer cycles (run here), then the default (20 ms = 3 skipped calls) is restored. msm's own 1-in-3 service timer is restarted directly. */
    sndStreamCallbackFrq(0);
    for (i = 0; i < 3; i++) { host_dvd_deliver(); host_arq_deliver(); port_audio_frame(); }   /* >= 9 cycles: the counter is 0 on every console */
    sndStreamCallbackFrq(20);   /* back to the default period (3 skipped calls) */
    port_audio_cadence_reset();
    msmSysPeriodicPhaseReset();
    salFrame = 0;        /* the mixer's double-buffer parities (third_party/musyx hardware.c): same phase on every console */
    salAuxFrame = 0;
}

static void trace_state(const char *what)
{
    static int on = -1;
    if (on < 0) on = MP5_TEST_ENV("MP5_NET_TRACE") != NULL;
    if (on) {
        const Mp5DigestFrame *d = mp5net_digest_last();
        host_log("mp5net trace: %s: retrace %u digest frame %d ovl %d counter %u frand %08x rnd8 %08x lockstep frame %d", what, (unsigned)VIGetRetraceCount(),
                 d ? (int)d->frame : -1, (int)omcurovl, (unsigned)GlobalCounter, (unsigned)frand_port_seed_get(), (unsigned)rnd_seed, (int)mp5net_frame());
    }
}

static u32 deliver(PADStatus *st, u32 mask)
{
    memcpy(st, G.cache, sizeof(PADStatus) * NSEAT);
    (void)mask;
    return mp5net_replay_pad(st, G.cache_mask);
}

/* ---- rejoin after a drop (M5-4, design decision 6b) ------------------------------------------------------------------------------------------------------ */
/* The others dropped this console (a computer player plays its seat).  Instead of going straight back to the mode select, a window in the game's own style
 * offers "Rejoin the party" / "Leave".  Rejoin asks the party (mp5net_rejoin_begin) and waits for its next turn boundary (banner "Rejoining the party", B leaves);
 * there the acting host's board data comes in and this console goes through the Party Mode menu's own Continue path (mdparty.c: mp5net_game_rejoin_continue)
 * straight back into the board, its seats human again from lockstep frame 0.  Headless test builds (MP5_NET_ROLE) rejoin only when MP5_TEST_REJOIN=<ms> says so. */
static int test_headless(void);   /* below: the MP5_NET_ROLE entry is on */

static int rejoin_wanted_by_test(int *after_ms)
{
    const char *e = MP5_TEST_ENV("MP5_TEST_REJOIN");
    if (e && *e) { *after_ms = atoi(e); return 1; }
    return 0;
}

static unsigned rejoin_pad_bits(void) { return s_stall_pad ? s_stall_pad() : default_stall_pad(); }

static int rejoin_offer_window(void)   /* 1 rejoin, 0 leave */
{
    Mp5StallModel m;
    int ms = 0, r, auto_ms = 0, logged = 0, test = rejoin_wanted_by_test(&auto_ms);
    mp5_stall_rejoin_reset();
    for (;;) {
        r = mp5_stall_rejoin_update(0, ms, rejoin_pad_bits(), &m);
        if (s_present) s_present(&m);
        else if (!logged) { logged = 1; host_log("mp5net: rejoin window: %s | %s | Rejoin the party / Leave", m.title, m.sub); }
        if (r == 1) { host_log("mp5net: the player chose Rejoin the party"); return 1; }
        if (r == 2) { host_log("mp5net: the player chose Leave"); return 0; }
        if (test_headless() && !test) return 0;                       /* headless entry without MP5_TEST_REJOIN: the old behaviour (the party is over for this console) */
        if (test && ms >= auto_ms) { host_log("mp5net test: rejoining after %d ms", ms); return 1; }
        mp5net_poll();
        hdnet_sleep_us(16000);
        ms += 16;
        if (ms > 30 * 60 * 1000) return 0;
    }
}

/* The board data of another console is in the save buffer, the engine is at frame 0 of a new epoch: this console leaves whatever runs and starts the board again
 * through the party menu's Continue, which is started like a fresh launch of Party Mode (history: mode select, party menu) and takes Continue by itself.
 * fix: consoles whose seats must be human again after the menu's SLBoardLoad. */
static void board_restart(int olen, u32 seed, unsigned fix)
{
    int s;
    host_log("MP5NET-REJOIN: board data loaded (%d bytes)", olen);
    port_audio_set_lockstep(1);
    mp5net_det_resync(seed);
    memset(G.gone_step, 0, sizeof G.gone_step);
    audio_quiesce();
    for (s = 0; s < NSEAT; s++) {
        if (seat_is_human_at_start(s)) seat_neutral(&G.cache[s]);
        else seat_absent(&G.cache[s]);
    }
    G.lockstep = 1;
    G.frame_open = 0;
    G.frame = 0;
    G.flush = 1;
    G.have_cache = 0;
    G.last_digest_frame = 0xFFFFFFFFu;
    G.rejoin_continue = 1;
    G.rejoin_hold = 1;
    G.rejoin_ready = 0; G.rejoin_seen = 0; G.rejoin_go = 0;
    G.rejoin_seed = seed;
    G.rejoin_fix = fix;
    /* the board's own destructor (DestroyMBObject, src/game/board/main.c) runs after the kill below and sends a party straight to the results screen unless
     * FLAG_BOARD_EXIT is set: then it only returns when no next overlay is set, and ours is */
    if (omcurovl >= DLL_w01dll && omcurovl <= DLL_w20dll) _SetFlag(FLAG_BOARD_EXIT);
    omovlhisidx = 1;
    omOvlHisChg(1, DLL_mdseldll, 4, 0);
    omOvlHisChg(0, DLL_mdpartydll, 0, 0);
    omOvlGoto(DLL_mdpartydll, 0, 0);
}

static int rejoin_run(void)   /* 1: this console is back in the party (the party menu is on its way), 0: it is not */
{
    u8 out[2048];
    int olen = 0, rc;
    u32 seed = 0;
    if (!mp5net_rejoin_possible()) return 0;
    if (!rejoin_offer_window()) { mp5_stall_rejoin_reset(); mp5_stall_end(); return 0; }
    mp5_stall_rejoin_reset();
    if (mp5net_rejoin_begin() != 0) return 0;
    host_log("mp5net: asking to rejoin the party; waiting for its next turn");
    rc = mp5net_rejoin_boundary(out, sizeof out, &olen, &seed);
    mp5_stall_end();
    mp5_stall_rejoin_reset();
    if (rc <= 0) {
        snprintf(G.end_text, sizeof G.end_text, "%s", mp5net_end_text());
        host_log("MP5NET-REJOIN: not rejoined: %s", G.end_text);
        return 0;
    }
    /* the engine is at frame 0 of the new epoch with this console's seats human.  The board data of the acting host goes into the save buffer the party menu's
     * Continue reads; the menu is started like a fresh launch of Party Mode (history: mode select, party menu) and takes Continue by itself. */
    if (SLBoardBlobSet(out, olen) != olen) {   /* wrong length or values no board can have: a failed rejoin, the party is over for this console */
        host_log("MP5NET-REJOIN: the board data (%d bytes) is not usable: not rejoined", olen);
        snprintf(G.end_text, sizeof G.end_text, "The party could not be rejoined.");
        mp5net_leave();
        return 0;
    }
    board_restart(olen, seed, mp5net_rejoin_last_mask());
    host_log("MP5NET-REJOIN: back in the party (resync #%d), the board restarts through the party menu's Continue", mp5net_resync_count());
    return 1;
}

/* The party went apart, and the others have been at the end of the turn for a while: this console's own turn is worth nothing any more (its board data is replaced
 * there), so it does not play it to the end.  Without this the inputs they feed this console ran out after 992 frames, and the party ended instead of being repaired. */
#define BEHIND_MS 3000
extern OMOVL omnextovl;
static int behind_run(void)   /* 1: the party menu is on its way */
{
    static int again;
    u8 out[2048];
    int olen = 0, rc, ms = mp5net_resync_behind_ms();
    u32 seed = 0;
    if (ms < 0) { again = 0; return 0; }
    if (ms < BEHIND_MS + again || G.rejoin_hold || omnextovl != DLL_NONE
        || omcurovl == DLL_mdpartydll || omcurovl == DLL_mdseldll || omcurovl == DLL_partyresultdll) return 0;   /* on the board or in its minigames only */
    host_log("mp5net: the others have waited %d ms at the turn boundary: joining them there", ms);
    if (G.frame_open) { mp5net_tick_end(); G.frame_open = 0; }
    rc = mp5net_resync_skip(out, sizeof out, &olen, &seed);
    mp5_stall_end();
    if (rc <= 0) { again += 10000; return 0; }
    if (SLBoardBlobBoardNo(out) != GwSystem.boardNo || SLBoardBlobSet(out, olen) != olen) {
        host_log("MP5NET-RESYNC: the board data (%d bytes) is not usable, the party ends", olen);
        mp5net_resync_give_up();
        return 0;
    }
    board_restart(olen, seed, mp5net_rejoin_last_mask() | mp5net_resync_last_skip());
    mp5_stall_toast_text("Back in sync.", now_ms_clock(), 3500);
    s_toast_up = 1;
    host_log("MP5NET-RESYNC: healed (resync #%d) from the middle of a turn, the board restarts", mp5net_resync_count());
    return 1;
}

/* mdparty.c (TARGET_PC): the party menu asks whether this console came back to a party */
int mp5net_game_rejoin_continue(void)
{
    int r = G.rejoin_continue;
    G.rejoin_continue = 0;
    host_log("MP5NET-REJOIN: the party menu asks for the rejoin Continue: %d", r);
    return r;
}

/* mdparty.c, Continue: everything is loaded, the board comes next.  1: now.  Not in a rejoin: at once */
int mp5net_game_rejoin_start_ok(void)
{
    if (!G.active || !G.lockstep || G.rejoin_hold <= 0) return 1;
    if (!G.rejoin_ready) {   /* test hook (test builds only): MP5_TEST_SLOW_LOAD=<steps> this console loads that much longer */
        static int late;
        const char *e = MP5_TEST_ENV("MP5_TEST_SLOW_LOAD");
        if (e && late < atoi(e)) { late++; return 0; }
        late = 0;
    }
    if (!G.rejoin_ready) { G.rejoin_ready = 1; host_log("MP5NET-REJOIN: ready for the board at lockstep frame %d", (int)mp5net_frame()); }
    return G.rejoin_go;
}

/* mdparty.c, right after the menu's own SLBoardLoad: the board data came from the acting host, where this console's seats were CPUs */
void mp5net_game_rejoin_loaded(void)
{
    host_log("MP5NET-REJOIN: the party menu loaded the board (turn %d of %d, board %d), seats to restore: %x", (int)GwSystem.turnNo, (int)GwSystem.turnMax, (int)GwSystem.boardNo, (unsigned)G.rejoin_fix);
    if (!G.rejoin_fix) return;
    restore_seats(G.rejoin_fix);
    G.rejoin_fix = 0;
}

static void engine_ended(void)
{
    const char *t = mp5net_end_text();
    int why = mp5net_end_reason();
    G.lockstep = 0;
    G.frame_open = 0;
    mp5_stall_end();
    snprintf(G.end_text, sizeof G.end_text, "%s", t ? t : "");
    host_log("mp5net: the session engine ended (reason %d): %s", why, G.end_text);
    if (why == MP5NET_END_LEFT) {
        /* everybody else is gone and their seats were dropped: this console plays the rest of the party with CPUs in those seats */
        takeover_all_remote();
        host_log("mp5net: playing on alone with CPUs");
    } else if (why == MP5NET_END_FINISHED) {
        /* clean end: nothing to do, the hook at the mode select closes the session */
    } else if (why == MP5NET_END_DROPPED && rejoin_run()) {
        /* dropped, and the player came back (M5-4): rejoin_run started the party menu's Continue; lockstep goes on from frame 0 */
    } else {
        /* desync / dropped / timeout / cancelled: the party is over for this console */
        abort_to_mode_select(G.end_text[0] ? G.end_text : "The party ended.");
    }
}

/* M5-1: the game's menus and result screens are driven by pad channel 0 (the host, as on a GameCube).  When console 0 dropped, channel 0 is a CPU and nothing
 * could press A any more: the acting host's first seat drives channel 0 too, on every console alike (outside the minigames, where a seat that was human at
 * setup must not be steered by somebody else). */
static void menu_pad_to_acting_host(const uint8_t state[4])
{
    Mp5netConsoleInfo ci;
    int ah = mp5net_acting_host();
    if (omcurovl >= DLL_m501dll && omcurovl <= DLL_m580dll) return;
    if (ah < 0 || !mp5net_console_info(ah, &ci) || ci.first_seat <= 0 || ci.first_seat >= NSEAT) return;
    if (state[ci.first_seat] != MP5NET_SEAT_HUMAN) return;
    G.cache[0] = G.cache[ci.first_seat];
}

/* test hook (test builds only): really change this console's game state at a lockstep frame, so the digests differ (MP5_TEST_DIVERGE_AT=<frame>,
 * MP5_TEST_DIVERGE_CONSOLE=<console slot>, default 1) */
static void test_diverge(void)
{
    static int init, at = -1, con = 1;
    if (!init) {
        const char *e;
        init = 1;
        e = MP5_TEST_ENV("MP5_TEST_DIVERGE_AT");
        if (e && *e) at = atoi(e);
        e = MP5_TEST_ENV("MP5_TEST_DIVERGE_CONSOLE");
        if (e && *e) con = atoi(e);
    }
    if (at >= 0 && G.frame >= at && mp5net_my_slot() == con && GwSystem.turnNo >= 1 && omcurovl != DLL_mdpartydll) {
        GwPlayer[1].coin += 5;
        host_log("mp5net test: changed this console's game state (player 1 coins +5) at lockstep frame %d", (int)G.frame);
        at = -1;
    }
}

/* test hook (test builds only): MP5_TEST_PAUSE_AT=<lockstep frame> MP5_TEST_PAUSE_MS=<ms>: this console stops talking to the network for that long (a lost connection that
 * comes back; a second number after a comma: once more at that frame after the rejoin; MP5_TEST_PAUSE_ON=choice|pause: from that frame on wait until a question to a player of
 * this console, or the board's pause screen, is open): the others drop it; when it resumes the engine says END_DROPPED and the rejoin window (MP5_TEST_REJOIN) takes over */
extern s16 HuWinChoiceNowGet(s16 winId);
static int test_pause_moment(void)
{
    const char *on = MP5_TEST_ENV("MP5_TEST_PAUSE_ON");
    int w, pl = GwSystem.turnPlayerNo;
    if (!on || !*on) return 1;
    if (omcurovl < DLL_w01dll || omcurovl > DLL_w20dll) return 0;
    if (!strcmp(on, "pause")) return MBPauseProcCheck() != 0;
    if (pl < 0 || pl >= GW_PLAYER_MAX || GwPlayer[pl].comF || GwPlayer[pl].padNo < G.first_seat || GwPlayer[pl].padNo >= G.first_seat + G.nseats) return 0;
    for (w = 0; w < HUWIN_MAX; w++) if (HuWinChoiceNowGet((s16)w) != -1) return 1;
    return 0;
}

static void test_pause(void)
{
    static int init, at = -1, again = -1, second = -1, ms = 0;
    if (!init) {
        const char *e;
        init = 1;
        e = MP5_TEST_ENV("MP5_TEST_PAUSE_AT");
        if (e && *e) { at = atoi(e); if (strchr(e, ',')) again = atoi(strchr(e, ',') + 1); }
        e = MP5_TEST_ENV("MP5_TEST_PAUSE_MS");
        if (e && *e) ms = atoi(e);
    }
    if (second >= 0 && G.frame < 1000) { at = second; second = -1; }   /* (the frames count from 0 again after the rejoin) */
    if (at >= 0 && G.frame >= at && ms > 0 && omcurovl != DLL_mdpartydll && test_pause_moment()) {
        int t;
        host_log("mp5net test: this console goes silent for %d ms at lockstep frame %d", ms, (int)G.frame);
        at = -1;
        second = again;
        again = -1;
        for (t = 0; t < ms; t += 100) hdnet_sleep_us(100000);   /* (no engine calls at all) */
        host_log("mp5net test: this console is back on the network");
    }
}

/* test hook (test builds only): MP5_TEST_END_AT=<lockstep frame> ends the party at that frame on every console (back to the mode select, so the end-of-party
 * save merge runs); MP5_TEST_END_EARN=1 first books a party's worth of earnings into the session GwCommon (a play, a record, a character's best) */
static void test_end(void)
{
    static int init, at = -1, earn;
    if (!init) {
        const char *e;
        init = 1;
        e = MP5_TEST_ENV("MP5_TEST_END_AT");
        if (e && *e) at = atoi(e);
        earn = MP5_TEST_ENV("MP5_TEST_END_EARN") != NULL;
    }
    if (at >= 0 && G.frame >= at) {
        int b = GwSystem.boardNo >= 0 && GwSystem.boardNo < 10 ? GwSystem.boardNo : 0, c = GwPlayerConf[G.first_seat].charNo;
        at = -1;
        if (earn) {
            GwCommon.playNum[b]++;
            if (c >= 0 && c < 10) { GwCommon.charPlayNum[b][c]++; GwCommon.boardMaxStar[b][c] = 7; GwCommon.boardMaxCoin[b][c] = 123; }
            GwCommon.mgRecord[0] = GwCommon.mgRecord[0] + 11;
            mp5net_save_note_minigame(5);
        }
        host_log("mp5net test: ending the party at lockstep frame %d (earn %d)", (int)G.frame, earn);
        if (omcurovl != DLL_mdseldll) omOvlGoto(DLL_mdseldll, 0, 0);
    }
}

/* ---- turn-boundary resync (M5-2): called from Result_BoardSave on every console, the same logical point of every turn ---------------------------------------- */
int mp5net_game_turn_boundary(void)
{
    u8 mine[2048], out[2048];
    int olen = 0, rc;
    u32 seed = 0;
    s32 len;
    if (!G.active || !G.lockstep || !mp5net_lockstep()) return 0;
    if (!mp5net_resync_pending()) return 0;
    {   /* test hook (test builds only): MP5_TEST_BEHIND=<console>: that console misses this turn's end once, as if a minigame of its own went on: the others wait for it */
        static int missed;
        const char *e = missed ? NULL : MP5_TEST_ENV("MP5_TEST_BEHIND");
        if (e && *e && atoi(e) == mp5net_my_slot()) { missed = 1; host_log("mp5net test: this console misses the turn boundary"); return 0; }
    }
    len = SLBoardBlobGet(mine, sizeof mine);
    if (len <= 0) return 0;
    host_log("mp5net: turn boundary: out of sync, reloading the board from the acting host (console %d)", mp5net_acting_host());
    rc = mp5net_resync_boundary(mine, len, out, sizeof out, &olen, &seed);
    mp5_stall_end();
    if (rc > 0) {
        unsigned back = mp5net_rejoin_last_mask() | mp5net_resync_last_skip();
        if (olen != len || SLBoardBlobBoardNo(out) != GwSystem.boardNo || SLBoardBlobSet(out, olen) != olen) {   /* this console cannot follow: a failed resync with nothing to try again */
            host_log("MP5NET-RESYNC: the board data (%d bytes) is not usable, the party ends", olen);
            mp5net_resync_give_up();
            return 0;
        }
        mp5net_det_resync(seed);
        memset(G.gone_step, 0, sizeof G.gone_step);   /* a turn boundary: nothing is open, and a console that comes back knows nothing of it */
        audio_quiesce();
        G.frame_open = 0;       /* the engine is at frame 0 of a new epoch: the frame that was open belongs to the old one */
        G.frame = 0;
        if (back) {   /* a dropped player is back: redirect survivors through mdpartydll Continue synchronously with the rejoiner; mdparty's SLBoardLoad + mp5net_game_rejoin_loaded restore seats */
            G.flush = 1;
            G.have_cache = 0;
            G.last_digest_frame = 0xFFFFFFFFu;
            G.rejoin_continue = 1;
            G.rejoin_hold = 1;
    G.rejoin_ready = 0; G.rejoin_seen = 0; G.rejoin_go = 0;
            G.rejoin_seed = seed;
            G.rejoin_fix = back;
            if (omcurovl >= DLL_w01dll && omcurovl <= DLL_w20dll) _SetFlag(FLAG_BOARD_EXIT);
            omovlhisidx = 1;
            omOvlHisChg(1, DLL_mdseldll, 4, 0);
            omOvlHisChg(0, DLL_mdpartydll, 0, 0);
            omOvlGoto(DLL_mdpartydll, 0, 0);
            host_log("MP5NET-REJOIN: console(s) %x back at the turn boundary (resync #%d); all consoles restart through the party menu's Continue", back, mp5net_resync_count());
            return 1;
        }
        mp5_stall_toast_text("Back in sync.", now_ms_clock(), 3500);
        s_toast_up = 1;
        host_log("MP5NET-RESYNC: healed (resync #%d), the party goes on from this turn", mp5net_resync_count());
    } else if (rc < 0 && mp5net_state() != MP5NET_ENDED) {
        host_log("MP5NET-RESYNC: failed (%d)", mp5net_resync_fails());
        if (mp5net_resync_fails() >= 2) {
            host_log("MP5NET-RESYNC: failed twice, the party ends");
            mp5net_resync_give_up();
        } else {
            mp5_stall_toast_text("Could not get back in sync yet. Trying again next turn.", now_ms_clock(), 4000);
            s_toast_up = 1;
        }
    }
    return 0;
}

u32 mp5net_game_pad(PADStatus *st, u32 mask)
{
    PADStatus raw[NSEAT];
    u32 r;
    int s, k;
    test_step();
    save_merge_service();
    if (!G.active) {
        if (G.armed) mp5hub_poll();   /* the mode is loading: keep the net layer alive (START block, keep-alives) until the begin barrier */
        return mp5net_replay_pad(st, mask);
    }
    r = VIGetRetraceCount();
    if (G.have_cache && G.cache_retrace == r) return deliver(st, mask);   /* a second PADRead in the same retrace (soft reset check): same answer */
    G.cache_retrace = r;
    G.have_cache = 1;
    memcpy(raw, st, sizeof raw);
    trace_state(G.flush > 0 ? "flush retrace" : "sync");
    clean_status(G.cache);
    if (G.flush > 0) {
        /* the retrace after the begin barrier: every console answers neutral pads, so the game's own pad history (held buttons, repeat counters) starts clean */
        G.flush--;
        for (s = 0; s < NSEAT; s++) { if (seat_is_human_at_start(s)) seat_neutral(&G.cache[s]); else seat_absent(&G.cache[s]); }
    } else if (G.lockstep) {
        Mp5Pad local[NSEAT], out[NSEAT];
        uint8_t state[NSEAT];
        memset(local, 0, sizeof local);
        if (G.frame_open) {   /* close the frame that was simulated since the last retrace */
            const Mp5DigestFrame *d = mp5net_digest_last();
            if (d && d->frame != G.last_digest_frame && !G.rejoin_hold) {
                trace_state("checksum");
                if (MP5_TEST_ENV("MP5_NET_TRACE")) host_log("mp5net trace: audio lf %d streams %d %d %d %d", (int)G.frame, (int)msmStreamGetStatus(0), (int)msmStreamGetStatus(1), (int)msmStreamGetStatus(2), (int)msmStreamGetStatus(3));
                if (MP5_TEST_ENV("MP5_NET_TRACE")) host_log("mp5net trace: checksum lockstep frame %d = digest frame %u hash %08x", (int)G.frame, (unsigned)d->frame, (unsigned)session_ck(d));
                mp5net_tick_checksum(G.frame, session_ck(d)); G.last_digest_frame = d->frame;
            }
            mp5net_tick_end();
            G.frame_open = 0;
            if (G.rejoin_hold < 0) G.rejoin_hold++;
        }
        for (k = 0; k < G.nseats && k < NSEAT; k++) { local[k] = pad_to_wire(&raw[LOCAL_RAW(k)]); local[k].button &= (u16)~PAD_READY; if (G.rejoin_ready) local[k].button |= PAD_READY; }
        if (behind_run()) {   /* (frame 0 comes when the party menu runs: G.cache is neutral until then) */
            G.have_cache = 1;
            G.cache_mask = mask_of(G.cache);
            return deliver(st, mask);
        }
        if (mp5net_tick_begin(local, out, state)) {
            G.frame = mp5net_frame();
            G.frame_open = 1;
            test_diverge();
            test_pause();
            test_end();
            if ((G.frame & 15) == 0) note_party_progress();
            if (G.rejoin_hold > 0) {
                int all = 1;
                for (s = 0; s < NSEAT; s++) {
                    if (state[s] != MP5NET_SEAT_HUMAN) continue;   /* (a console that is dropped meanwhile is not waited for) */
                    if (out[s].button & PAD_READY) G.rejoin_seen |= 1u << s;
                    if (!(G.rejoin_seen >> s & 1)) all = 0;
                }
                if (all) G.rejoin_go = 1;
            }
            for (s = 0; s < NSEAT; s++) {
                if (state[s] == MP5NET_SEAT_HUMAN) wire_to_pad(&out[s], &G.cache[s]);
                else {
                    seat_absent(&G.cache[s]);
                    if (state[s] == MP5NET_SEAT_TAKEOVER) takeover_seat(s);
                    gone_pad(s, &G.cache[s]);
                }
            }
            if (state[0] != MP5NET_SEAT_HUMAN) menu_pad_to_acting_host(state);
        } else {
            engine_ended();
        }
    }
    if (!G.lockstep && G.flush <= 0) {
        /* no lockstep (a lone survivor, or the engine ended): this console's own pads on its own seats, CPUs elsewhere */
        for (s = 0; s < NSEAT; s++) { seat_absent(&G.cache[s]); gone_pad(s, &G.cache[s]); }
        for (k = 0; k < G.nseats && k < NSEAT; k++) {
            s = G.first_seat + k;
            if (s < NSEAT) { G.cache[s] = raw[LOCAL_RAW(k)]; if (G.cache[s].err != PAD_ERR_NONE) seat_neutral(&G.cache[s]); G.cache[s].analogA = G.cache[s].analogB = 0; }
        }
    }
    G.cache_mask = mask_of(G.cache);
    return deliver(st, mask);
}

/* ---- begin / end ----------------------------------------------------------------------------------------------------------------------- */
static void session_path(char *out, size_t cap)
{
    const char *e = MP5_TEST_ENV("MP5_NET_SESSION_SAVE");
    const char *d;
    char tmp[400];
    if (e && *e) { snprintf(out, cap, "%s", e); return; }
    d = MP5_TEST_ENV("MP5_SAVE_DIR");
#ifdef TARGET_VITA
    snprintf(out, cap, "ux0:data/mp5/net/session.sav");
    (void)d; (void)tmp;
#else
    snprintf(tmp, sizeof tmp, "%s", d && *d ? d : "./save");
    {   /* <save dir>/../net/session.sav */
        char *sl = strrchr(tmp, '/');
        if (sl && sl != tmp && sl[1] == 0) { *sl = 0; sl = strrchr(tmp, '/'); }
        if (sl) { *sl = 0; snprintf(out, cap, "%s/net/session.sav", tmp); }
        else snprintf(out, cap, "net/session.sav");
    }
#endif
}

/* test hook (test builds only): MP5_TEST_PAST=1 leaves what a party of its own leaves behind on a console, right before the session clears it;
 * 2 = after that, the control: the consoles must notice */
static void test_past(int when)
{
    const char *e = MP5_TEST_ENV("MP5_TEST_PAST");
    int p;
    if (!e || atoi(e) != when) return;
    for (p = 0; p < GW_PLAYER_MAX; p++) {
        GwPlayerConf[p].charNo = (s16)(7 - p); GwPlayerConf[p].dif = (s16)(p & 3); GwPlayerConf[p].grp = (s16)(p & 1);
        GwPlayer[p].charNo = 7 - p; GwPlayer[p].dif = p & 3; GwPlayer[p].coin = 30 + p; GwPlayer[p].star = 2; GwPlayer[p].handicap = 1; GwPlayer[p].padNo = 0;
    }
    GwSystem.turnNo = 20; GwSystem.turnMax = 20; GwSystem.boardNo = 3; GwSystem.teamF = 1; GwSystem.bonusStarF = 1; GwSystem.mgNo = 12;
    host_log("mp5net test: this console has a party of its own behind it");
}

static void session_begin(int kind)
{
    const Mp5HubRules *rules;
    char path[512];
    u64 unix_s;
    int me_first;
    if (mp5hub_begin() != 0) {   /* blocks (bounded, stall banner) until every console is here */
        snprintf(G.end_text, sizeof G.end_text, "%s", mp5hub_why());
        host_log("mp5net: begin barrier failed: %s", G.end_text);
        G.armed = MP5G_KIND_NONE;
        omOvlGoto(DLL_mdseldll, 0, 0);
        return;
    }
    G.rejoin_hold = 0;
    memset(G.gone_step, 0, sizeof G.gone_step);
    rules = mp5hub_rules();
    me_first = mp5net_local_first_seat();
    memset(&G.cache, 0, sizeof G.cache);
    G.kind = kind;
    G.first_seat = me_first < 0 ? 0 : me_first;
    G.nseats = mp5net_local_seats();
    G.end_text[0] = 0;
    /* 1. everything that is restored at the end */
    memcpy(&G.gw_saved, &GwCommon, sizeof GwCommon);
    G.savebuf_saved = (u8 *)malloc(sizeof saveBuf);
    if (G.savebuf_saved) memcpy(G.savebuf_saved, saveBuf, sizeof saveBuf);
    G.save_enable_saved = SaveEnableF;
    G.saved_ok = 1;
    /* 2. the same game state on every console */
    gw_apply_session(rules);
    mp5net_save_begin(&GwCommon);   /* M2-4: the baseline the earnings of the party are measured from */
    G.merge_pending = 0;
    SaveEnableF = TRUE;   /* the session card always answers: all consoles save (or not) alike */
    session_path(path, sizeof path);
    host_card_session_begin(path);
    unix_s = mp5net_epoch();
    if (unix_s < GC_UNIX_OFFSET) unix_s = GC_UNIX_OFFSET;
    port_audio_set_lockstep(1);   /* the game reads sound status: from here the mix goes by ticks, the same on every console */
    mp5net_det_enter((u32)mp5net_seed(),(OSTime)((unix_s - GC_UNIX_OFFSET) * (u64)OS_TIMER_CLOCK), -1);   /* hard-stops all sound */
    audio_quiesce();
    HuTHPFrameReset();   /* the last film each console showed is not the same one */
    {
        int p;   /* what this console played before (its last party: characters, CPU level, teams, turns, flags) must not reach the menus of this one: as GWInit leaves it.
                    Who is a human comes from the lobby, not from the local pads */
        test_past(1);
        memset(GwPlayer, 0, sizeof GwPlayer);
        memset(GwPlayerConf, 0, sizeof GwPlayerConf);
        memset(&GwSystem, 0, sizeof GwSystem);
        for (p = 0; p < NSEAT; p++) {
            GwPlayerConf[p].charNo = GwPlayerConf[p].padNo = GwPlayerConf[p].grp = (s16)p;
            GwPlayerConf[p].type = seat_is_human_at_start(p) ? GW_TYPE_MAN : GW_TYPE_COM;
        }
        GWMgInstFSet(TRUE); GWMgComFSet(TRUE); GWMessSpeedSet(1); GWSaveModeSet(0); GWPartyFSet(TRUE);
        test_past(2);

    }
#ifdef TARGET_VITA
    {
        unsigned owned = 0;
        int k;
        for (k = 0; k < G.nseats; k++) owned |= 1u << (G.first_seat + k);
        mp5_seats_begin_session(owned, mp5_padmap_device_mask());   /* this console's pads fill its seats; rumble follows (D17) */
    }
#endif
    mp5_stall_reset();
    mp5net_resync_enable(true);   /* M5-2: a digest mismatch is healed at the next turn boundary instead of ending the party */
    if (!s_stall_pad) s_stall_pad = default_stall_pad;
    neutral_game_pads();
    G.active = 1;
    G.lockstep = 1;
    G.frame_open = 0;
    G.frame = 0;
    G.flush = 1;
    G.have_cache = 0;
    G.last_digest_frame = 0xFFFFFFFFu;
    G.end_dll = DLL_mdseldll;
    trace_state("begin");
    host_log("mp5net: session begins: %s, seed %08x, epoch %llu, console %d, seats %d..%d, unlock_all %d",
             kind == MP5G_KIND_MINIGAME ? "Minigame Mode" : "Party Mode", (unsigned)mp5net_seed(), (unsigned long long)unix_s, mp5net_my_slot(),
             G.first_seat, G.first_seat + G.nseats - 1, rules ? rules->unlock_all : 0);
}

static void session_close(const char *why)
{
    if (!G.active) return;
    host_log("mp5net: session closes (%s)", why ? why : "");
    if (G.lockstep) {
        if (G.frame_open) { mp5net_tick_end(); G.frame_open = 0; }
        mp5net_finish();
    }
    mp5hub_poll();
    mp5net_det_leave();
    mp5net_resync_enable(false);
    host_card_session_end();
    if (G.saved_ok) {
        GWCOMMON party_end;
        note_party_progress();
        memcpy(&party_end, &GwCommon, sizeof party_end);   /* the session GwCommon as the party left it (records, plays) */
        memcpy(&GwCommon, &G.gw_saved, sizeof GwCommon);
        save_merge_after_party(&party_end);
        if (G.savebuf_saved) { memcpy(saveBuf, G.savebuf_saved, sizeof saveBuf); }
        SaveEnableF = G.save_enable_saved;
    }
    free(G.savebuf_saved);
    G.savebuf_saved = NULL;
    G.saved_ok = 0;
#ifdef TARGET_VITA
    mp5_seats_end_session();
#endif
    mp5_stall_end();
    G.active = 0;
    G.lockstep = 0;
    G.armed = MP5G_KIND_NONE;
    G.have_cache = 0;
    port_audio_set_lockstep(0);
}

static void abort_to_mode_select(const char *why)
{
    host_log("mp5net: the party is over for this console: %s", why);
    if (omcurovl != DLL_mdseldll) omOvlGoto(DLL_mdseldll, 0, 0);
}

void mp5net_game_ovl_start(s16 dllno)
{
    if (G.active && MP5_TEST_ENV("MP5_NET_TRACE")) host_log("mp5net trace: overlay %d starts", (int)dllno);
    if (G.active) {
        if (dllno >= DLL_m501dll && dllno <= DLL_m580dll) mp5net_save_note_minigame(GwSystem.mgNo);
        if (G.rejoin_hold > 0 && dllno >= DLL_w01dll && dllno <= DLL_w20dll) {   /* the same lockstep frame on every console: from here on they are equal */
            G.rejoin_hold = -8;   /* the board's start clears the rest of the party menu's flags in its first frames */
            G.rejoin_ready = 0;
            host_log("MP5NET-REJOIN: the board starts at lockstep frame %d", (int)mp5net_frame());
            mp5net_det_resync(G.rejoin_seed);
            HuTHPFrameReset();
            audio_quiesce();       /* the sound engine's phase too: waits for the end of a fade or a film's picture would come a step apart (the ways to the menu mix a different number of frames) */
        }
        if (dllno == (s16)G.end_dll) session_close("back at the mode select");
        return;
    }
    if (G.armed == MP5G_KIND_PARTY && dllno == DLL_mdpartydll) session_begin(MP5G_KIND_PARTY);
    else if (G.armed == MP5G_KIND_MINIGAME && dllno == DLL_mdminidll) session_begin(MP5G_KIND_MINIGAME);
}

int mp5net_game_launch(int kind)
{
    OMOVL target = kind == MP5G_KIND_MINIGAME ? DLL_mdminidll : DLL_mdpartydll;
    if (G.active || G.armed) return -1;
    if (kind != MP5G_KIND_PARTY && kind != MP5G_KIND_MINIGAME) return -1;
    if (omcurovl != DLL_mdseldll) return -2;
    if (mp5hub_phase() != MP5HUB_READY) return -3;
    G.armed = kind;
    /* what the mode select does when a mode is chosen (mdsel.c MdSelProc, MdClose): remember the mode in the history entry, then Call the overlay */
    omOvlHisChg(0, DLL_mdseldll, kind == MP5G_KIND_MINIGAME ? 3 : 4, 0);
    omOvlCall(target, 0, 0);
    return 0;
}

/* ---- host test entry ------------------------------------------------------------------------------------------------------------------ */
static struct {
    int init, enabled, host;
    int stage;             /* 0 wait mode select, 1 settle, 2 hub open, 3 lobby, 4 started, 5 launched, 6 done */
    int settle, wait;
    int consoles, seats, delay, drop_ms, kind, exit_at_end;
    unsigned seed;
    u64 epoch;
    char hostaddr[64], name[32], version[32];
    unsigned fp;
    Mp5HubConfig cfg;
} T;

static void test_init(void)
{
    const char *e;
    T.init = 1;
    e = MP5_TEST_ENV("MP5_NET_ROLE");
    if (!e || !*e) return;
    T.enabled = 1;
    T.host = !strcmp(e, "host");
    T.consoles = MP5_TEST_ENV("MP5_NET_CONSOLES") ? atoi(MP5_TEST_ENV("MP5_NET_CONSOLES")) : 2;
    T.seats = MP5_TEST_ENV("MP5_NET_SEATS") ? atoi(MP5_TEST_ENV("MP5_NET_SEATS")) : 1;
    T.delay = MP5_TEST_ENV("MP5_NET_DELAY") ? atoi(MP5_TEST_ENV("MP5_NET_DELAY")) : 0;
    T.drop_ms = MP5_TEST_ENV("MP5_NET_DROP_MS") ? atoi(MP5_TEST_ENV("MP5_NET_DROP_MS")) : 20000;
    T.settle = MP5_TEST_ENV("MP5_NET_SETTLE") ? atoi(MP5_TEST_ENV("MP5_NET_SETTLE")) : 150;
    T.kind = MP5_TEST_ENV("MP5_NET_MODE") && !strcmp(MP5_TEST_ENV("MP5_NET_MODE"), "minigame") ? MP5G_KIND_MINIGAME : MP5G_KIND_PARTY;
    T.seed = MP5_TEST_ENV("MP5_NET_SEED") ? (unsigned)strtoul(MP5_TEST_ENV("MP5_NET_SEED"), NULL, 0) : 0x13579bdfu;
    T.epoch = MP5_TEST_ENV("MP5_NET_EPOCH") ? strtoull(MP5_TEST_ENV("MP5_NET_EPOCH"), NULL, 0) : 1767225600ull;
    T.exit_at_end = MP5_TEST_ENV("MP5_NET_EXIT") != NULL;
    snprintf(T.hostaddr, sizeof T.hostaddr, "%s", MP5_TEST_ENV("MP5_NET_HOST") ? MP5_TEST_ENV("MP5_NET_HOST") : "127.0.0.1:24505");
    snprintf(T.name, sizeof T.name, "%s", MP5_TEST_ENV("MP5_NET_NAME") ? MP5_TEST_ENV("MP5_NET_NAME") : (T.host ? "HOST" : "GUEST"));
    snprintf(T.version, sizeof T.version, "%s", MP5_TEST_ENV("MP5_NET_VERSION") ? MP5_TEST_ENV("MP5_NET_VERSION") : VERSION_DEFAULT);
    T.fp = MP5_TEST_ENV("MP5_NET_FP") ? (unsigned)strtoul(MP5_TEST_ENV("MP5_NET_FP"), NULL, 0) : fnv32(T.version, fnv32("MP5NET1", 2166136261u));
    memset(&T.cfg, 0, sizeof T.cfg);
    T.cfg.net.fingerprint = T.fp;
    snprintf(T.cfg.net.version, sizeof T.cfg.net.version, "%s", T.version);
    T.cfg.net.disc_id = 0;
    T.cfg.net.port = MP5_TEST_ENV("MP5_NET_PORT") ? (uint16_t)atoi(MP5_TEST_ENV("MP5_NET_PORT")) : 0;
    T.cfg.net.name = T.name;
    T.cfg.net.local_seats = T.seats;
    T.cfg.net.delay = T.delay;
    T.cfg.net.drop_ms = T.drop_ms;
    T.cfg.link = MP5HUB_LINK_UDP;
    host_log("mp5net test entry: role %s, name %s, seats %d, consoles %d, mode %s, port %d, drop %d ms", T.host ? "host" : "guest", T.name, T.seats, T.consoles,
             T.kind == MP5G_KIND_MINIGAME ? "minigame" : "party", (int)T.cfg.net.port, T.drop_ms);
}

static int test_headless(void) { if (!T.init) test_init(); return T.enabled; }

static void test_step(void)
{
    if (!T.init) test_init();
    if (!T.enabled || T.stage >= 6) return;
    if (G.active) {
        if (T.stage < 5) T.stage = 5;
        return;
    }
    if (T.stage == 5) {   /* the party ended and the game is back at the mode select */
        if (omcurovl == DLL_mdseldll && !G.merge_pending) {   /* (after the end-of-party save was written) */
            host_log("MP5NET-TEST: session ended: %s", G.end_text[0] ? G.end_text : "ok");
            T.stage = 6;
            if (T.exit_at_end) host_request_quit();
        }
        return;
    }
    if (T.stage >= 2 && T.stage < 5) mp5hub_poll();
    switch (T.stage) {
    case 0:
        if (omcurovl == DLL_mdseldll) { T.stage = 1; T.wait = 0; }
        break;
    case 1:
        if (omcurovl != DLL_mdseldll) { T.stage = 0; break; }
        if (++T.wait >= T.settle) {
            if (mp5hub_open(&T.cfg, mp5net_game_callbacks()) < 0) { host_log("MP5NET-TEST: link failed: %s", mp5hub_why()); T.stage = 6; break; }
            T.stage = 2;
        }
        break;
    case 2:
        if (mp5hub_phase() == MP5HUB_BROWSE) {
            int rc = T.host ? mp5hub_host(NULL) : mp5hub_join_ip(T.hostaddr, NULL);
            if (rc != 0) { host_log("MP5NET-TEST: %s failed: %s", T.host ? "host" : "join", mp5hub_why()); T.stage = 6; break; }
            T.stage = 3; T.wait = 0;
            host_log("MP5NET-TEST: lobby: %s", T.host ? "hosting" : T.hostaddr);
        } else if (mp5hub_phase() == MP5HUB_FAILED) { host_log("MP5NET-TEST: link failed: %s", mp5hub_why()); T.stage = 6; }
        break;
    case 3:
        T.wait++;
        if (T.host || mp5hub_phase() == MP5HUB_HOSTING) {   /* (a guest that took over a lobby whose host left starts the party for the rest) */
            if (mp5net_console_count() >= (T.host ? T.consoles : T.consoles - 1) && mp5net_console_count() >= 2 && T.wait > 120 + (T.host ? 0 : 60)) {
                Mp5HubRules r;
                memset(&r, 0, sizeof r);
                r.unlock_all = 1;
                r.mg_inst = GwCommon.partyMgInstF; r.mg_com = GwCommon.partyMgComF; r.mg_pack = GwCommon.partyMgPack;
                r.mess_speed = GwCommon.partyMessSpeed; r.save_mode = GwCommon.partySaveMode;
                if (mp5hub_start(T.seed, T.epoch, &r, NULL, 0) != 0) { host_log("MP5NET-TEST: start failed: %s", mp5hub_why()); T.stage = 6; break; }
                T.stage = 4;
                host_log("MP5NET-TEST: START sent (%d consoles)", mp5net_console_count());
            }
        } else if (mp5hub_phase() == MP5HUB_READY) T.stage = 4;
        else if (mp5hub_phase() == MP5HUB_BROWSE && T.wait > 30) { host_log("MP5NET-TEST: join refused: %s", mp5hub_why()); T.stage = 6; }
        if (T.wait > 60 * 60 * 5) { host_log("MP5NET-TEST: lobby timeout"); T.stage = 6; }
        break;
    case 4:
        if (mp5hub_phase() == MP5HUB_READY) {
            int rc = mp5net_game_launch(T.kind);
            if (rc == 0) { T.stage = 5; host_log("MP5NET-TEST: launching %s mode", T.kind == MP5G_KIND_MINIGAME ? "Minigame" : "Party"); }
            else if (rc == -2) host_log("MP5NET-TEST: waiting for the mode select");
        } else if (mp5hub_phase() == MP5HUB_FAILED || mp5hub_phase() == MP5HUB_ENDED) { host_log("MP5NET-TEST: lobby ended: %s", mp5hub_why()); T.stage = 6; }
        break;
    }
}

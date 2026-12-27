/* MP5 multiplayer: the game-side hooks (M0-7, design sections 2.2, 3, 4).  Everything the lockstep engine (mp5net_core) needs from the game,
 * and everything the game needs from it, lives in mp5net_game.c; the game code has ONE line of its own (omDLLStart in src/game/objdll.c).
 *
 *   PADRead                the platform's PADRead (host: runtime/vi_pad_host.c, Vita: __wrap_PADRead in vita_glue.c) ends with
 *                          `return mp5net_game_pad(st, mask)`; in a session it replaces the four channels by the synced seats (once per retrace)
 *   omDLLStart             mp5net_game_ovl_start(dllno): the begin barrier at the start of Party / Minigame mode, and the end of the session
 *                          when the game returns to the mode select
 *   lobby page / hub       when the hub reports READY: mp5net_game_launch(kind) takes the game from the mode select into the mode
 *   stall banner           mp5net_game_callbacks() = the Mp5netCallbacks to give to mp5hub_open (stall banner + "KIRA left" toast)
 *   host test entry        MP5_NET_ROLE=host|guest ... (see mp5net_game.c), no UI: drives hub + launch from the PADRead hook
 * Vita-only wiring is described at the top of mp5net_game.c ("Vita notes"). */
#ifndef MP5NET_GAME_H
#define MP5NET_GAME_H

#include <dolphin.h>
#include "mp5net.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { MP5G_KIND_NONE = 0, MP5G_KIND_PARTY = 1, MP5G_KIND_MINIGAME = 2 };

/* The platform's PADRead calls this with the four channels it just read and their connected mask; returns the mask the game must see. */
u32 mp5net_game_pad(PADStatus *st, u32 mask);
/* omDLLStart hook (src/game/objdll.c, TARGET_PC): begin barrier / session end. Offline it returns at once. */
void mp5net_game_ovl_start(s16 dllno);
/* Hub phase READY (host: after mp5hub_start; guest: when START arrived): puts the game into Party / Minigame mode like the mode select does.
 * The session begins by itself when that overlay starts. 0 ok, <0 not possible now (not at the mode select, hub not READY). */
int mp5net_game_launch(int kind);
/* Result_BoardSave hook (src/REL/resultDll/result.c, TARGET_PC): the turn boundary.  Heals a pending desync from the acting host's board data on every console.
 * Returns 1 when redirecting survivors through DLL_mdpartydll Continue synchronously with a rejoining console (caller skips SLSaveBoardTurnExec), 0 otherwise. */
int mp5net_game_turn_boundary(void);
/* 1 between the begin barrier and the end of the party (lockstep may already be over: a lone survivor plays on with CPUs). */
int mp5net_game_active(void);
/* 1 while the earnings of the party that just ended still have to be saved: the mode select takes no input until then. */
int mp5net_game_save_pending(void);
/* M5-4 rejoin (called from src/REL/mdpartyDll/mdparty.c, TARGET_PC): the party menu of a console that is rejoining takes its own Continue path at once. */
int mp5net_game_rejoin_continue(void);
void mp5net_game_rejoin_loaded(void);
/* The engine's callbacks for mp5hub_open: on_event (drop toast, state) and on_stall (stall banner + Leave). */
const Mp5netCallbacks *mp5net_game_callbacks(void);
/* Plain sentence for the end of the last session ("" = ended normally). */
const char *mp5net_game_end_text(void);

/* Stall banner glue.  present: draws the model (last frame + overlay) from the platform's present path; NULL = not drawn (host null build logs it).
 * pad_bits: GameCube button bits held on this console's own seats WITHOUT consuming the lockstep pads (Vita: the pad mapper; default host: scripted pad). */
struct Mp5StallModel;
void mp5net_game_set_stall_present(void (*present)(const struct Mp5StallModel *m));
void mp5net_game_set_stall_pad_source(unsigned (*pad_bits)(void));
/* Toast state for normal frames after a drop (present layer draws it with mp5_stall_draw); returns 1 when a toast is up. */
int mp5net_game_toast(struct Mp5StallModel *out);

#ifdef __cplusplus
}
#endif
#endif

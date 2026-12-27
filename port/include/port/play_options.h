/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Settings > Game: the choices that the game's own code asks for (port/runtime/play_options.c).
 *
 * All of them are local to this console, so none works in a network session: every console must run the same steps there. */
#ifndef PORT_PLAY_OPTIONS_H
#define PORT_PLAY_OPTIONS_H
#ifdef __cplusplus
extern "C" {
#endif

/* Computer Turns: Fast.  While a computer player has its turn on the board, two logic steps run in each refresh and the second one is not drawn
 * (port/skip_draw.h), so the game itself takes exactly the steps it always takes, only sooner.
 *   game loop   PortFastTurnsStep(1) in a step of such a turn (board/player.c, MBComTurnCheck)
 *   frame clock PortFastTick(late) once for every step it hands out: 1 = do not wait, this is the second step of the refresh.  A console that has not
 *               finished the first step within its refresh (late) gets no second one: the turn is then less than twice as fast, never jerky
 *   drawing     PortFastExtra(): the running step is such a second step; PortFastRunning(): the turn runs fast at all
 * MP5_FAST_TURNS=0/1 (test builds) wins over the setting. */
void PortFastTurnsStep(int computer_turn);
int PortFastTick(int late);
int PortFastExtra(void);
int PortFastRunning(void);

/* Screen Shake: 1.0f, or 0.0f when it is switched off.  The camera code multiplies its shaking with it (random numbers are drawn all the same). */
float PortShake(void);

/* Party Setup: Last Used.  The choices of the last party, as the party menu keeps them. */
typedef struct PortPartySetup {
    int type;             /* 0 battle royal, 1 team match */
    int board;            /* 0..6 */
    int turns;            /* 0..8: 10 to 50 */
    int pack;             /* 0..4 */
    int bonus;            /* 0 on, 1 off */
    int chr[4], dif[4], handicap[4];
} PortPartySetup;
int PortPartyLast(PortPartySetup *out);        /* 0: the setting is Standard, a network session runs, or no party was started yet */
void PortPartyRemember(const PortPartySetup *in);   /* a party starts: kept in config.ini (only with the setting on) */

#ifdef __cplusplus
}
#endif
#endif

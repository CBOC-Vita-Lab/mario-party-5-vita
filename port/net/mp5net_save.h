/* mp5net_save: the end-of-party save merge.
 * During an online / Same Wi-Fi party the game runs on a BUILT session GwCommon (everything unlocked, the host's party options) and writes only to the session
 * card.  When the party is over each console puts its own GwCommon back and applies ONLY the earnings listed here; every other field stays as it was:
 *   - minigames played this party               -> mgUnlock bit set (the minigame is unlocked in the console's own save)

 *   - Star Bank stars (totalStar) earned this party
 *   - party records                             -> playNum[board] (+ plays this party), mgRecord[i] when the party beat it (direction read from how the party moved it)
 *   - records of the characters this console's own seats played -> charPlayNum, boardMaxStar, boardMaxCoin for [board][char] (the larger value wins)
 * Not touched: name, language, sound, rumble, party options, story data, Super Duel data, decathlon scores, unlock flags other than the above, the continue flags. */
#ifndef MP5NET_SAVE_H
#define MP5NET_SAVE_H
#include <dolphin.h>
#include "game/gamework.h"

#ifdef __cplusplus
extern "C" {
#endif

/* start of a party: remember the session GwCommon as the baseline (what "nothing earned yet" looks like) */
void mp5net_save_begin(const GWCOMMON *session_start);
/* a minigame was chosen / entered (GwSystem.mgNo, 0-based as the game stores it); idempotent */
void mp5net_save_note_minigame(int mg_no);
/* a character was played by one of this console's own seats (0..9) */
void mp5net_save_note_char(int char_no);
/* merge the earnings of the party (session_end = the session GwCommon as the party left it) into `own`.  Returns the number of fields changed;
 * `report` (may be NULL) receives a short list of what changed, e.g. "mgUnlock[1] playNum[3] charPlayNum[3][2]". */
int mp5net_save_merge(GWCOMMON *own, const GWCOMMON *session_end, char *report, int cap);
int mp5net_save_active(void);

#ifdef __cplusplus
}
#endif
#endif

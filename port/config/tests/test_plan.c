#include "pad_plan_core.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define CROSS 0x4000u
#define SQUARE 0x8000u
static mp5_plan_in in; static mp5_plan_out out;
static void step(int n) { while (n--) mp5_plan_step(&in, &out); }
static void clr(void) { memset(&in, 0, sizeof in); }
int main(void)
{
    /* handheld alone: one player */
    mp5_plan_reset(); clr(); step(3);
    assert(out.src[0] == 0 && out.src[1] == -1 && out.src[2] == -1 && out.src[3] == -1 && out.mirror == -1);
    /* PS TV: ports 1..4 are players 1..4, gaps stay gaps */
    clr(); in.pstv = 1; in.paired[1] = in.paired[3] = 1; step(1);
    assert(out.src[0] == 1 && out.src[1] == -1 && out.src[2] == 3 && out.src[3] == -1);
    /* handheld + one plugin pad that merges into port 0 (Auto): never a second player, even after many presses */
    mp5_plan_reset(); clr(); in.paired[1] = 1; step(2);
    assert(out.src[1] == -1 && out.mirror == 1);
    { int i; for (i = 0; i < 10; i++) { in.buttons[1] = in.buttons[0] = CROSS; step(6); in.buttons[1] = in.buttons[0] = 0; step(6); } }
    assert(out.src[1] == -1 && out.mirror == 1 && !out.separate_learned);
    /* the merge lags one frame: still a mirror */
    in.buttons[1] = SQUARE; step(1); in.buttons[0] = SQUARE; step(6); in.buttons[1] = in.buttons[0] = 0; step(2);
    assert(out.mirror == 1 && !out.separate_learned);
    /* second plugin pad becomes player 2 */
    in.paired[2] = 1; step(1); assert(out.src[1] == 2 && out.mirror == 1);
    /* handheld + a plugin pad that does NOT merge (Auto): two presses port 0 never shows -> own player, then pad 2 is player 3 */
    mp5_plan_reset(); clr(); in.paired[1] = 1; in.paired[2] = 1; step(2);
    assert(out.src[1] == 2 && out.mirror == 1);
    in.buttons[1] = CROSS; step(8); in.buttons[1] = 0; step(2);
    assert(!out.separate_learned);                     /* one press is not enough */
    in.buttons[1] = SQUARE; step(8); in.buttons[1] = 0; step(2);
    assert(out.separate_learned && out.mirror == -1 && out.src[1] == 1 && out.src[2] == 2);
    /* a tap that ends before port 0 could answer gives no verdict */
    mp5_plan_reset(); clr(); in.paired[1] = 1;
    in.buttons[1] = CROSS; step(2); in.buttons[1] = 0; step(5); in.buttons[1] = CROSS; step(3); in.buttons[1] = 0; step(5);
    assert(!out.separate_learned);
    /* overrides */
    mp5_plan_reset(); clr(); in.paired[1] = 1; in.mode = MP5_PADS_OWN; step(1);
    assert(out.src[1] == 1 && out.mirror == -1);
    in.mode = MP5_PADS_MIRROR; in.paired[2] = 1; in.paired[3] = 1; in.buttons[1] = CROSS; step(20);
    assert(out.mirror == 1 && out.src[1] == 2 && out.src[2] == 3 && out.src[3] == -1);
    /* four pads, all separate (override): Vita + three */
    in.mode = MP5_PADS_OWN; in.paired[4] = 1; step(1);
    assert(out.src[0] == 0 && out.src[1] == 1 && out.src[2] == 2 && out.src[3] == 3);
    /* unplugging the pad forgets what was learned */
    mp5_plan_reset(); clr(); in.paired[1] = 1; in.buttons[1] = CROSS; step(6); in.buttons[1] = 0; step(1); in.buttons[1] = SQUARE; step(6); in.buttons[1] = 0; step(1);
    assert(out.separate_learned);
    in.paired[1] = 0; step(1); in.paired[1] = 1; step(1);
    assert(!out.separate_learned && out.mirror == 1);
    puts("plan ok");
    return 0;
}

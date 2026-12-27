#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m501/game_master.h"

static CTickTimer lbl_1_bss_C0(120);
static CTickTimer lbl_1_bss_C4(210);
static CTickTimer lbl_1_bss_C8(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m501::CGameMaster();
    core->setup(1, 0x2000);
}

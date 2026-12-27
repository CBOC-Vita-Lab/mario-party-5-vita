#include <string.h>
#include "game/hu3d.h"
#include "REL/m517Dll/game_master.h"

static CTickTimer lbl_1_bss_A28(120);
static CTickTimer lbl_1_bss_A2C(210);
static CTickTimer lbl_1_bss_A30(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m517::CGameMaster();
    core->setup(1, 0x2000);
}

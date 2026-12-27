#include "REL/m537Dll.h"

static CTickTimer lbl_1_bss_A18(120);
static CTickTimer lbl_1_bss_A1C(210);
static CTickTimer lbl_1_bss_A20(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m537::CGameMaster();
    core->setup(1, 0x2000);
}

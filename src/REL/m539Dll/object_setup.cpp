#include "REL/m539Dll.h"

static CTickTimer lbl_1_bss_A20(120);
static CTickTimer lbl_1_bss_A24(210);
static CTickTimer lbl_1_bss_A28(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m539::CGameMaster();
    core->setup(1, 0x2000);
}

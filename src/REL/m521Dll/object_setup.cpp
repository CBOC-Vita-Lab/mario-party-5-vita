#include "REL/m521Dll.h"

extern "C" void ObjectSetup(void);
extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m521::CGameMaster();
    core->setup(1, 0x2000);
}

static CTickTimer lbl_1_bss_A88(120);
static CTickTimer lbl_1_bss_A8C(210);
static CTickTimer lbl_1_bss_A90(210);

#include "REL/m579Dll.h"

static CTickTimer lbl_1_bss_A38(120);
static CTickTimer lbl_1_bss_A3C(210);
static CTickTimer lbl_1_bss_A40(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m579::CGameMaster();
    core->setup(1, 0x2000);
}

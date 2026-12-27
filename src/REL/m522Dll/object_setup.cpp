#include "REL/m522Dll.h"

static CTickTimer lbl_1_bss_A20(120);
static CTickTimer lbl_1_bss_A24(210);
static CTickTimer lbl_1_bss_A28(210);

extern "C" void ObjectSetup(void);
extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m522::CGameMaster();
    core->actorSetup();
}

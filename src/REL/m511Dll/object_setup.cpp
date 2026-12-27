#include "REL/m511Dll.h"

static CTickTimer lbl_1_bss_A40(120);
static CTickTimer lbl_1_bss_A44(210);
static CTickTimer lbl_1_bss_A48(210);

extern "C" void ObjectSetup(void);
extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m511::CGameMaster();
    core->setup(1, 0x2000);
}

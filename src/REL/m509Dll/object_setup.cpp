#include "REL/mg_cpp/prolog.cpp"
#include "REL/m509Dll.h"

static CTickTimer lbl_1_bss_58(120);
static CTickTimer lbl_1_bss_5C(210);
static CTickTimer lbl_1_bss_60(210);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m509::CGameMaster();
    core->setup(1, 0x2000);
}

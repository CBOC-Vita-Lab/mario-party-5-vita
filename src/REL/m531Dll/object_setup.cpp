#include "REL/m531Dll.h"

static CTickTimer lbl_1_bss_60(120);
static CTickTimer lbl_1_bss_64(210);
static CTickTimer lbl_1_bss_68(210);

// harmless: only the CGameBase/CFlow vtable symbols differ (originals in .data 3F8/120, compiler-generated here).
extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new CFlow();
    core->setup(50, 0x2000);
}

CGameBase::~CGameBase()
{
}

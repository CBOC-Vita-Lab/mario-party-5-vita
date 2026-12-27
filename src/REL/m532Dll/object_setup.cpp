#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m532Dll.h"

static CTickTimer lbl_1_bss_A30(120);
static CTickTimer lbl_1_bss_A34(210);
static CTickTimer lbl_1_bss_A38(210);
static CTickTimer lbl_1_bss_A3C(300);
static CTickTimer lbl_1_bss_A40(60);

extern "C" void ObjectSetup(void)
{
    CMinigameCore *core = new m532::CGameMaster();
    core->setup(1, 0x2000);
}

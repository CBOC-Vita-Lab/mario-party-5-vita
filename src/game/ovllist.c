#include "game/object.h"

#ifdef TARGET_PC
// statically linked modules: the table name is the bare module name (key of port_modules[], include/port/modules.h)
#define DLL(name) { #name, 0 },
#else
#define DLL(name) { "dll/" #name ".rel", 0 },
#endif

OVLTBL _ovltbl[] = {
    #include "ovl_table.h"
    { NULL, -1 }
};

#undef DLL
#ifndef DATANUM_W03S_H
#define DATANUM_W03S_H

#include "datadir_enum.h"

// Mario Party 5 Story Mode world 3 (w03sDll) data ids.
// Names for files 4 and 6 are descriptive guesses; the ids themselves come from the asm.
enum {
    W03S_BIN_masuData = DATANUM(DATA_w03s, 0),
    W03S_HSF_map,
    W03S_HSF_scrollCol,
    W03S_HSF_capsuleCol,
    W03S_HSF_obj4,
    W03S_HSF_obj5,
    W03S_HSF_obj6,
};

// Effect sprite animations are loaded from the party board's (w03) data directory.
enum {
    W03S_ANM_effTaki = DATANUM(DATA_w03, 0x11),
    W03S_ANM_effSplash,
    W03S_ANM_effUnk13,
    W03S_ANM_effUnk14,
    W03S_ANM_effUnk15,
};

#endif

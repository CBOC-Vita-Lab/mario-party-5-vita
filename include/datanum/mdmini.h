#ifndef DATANUM_MDMINI_H
#define DATANUM_MDMINI_H

#include "datadir_enum.h"

#define MDMINI_CHAR(charName) \
    MDMINI_HSF_##charName, \
    MDMINI_HSF_##charName##_idle, \
    MDMINI_HSF_##charName##_win

// Names of files 0x1E and up are inferred from how the module uses them.
enum {
    MDMINI_DUMMY_FILE = DATANUM(DATA_mdmini, 0)-1,
    MDMINI_CHAR(mario), //0
    MDMINI_CHAR(luigi), //3
    MDMINI_CHAR(peach), //6
    MDMINI_CHAR(yoshi), //9
    MDMINI_CHAR(wario), //12
    MDMINI_CHAR(daisy), //15
    MDMINI_CHAR(waluigi), //18
    MDMINI_CHAR(kinopio), //21
    MDMINI_CHAR(teresa), //24
    MDMINI_CHAR(minikoopa), //27
    MDMINI_HSF_star, //30 (0x1E)
    MDMINI_HSF_unk1F, //31
    MDMINI_HSF_stage, //32 (0x20)
    MDMINI_HSF_touei, //33 (0x21)
    MDMINI_HSF_ring_base, //34 (0x22)
    MDMINI_HSF_ring, //35 (0x23)
    MDMINI_HSF_cap_mode0, //36 (0x24)
    MDMINI_HSF_cap_mode1, //37
    MDMINI_HSF_cap_mode2, //38
    MDMINI_HSF_cap_mode3, //39
    MDMINI_HSF_cap_mode4, //40
    MDMINI_HSF_cap_mode5, //41 (0x29)
    MDMINI_HSF_unk2A, //42
    MDMINI_HSF_unk2B, //43
    MDMINI_HSF_cap_a, //44 (0x2C)
    MDMINI_HSF_cap_b, //45 (0x2D)
    MDMINI_HSF_unk2E, //46
    MDMINI_HSF_star_mot0, //47 (0x2F)
    MDMINI_HSF_star_mot1, //48
    MDMINI_HSF_star_mot2, //49 (0x31)
    MDMINI_ANM_cursor, //50 (0x32)
    MDMINI_ANM_cursor_glow, //51
    MDMINI_ANM_win_frame, //52 (0x34)
    MDMINI_ANM_win_bg, //53
    MDMINI_ANM_unk36, //54
    MDMINI_ANM_unk37, //55
    MDMINI_ANM_unk38, //56
    MDMINI_ANM_unk39, //57
    MDMINI_ANM_unk3A, //58
    MDMINI_ANM_unk3B, //59
    MDMINI_ANM_unk3C, //60
    MDMINI_ANM_unk3D, //61
};

#undef MDMINI_CHAR

#endif

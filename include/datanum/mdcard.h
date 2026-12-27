#ifndef DATANUM_MDCARD_H
#define DATANUM_MDCARD_H

#include "datadir_enum.h"

// Names derived from the model name table (mdlInfo) in mdcardDll and from how each file is used; archive contents not inspected.
enum {
    MDCARD_HSF_star = DATANUM(DATA_mdcard, 0),
    MDCARD_HSF_box = DATANUM(DATA_mdcard, 1),
    MDCARD_HSF_stage = DATANUM(DATA_mdcard, 2),
    MDCARD_HSF_pin0_mario = DATANUM(DATA_mdcard, 3),
    MDCARD_HSF_pin1_mario = DATANUM(DATA_mdcard, 4),
    MDCARD_HSF_pin2_mario = DATANUM(DATA_mdcard, 5),
    MDCARD_HSF_pin0_luigi = DATANUM(DATA_mdcard, 6),
    MDCARD_HSF_pin1_luigi = DATANUM(DATA_mdcard, 7),
    MDCARD_HSF_pin2_luigi = DATANUM(DATA_mdcard, 8),
    MDCARD_HSF_pin0_peach = DATANUM(DATA_mdcard, 9),
    MDCARD_HSF_pin1_peach = DATANUM(DATA_mdcard, 10),
    MDCARD_HSF_pin2_peach = DATANUM(DATA_mdcard, 11),
    MDCARD_HSF_pin0_yoshi = DATANUM(DATA_mdcard, 12),
    MDCARD_HSF_pin1_yoshi = DATANUM(DATA_mdcard, 13),
    MDCARD_HSF_pin2_yoshi = DATANUM(DATA_mdcard, 14),
    MDCARD_HSF_pin0_wario = DATANUM(DATA_mdcard, 15),
    MDCARD_HSF_pin1_wario = DATANUM(DATA_mdcard, 16),
    MDCARD_HSF_pin2_wario = DATANUM(DATA_mdcard, 17),
    MDCARD_HSF_pin0_daisy = DATANUM(DATA_mdcard, 18),
    MDCARD_HSF_pin1_daisy = DATANUM(DATA_mdcard, 19),
    MDCARD_HSF_pin2_daisy = DATANUM(DATA_mdcard, 20),
    MDCARD_HSF_pin0_waluigi = DATANUM(DATA_mdcard, 21),
    MDCARD_HSF_pin1_waluigi = DATANUM(DATA_mdcard, 22),
    MDCARD_HSF_pin2_waluigi = DATANUM(DATA_mdcard, 23),
    MDCARD_HSF_finger = DATANUM(DATA_mdcard, 24),
    MDCARD_HSF_card_root = DATANUM(DATA_mdcard, 25),
    MDCARD_HSF_card_item = DATANUM(DATA_mdcard, 26),
    MDCARD_HSF_card_event = DATANUM(DATA_mdcard, 27),
    MDCARD_HSF_card_koopa = DATANUM(DATA_mdcard, 28),
    MDCARD_HSF_card_star = DATANUM(DATA_mdcard, 29),
    MDCARD_HSF_man = DATANUM(DATA_mdcard, 30),
    MDCARD_HSF_com = DATANUM(DATA_mdcard, 31),
    MDCARD_MOT_star_mot0 = DATANUM(DATA_mdcard, 32),
    MDCARD_MOT_star_mot1 = DATANUM(DATA_mdcard, 33),
    MDCARD_MOT_pin_mot_a = DATANUM(DATA_mdcard, 34),
    MDCARD_MOT_pin_mot_b = DATANUM(DATA_mdcard, 35),
    MDCARD_ANM_spr_anim0 = DATANUM(DATA_mdcard, 36),
    MDCARD_ANM_spr_anim1 = DATANUM(DATA_mdcard, 37),
    MDCARD_ANM_spr_anim2 = DATANUM(DATA_mdcard, 38),
    MDCARD_ANM_spr_anim3 = DATANUM(DATA_mdcard, 39),
    MDCARD_ANM_spr_anim4 = DATANUM(DATA_mdcard, 40),
    MDCARD_ANM_spr_anim5 = DATANUM(DATA_mdcard, 41),
};

#endif

#include "dolphin.h"

// Password codec: packs a 14-bit value (+0x18EF bias) with a 2-bit digit-sum
// check and an 8-bit byte-sum check into 24 bits, scatters the bits with a
// permutation table and writes 4 characters (6 bits each) from a 64-entry
// character table (Shift-JIS-ish letter bytes). Only reachable from the
// debug thunks fn_801A8F84/fn_801A8F88 (unused in release).

s32 fn_801A7F78(u8 *str);
void fn_801A80A8(void);

// 64 character codes used in the password string
u8 lbl_801D7FF0[0x40] = {
    0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
    0x4B, 0x4C, 0x4D, 0x4E, 0x50, 0x51, 0x52, 0x53,
    0x54, 0x55, 0x56, 0x57, 0x59, 0x5A, 0x91, 0x92,
    0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A,
    0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2,
    0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA,
    0xAB, 0xAC, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3,
    0xB4, 0xB5, 0xB6, 0xB7, 0xB9, 0xBA, 0xBC, 0xBD,
};

// bit permutation: source bit i of the 24-bit word goes to bit table[i]
s32 lbl_801D8030[24] = {
    13, 8, 16, 2, 18, 4, 22, 9, 20, 17, 6, 15,
    11, 23, 5, 10, 0, 12, 3, 14, 7, 1, 21, 19,
};

// reverse lookup: character code - 0x20 -> 6-bit index (0xFF = invalid)
u8 lbl_80287F20[0xE0];

// fn_801A7E90: PasswordEncode(value, out[4])
void fn_801A7E90(s32 value, u8 *out)
{
    u32 base = value + 0x18EF;
    u32 tmp = base;
    u32 sum = 0;
    u32 bits;
    s32 i;

    for (i = 0; i < 7; i++) {
        sum += tmp & 3;
        tmp >>= 2;
    }
    sum &= 3;
    tmp = base + (sum << 14);
    sum = ((tmp & 0xFF) + ((tmp >> 8) & 0xFF)) & 0xFF;
    tmp += sum << 16;
    bits = 0;
    for (i = 0; i < 24; i++) {
        bits |= (tmp & 1) << lbl_801D8030[i];
        tmp >>= 1;
    }
    for (i = 0; i < 4; i++) {
        out[i] = lbl_801D7FF0[bits & 0x3F];
        bits >>= 6;
    }
}

// fn_801A7F78: PasswordDecode(str[4]) -> value, or -1 if invalid
s32 fn_801A7F78(u8 *str)
{
    u32 bits;
    u32 sum;
    u32 code;
    s32 i;
    u32 tmp;

    fn_801A80A8();
    bits = 0;
    for (i = 0; i < 4; i++) {
        bits <<= 6;
        code = lbl_80287F20[*(str + 3 - i) - 0x20];
        if (code > 0x40) {
            return -1;
        }
        bits |= code;
    }
    tmp = 0;
    for (i = 23; i >= 0; i--) {
        tmp <<= 1;
        tmp |= (bits >> lbl_801D8030[i]) & 1;
    }
    sum = ((tmp & 0xFF) + ((tmp >> 8) & 0xFF)) & 0xFF;
    if (sum != ((tmp >> 16) & 0xFF)) {
        return -1;
    }
    tmp &= 0xFFFF;
    bits = tmp;
    sum = 0;
    for (i = 0; i < 7; i++) {
        sum += tmp & 3;
        tmp >>= 2;
    }
    sum &= 3;
    if (sum != ((bits >> 14) & 3)) {
        return -1;
    }
    return (bits & 0x3FFF) - 0x18EF;
}

// fn_801A80A8: build the reverse character table
void fn_801A80A8(void)
{
    s32 i;

    for (i = 0; i < 0xE0; i++) {
        lbl_80287F20[i] = 0xFF;
    }
    for (i = 0; i < 0x40; i++) {
        lbl_80287F20[lbl_801D7FF0[i] - 0x20] = i;
    }
}

/* MWCC runtime / MSL data that the TARGET_PC build leaves out (src/MSL_C.PPCEABI.bare.H/float.c: the NAN/INFINITY macros
 * of include/math.h read these two words). unsigned long is 32 bits on the -m32 host and on the Vita, as on the GameCube. */
unsigned long __float_nan[] = { 0x7FFFFFFF };
unsigned long __float_huge[] = { 0x7F800000 };

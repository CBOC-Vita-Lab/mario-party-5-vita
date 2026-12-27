/* Read-only marker that port/vita/seg0_pad.ld places after a 64 KiB alignment at the end of segment 0 (code + read-only data).  It has to be an
 * input section of its own with read-only flags: a pad made of linker-script bytes alone made segment 0 writable (RWE), which the Vita's loader
 * may refuse for an executable segment. */
__attribute__((section(".mp5_seg0_pad"), used, aligned(4))) const unsigned char mp5_seg0_pad[16] = { 0x4d, 0x50, 0x35, 0x00 };

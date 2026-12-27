/* vita-elf-create appends the SCE module data (imports/exports, ~4 KiB and growing) right after the end of segment 0, and refuses when segment 1
 * (data, placed at the next 64 KiB boundary) starts closer than that ("Cannot allocate N bytes for SCE data at end of segment 0; segment 1 overlaps").
 * The margin moved with every code change (0x42c on 19 Dec, then negative).  This ends segment 0 just past a 64 KiB boundary, so segment 1 starts
 * almost 64 KiB later and the SCE data always fits (at most 64 KiB of zeros in the file).  The section's only input is the read-only
 * mp5_seg0_pad (port/vita/src/seg0_pad.c), so segment 0 stays R E.  Passed with -Wl,-T (INSERT: augments the default script). */
SECTIONS
{
  .mp5_seg0_pad : { . = ALIGN(0x10000); KEEP(*(.mp5_seg0_pad)) }
}
INSERT AFTER .eh_frame;

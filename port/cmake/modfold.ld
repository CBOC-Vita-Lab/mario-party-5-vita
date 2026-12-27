/* modfold.ld: partial-link (ld -r -d -T) script for one REL module.
 * Folds every writable data section into plain .data / .bss so that the later `objcopy --rename-section .data=pm_<M>_data
 * --rename-section .bss=pm_<M>_bss` covers all of the module's mutable state and the overlay reset (gen_module_table.py) clears it.
 * Without this, C++ template statics, inline-function static locals and guard variables (.data.<mangled>, .bss.<mangled>,
 * .data.rel.local, .sdata, COMMON ...) stay as separate sections that the reset never touches.
 * INSERT keeps the default relocatable script for everything else (.text, .rodata, .eh_frame, .init_array ...). */
SECTIONS
{
  .data : { *(.data .data.* .gnu.linkonce.d.* .sdata .sdata.*) }
  .bss  : { *(.bss .bss.* .gnu.linkonce.b.* .sbss .sbss.* COMMON) }
}
INSERT BEFORE .text;

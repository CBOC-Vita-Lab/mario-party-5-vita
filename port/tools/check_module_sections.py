#!/usr/bin/env python3
"""check_module_sections.py <module> <final.o> ...   build check for a linked REL module object (host elf_i386 or Vita ARM, ELF32 LE/BE).

Fails (exit 1) if the object has a writable+alloc section other than pm_<M>_data / pm_<M>_bss / pm_<M>_ctors / pm_<M>_rodata, a TLS section, or a common
symbol. Such a section is mutable game state that the overlay reset (port_modules[].reset, gen_module_table.py) never clears: it would survive an
overlay unload/reload (on a GameCube the REL is reloaded from disc and starts fresh) and break lockstep.
pm_<M>_ctors is the module's renamed .init_array: the global startup must not run it (it would run before the reset zeroes .bss); reset_<M>() runs it after each
reset, like the REL _prolog does. A leftover .init_array/.ctors/.preinit_array therefore fails too.
Usage: check_module_sections.py [--verbose] <module> <obj>"""
import struct, sys

SHF_WRITE, SHF_ALLOC, SHF_TLS = 1, 2, 0x400
SHN_COMMON = 0xfff2


def sections(path):
    d = open(path, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1:
        raise SystemExit(f'{path}: not an ELF32 object')
    e = '<' if d[5] == 1 else '>'
    shoff, = struct.unpack_from(e + 'I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(e + 'HHH', d, 0x2e)
    sh = [struct.unpack_from(e + '10I', d, shoff + i * shentsize) for i in range(shnum)]
    stroff = sh[shstrndx][4]
    def nm(o):
        return d[stroff + o:d.index(b'\0', stroff + o)].decode()
    secs = [(nm(s[0]), s[1], s[2], s) for s in sh]
    commons = []
    for name, typ, flags, s in secs:
        if typ == 2:  # SYMTAB
            strtab = sh[s[6]][4]
            for i in range(s[5] // 16):
                st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(e + 'IIIBBH', d, s[4] + i * 16)
                if st_shndx == SHN_COMMON:
                    commons.append(d[strtab + st_name:d.index(b'\0', strtab + st_name)].decode())
    return secs, commons


def main():
    a = [x for x in sys.argv[1:] if x != '--verbose']
    verbose = '--verbose' in sys.argv
    mod, obj = a
    allowed = {f'pm_{mod}_data', f'pm_{mod}_bss', f'pm_{mod}_rodata', f'pm_{mod}_ctors'}  # _ctors: the module's static constructors (.init_array renamed so the CRT does not run them at startup; reset() runs them)
    secs, commons = sections(obj)
    bad = []
    for name, typ, flags, s in secs:
        if flags & SHF_ALLOC and (flags & SHF_WRITE or flags & SHF_TLS):
            if name in allowed or name in ('.init_array.00099', '.fini_array.00099'):  # .00099: AddressSanitizer registers the module's globals (MP5_SANITIZE host build), once, at startup
                continue
            bad.append(name)
    for c in commons:
        bad.append(f'COMMON symbol {c}')
    if bad:
        print(f'check_module_sections: {obj}: module {mod} has mutable state outside pm_{mod}_data/bss, which the overlay reset never clears:', file=sys.stderr)
        for b in bad[:40]:
            print(f'    {b}', file=sys.stderr)
        if len(bad) > 40:
            print(f'    ... and {len(bad) - 40} more', file=sys.stderr)
        print('  fix: link with port/cmake/modfold.ld (modules.cmake does), do not rename/place such data by hand', file=sys.stderr)
        sys.exit(1)
    if verbose:
        print(f'{obj}: ok')

main()

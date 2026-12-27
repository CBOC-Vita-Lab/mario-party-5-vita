#ifndef TARGET_PC /* Metrowerks pointer-to-member runtime (PPC asm): GCC builds use their own C++ ABI */
// Metrowerks runtime: pointer-to-member-function helpers.
typedef struct __ptmf {
    long this_delta;
    long vtbl_offset;
    union {
        void *func_addr;
        long ventry_offset;
    } f_data;
} __ptmf;

extern const __ptmf __ptmf_null = { 0, 0, 0 };

asm long __ptmf_test(register __ptmf *ptmf)
{
    nofralloc
    lwz r5, 0(r3)
    lwz r6, 4(r3)
    lwz r7, 8(r3)
    li r3, 1
    cmpwi r5, 0
    cmpwi cr6, r6, 0
    cmpwi cr7, r7, 0
    bnelr
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

asm long __ptmf_cmpr(register __ptmf *a, register __ptmf *b)
{
    nofralloc
    lwz r5, 0(r3)
    lwz r6, 0(r4)
    lwz r7, 4(r3)
    lwz r8, 4(r4)
    lwz r9, 8(r3)
    lwz r10, 8(r4)
    li r3, 1
    cmpw r5, r6
    cmpw cr6, r7, r8
    cmpw cr7, r9, r10
    bnelr
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

asm void __ptmf_call(...)
{
    nofralloc
    lwz r0, 0(r12)
    lwz r11, 4(r12)
    lwz r12, 8(r12)
    cmpwi r11, 0
    add r3, r3, r0
    blt L_call_direct
    lwzx r12, r3, r12
    add r12, r12, r11
    lwz r0, 4(r12)
    lwz r12, 0(r12)
    add r3, r3, r0
L_call_direct:
    mtctr r12
    bctr
}

asm void __ptmf_call4(...)
{
    nofralloc
    lwz r0, 0(r12)
    lwz r11, 4(r12)
    lwz r12, 8(r12)
    cmpwi r11, 0
    add r4, r4, r0
    blt L_call4_direct
    lwzx r12, r4, r12
    add r12, r12, r11
    lwz r0, 4(r12)
    lwz r12, 0(r12)
    add r4, r4, r0
L_call4_direct:
    mtctr r12
    bctr
}

asm void __ptmf_scall(...)
{
    nofralloc
    lwz r0, 0(r12)
    lwz r11, 4(r12)
    lwz r12, 8(r12)
    add r3, r3, r0
    cmpwi r11, 0
    blt L_scall_direct
    lwzx r12, r3, r12
    lwzx r12, r12, r11
L_scall_direct:
    mtctr r12
    bctr
}

asm void __ptmf_scall4(...)
{
    nofralloc
    lwz r0, 0(r12)
    lwz r11, 4(r12)
    lwz r12, 8(r12)
    add r4, r4, r0
    cmpwi r11, 0
    blt L_scall4_direct
    lwzx r12, r4, r12
    lwzx r12, r12, r11
L_scall4_direct:
    mtctr r12
    bctr
}

__ptmf *__ptmf_cast(long offset, register __ptmf *src, register __ptmf *dst)
{
    dst->this_delta = src->this_delta + offset;
    dst->vtbl_offset = src->vtbl_offset;
    dst->f_data.func_addr = src->f_data.func_addr;
    return dst;
}
#endif /* !TARGET_PC */

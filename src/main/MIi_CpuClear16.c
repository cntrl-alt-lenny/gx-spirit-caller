/* Fills two bytes at a time. The byte count must be even.
 * Written in assembly, same reason as Fill32: mwcc doesn't emit the
 * predicated `strlth {r0}` single-register conditional-store idiom
 * from any natural C loop form (see src/main/Fill32.c for the 4-byte-stride
 * sibling with the identical shape).
 */

asm void MIi_CpuClear16(int value, void *dst, unsigned int size) {
    nofralloc
    mov     r3, #0x0
loop_top:
    cmp     r3, r2
    strlth  r0, [r1, r3]
    addlt   r3, r3, #0x2
    blt     loop_top
    bx      lr
}

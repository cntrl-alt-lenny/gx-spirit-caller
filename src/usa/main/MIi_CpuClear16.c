/* MIi_CpuClear16: 2-byte-stride memory fill. Sibling of Fill32, same address neighbourhood
 * (0x02094398, immediately before the function at 0x020943b0, Fill32, and Copy32). Arg convention:
 * (value, dest, size_bytes). r0 = fill value (low halfword used), r1 = dest pointer, r2 = count in
 * bytes. Loop writes 2 bytes per iteration. size_bytes is expected to be a multiple of 2 — callers
 * guarantee alignment, same contract as Fill32.
 *
 * Ships as `asm void`, same reason as Fill32: mwcc doesn't emit the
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

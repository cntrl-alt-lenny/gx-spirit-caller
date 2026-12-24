/* Copies two bytes at a time. The byte count must be even.
 * Written in assembly, same reason as Copy32: mwcc doesn't emit the
 * predicated `ldrlth`/`strlth` single-register conditional load/store
 * idiom from any natural C loop form (see src/main/Copy32.c for the
 * 4-byte-stride sibling with the identical
 * shape).
 */

asm void MIi_CpuCopy16(const void *src, void *dst, unsigned int size) {
    nofralloc
    mov     ip, #0x0
loop_top:
    cmp     ip, r2
    ldrlth  r3, [r0, ip]
    strlth  r3, [r1, ip]
    addlt   ip, ip, #0x2
    blt     loop_top
    bx      lr
}

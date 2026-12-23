/* func_020943b0: 2-byte-stride memory copy. Sibling of Copy32, same
 * address neighbourhood (0x020943b0, immediately before Fill32/
 * Copy32). Arg convention: (src, dst, size_bytes). r0 = const src
 * pointer, r1 = dst pointer, r2 = count in bytes. Loop copies 2 bytes
 * per iteration. size_bytes is expected to be a multiple of 2 —
 * callers guarantee alignment, same contract as Copy32. Likely
 * Copy16's natural name (matching Fill32/Copy32's convention), but not
 * renamed here — see func_02094398.c for why (a rename attempt here
 * broke the link across ~10 callers).
 */

asm void func_020943b0(const void *src, void *dst, unsigned int size) {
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

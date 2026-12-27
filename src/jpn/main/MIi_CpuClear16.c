/* The size is in bytes. Each iteration fills one halfword. */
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

/* The first halfword is read even though it does not contribute to the return value. */
asm unsigned long long get48bits_3(const unsigned short *last) {
    nofralloc
    ldrh    r1, [r0, #0x0]
    ldrh    r2, [r0, #-0x2]
    ldrh    r3, [r0, #-0x4]
    orr     r0, r3, r2, lsl #0x10
    bx      lr
}

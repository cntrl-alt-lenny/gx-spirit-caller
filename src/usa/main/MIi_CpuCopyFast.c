asm void MIi_CpuCopyFast(const void *src, void *dst, unsigned int size) {
    nofralloc
    stmdb sp!, {r4, r5, r6, r7, r8, r9, r10}
    add r10, r1, r2
    mov ip, r2, lsr #0x5
    add ip, r1, ip, lsl #0x5
copyBlocks:
    cmp r1, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
    stmltia r1!, {r2, r3, r4, r5, r6, r7, r8, r9}
    blt copyBlocks
copyRemainingWords:
    cmp r1, r10
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt copyRemainingWords
    ldmia sp!, {r4, r5, r6, r7, r8, r9, r10}
    bx lr
}

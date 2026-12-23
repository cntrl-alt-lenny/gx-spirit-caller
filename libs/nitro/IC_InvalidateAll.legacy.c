/* Throws away everything in the instruction cache. C has no word for coprocessor registers. */
asm void IC_InvalidateAll(void) {
    mov     r0, #0
    mcr     p15, 0, r0, c7, c5, 0
    bx      lr
}

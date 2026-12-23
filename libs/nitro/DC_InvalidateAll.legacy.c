/* Throws away everything in the data cache without writing it back. C has no word for
 * coprocessor registers. */
asm void DC_InvalidateAll(void) {
    mov     r0, #0
    mcr     p15, 0, r0, c7, c6, 0
    bx      lr
}

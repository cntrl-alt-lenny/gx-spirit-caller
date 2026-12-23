/* Waits until all writes on their way have reached memory. C has no word for coprocessor
 * registers. */
asm void DC_WaitWriteBufferEmpty(void) {
    mov     r0, #0
    mcr     p15, 0, r0, c7, c10, 4
    bx      lr
}

/* Stops the processor until the next interrupt. C has no word for coprocessor registers. */
asm void OS_Halt(void) {
    mov     r0, #0
    mcr     p15, 0, r0, c7, c0, 4
    bx      lr
}

/* Switches the memory protection on: bit 0 of the control register. C has no word for
 * coprocessor registers. */
asm void OS_EnableProtectionUnit(void) {
    mrc     p15, 0, r0, c1, c0, 0
    orr     r0, r0, #1
    mcr     p15, 0, r0, c1, c0, 0
    bx      lr
}

/* Switches the memory protection off: bit 0 of the control register. C has no word for
 * coprocessor registers. */
asm void OS_DisableProtectionUnit(void) {
    mrc     p15, 0, r0, c1, c0, 0
    bic     r0, r0, #1
    mcr     p15, 0, r0, c1, c0, 0
    bx      lr
}

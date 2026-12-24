/* Restarts the program: BIOS call 0x00. There is no C for `swi`. */
#pragma thumb on
asm void SoftReset(void) {
    nofralloc
    swi 0x0
    bx lr
}
#pragma thumb reset

/* Halts until the next vertical blank: BIOS call 0x05. There is no C for `swi`. */
#pragma thumb on
asm void VBlankIntrWait(void) {
    nofralloc
    mov r2, #0
    swi 0x5
    bx lr
}
#pragma thumb reset

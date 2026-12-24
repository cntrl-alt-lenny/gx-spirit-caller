/* Unpacks run-length data, in bytes: BIOS call 0x14. There is no C for `swi`. */
#pragma thumb on
asm void RLUnCompReadNormalWrite8bit(void) {
    nofralloc
    swi 0x14
    bx lr
}
#pragma thumb reset

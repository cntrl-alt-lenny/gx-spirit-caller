/* Widens packed values of a few bits: BIOS call 0x10. There is no C for `swi`. */
#pragma thumb on
asm void BitUnPack(void) {
    nofralloc
    swi 0x10
    bx lr
}
#pragma thumb reset

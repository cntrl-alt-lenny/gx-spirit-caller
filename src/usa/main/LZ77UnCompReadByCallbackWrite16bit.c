/* Unpacks LZ77 data that callbacks read, in halfwords: BIOS call 0x12. There is no C for `swi`. */
#pragma thumb on
asm void LZ77UnCompReadByCallbackWrite16bit(void) {
    nofralloc
    swi 0x12
    bx lr
}
#pragma thumb reset

/* The CRC-16 of a block: BIOS call 0x0e. There is no C for `swi`. */
#pragma thumb on
asm void GetCRC16(void) {
    nofralloc
    swi 0xe
    bx lr
}
#pragma thumb reset

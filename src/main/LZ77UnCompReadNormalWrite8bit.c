/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void LZ77UnCompReadNormalWrite8bit(const void *src, void *dst) {
    nofralloc
    swi 0x11
    bx  lr
}

#pragma thumb reset

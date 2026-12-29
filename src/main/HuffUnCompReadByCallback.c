/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void HuffUnCompReadByCallback(const void *src, void *dst, const void *cbParam, const void *cbFuncs) {
    nofralloc
    swi 0x13
    bx  lr
}

#pragma thumb reset

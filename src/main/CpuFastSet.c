/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void CpuFastSet(const void *src, void *dst, unsigned int lenMode) {
    nofralloc
    swi 0xc
    bx  lr
}

#pragma thumb reset

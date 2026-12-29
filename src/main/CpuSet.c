/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void CpuSet(const void *src, void *dst, unsigned int lenMode) {
    nofralloc
    swi 0xb
    bx  lr
}

#pragma thumb reset

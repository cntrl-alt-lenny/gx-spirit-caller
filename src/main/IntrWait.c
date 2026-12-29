/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void IntrWait(int waitFlag, unsigned int intrFlag) {
    nofralloc
    swi 0x4
    bx  lr
}

#pragma thumb reset

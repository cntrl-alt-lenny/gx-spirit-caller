/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm void Halt(void) {
    nofralloc
    swi 0x6
    bx  lr
}

#pragma thumb reset

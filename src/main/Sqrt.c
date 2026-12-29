/* Call the BIOS directly in Thumb mode without a stack frame. */

#pragma thumb on

asm unsigned int Sqrt(unsigned int x) {
    nofralloc
    swi 0xd
    bx  lr
}

#pragma thumb reset

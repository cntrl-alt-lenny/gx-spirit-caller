/* Signed division: BIOS call 0x09. There is no C for `swi`. */
#pragma thumb on
asm void Div(void) {
    nofralloc
    swi 0x9
    bx lr
}
#pragma thumb reset

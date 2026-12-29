/* The compiler does not generate clz for the leading zero count in C. */
#include "../game/wireless_scan.h"

asm int WcmCountBits(unsigned int bits) {
    nofralloc
    mov r1, r0
    mov r0, #0x0
    mov r3, #0x1
clearHighestBit:
    clz r2, r1
    rsbs r2, r2, #0x1f
    bxcc lr
    bic r1, r1, r3, lsl r2
    add r0, r0, #0x1
    b clearHighestBit
}

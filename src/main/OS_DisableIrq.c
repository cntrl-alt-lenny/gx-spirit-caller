/* Return the previous interrupt mask so the caller can restore it. */
#include <nitro/os_irq.h>

asm int OS_DisableIrq(void) {
    nofralloc
    mrs     r0, cpsr
    orr     r1, r0, #0x80
    msr     cpsr_c, r1
    and     r0, r0, #0x80
    bx      lr
}

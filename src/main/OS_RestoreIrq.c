/* Return the previous interrupt mask so the caller can restore it. */
#include <nitro/os_irq.h>

asm int OS_RestoreIrq(int previous) {
    nofralloc
    mrs     r1, cpsr
    bic     r2, r1, #0x80
    orr     r2, r2, r0
    msr     cpsr_c, r2
    and     r0, r1, #0x80
    bx      lr
}

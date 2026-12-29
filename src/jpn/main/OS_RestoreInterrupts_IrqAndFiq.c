/* Restores the IRQ and FIQ mask bits and leaves their previous values in r0. */

#include "../game/irq_control.h"

asm void OS_RestoreInterrupts_IrqAndFiq(int state) {
    nofralloc
    mrs     r1, cpsr
    bic     r2, r1, #0xc0
    orr     r2, r2, r0
    msr     cpsr_c, r2
    and     r0, r1, #0xc0
    bx      lr
}

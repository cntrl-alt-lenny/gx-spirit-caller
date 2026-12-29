/* Disables IRQs and FIQs and returns their previous mask bits. */

#include "../game/irq_control.h"

asm int OS_DisableInterrupts_IrqAndFiq(void) {
    nofralloc
    mrs     r0, cpsr
    orr     r1, r0, #0xc0
    msr     cpsr_c, r1
    and     r0, r0, #0xc0
    bx      lr
}

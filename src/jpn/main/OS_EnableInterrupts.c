/* Enables IRQs and leaves the previous IRQ mask bit in r0. */

#include "../game/irq_control.h"

asm void OS_EnableInterrupts(void) {
    nofralloc
    mrs     r0, cpsr
    bic     r1, r0, #0x80
    msr     cpsr_c, r1
    and     r0, r0, #0x80
    bx      lr
}

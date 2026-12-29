/* Returns 0x80 if IRQs are disabled, or zero if enabled. */

#include "game/irq_control.h"

asm int OS_GetCpsrIrq(void) {
    nofralloc
    mrs     r0, cpsr
    and     r0, r0, #0x80
    bx      lr
}

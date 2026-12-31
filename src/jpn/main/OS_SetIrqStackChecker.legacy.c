#include "../game/stack_layout.h"

/* Writes the markers at both ends of the interrupt stack.
 * Exception allowed by the owner: the size is a constant of the linker, because the original loads
 * it as an address and subtracts it at run time. */
void OS_SetIrqStackChecker(void) {
    /* The last word. Written with IRQ_STACK_TOP it is another instruction. */
    *(unsigned int *)((unsigned int)gDtcmStart + (IRQ_STACK_END - 4)) = STACK_TOP_MARKER;
    *(unsigned int *)(IRQ_STACK_TOP - IRQ_STACK_SIZE) = STACK_BOTTOM_MARKER;
}

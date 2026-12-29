/* Gpi_IgnoreDebugMessage: 3-instruction stub that homes the four argument registers
 * to the stack and returns. This is mwcc's prologue/epilogue for an empty
 * variadic function (the {r0-r3} save is the va register-spill area).
 *
 *   stmdb sp!, {r0, r1, r2, r3}
 *   add   sp, sp, #0x10
 *   bx    lr
 */
#include "../game/buddy_service.h"

void Gpi_IgnoreDebugMessage(int a, ...) {
    (void)a;
}

/* sys_readc: SVC #0x123456 with arg-1 = 0, code 7. Sibling of
 * sys_writec with a different selector + zero arg.
 */

#include "../game/standard_file.h"

asm int sys_readc(void) {
    nofralloc
    str     lr, [sp, #-0x4]!
    mov     r1, #0x0
    mov     r0, #0x7
    swi     0x123456
    ldr     pc, [sp], #0x4
}

/* Text_FreeFonts: call(2) + Fill32(0, data_02102d04, 0x48).
 *
 *     stmdb sp!, {r3, lr}
 *     mov   r0, #0x2
 *     bl    Memory_FreeGroup
 *     ldr   r1, .L_02001bc4
 *     mov   r0, #0x0
 *     mov   r2, #0x48
 *     bl    Fill32
 *     ldmia sp!, {r3, pc}
 *  .L_02001bc4: .word data_02102d04
 */

#include <nitro/mi.h>

extern void Memory_FreeGroup(int x);
extern char data_02102d04[];

void Text_FreeFonts(void) {
    Memory_FreeGroup(2);
    Fill32(0, data_02102d04, 0x48);
}

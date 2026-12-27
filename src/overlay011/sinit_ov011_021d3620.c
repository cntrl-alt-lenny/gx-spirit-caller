/* Constructs gOv011_WalkGrid before the program starts (its list has no memory yet) and registers
 * its destructor. src/overlay005/sinit_ov005_021b16e4.c explains the pattern.
 *
 * It is assembly because C ends in a jump to __register_global_object here, where the original
 * has a call and a return. The number is data_ov011_021d4800 once more: the assembler would put
 * two loads of the same name into one pool entry, and the original has two. */
#include <runtime/sinit.h>

extern void *Ov011_DestructGrid(void *grid);

extern char data_ov011_021d4800[];
extern char gOv011_WalkGrid[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov011_021d3620(void) {
    stmdb sp!, {r3, lr}
    ldr  r3, =data_ov011_021d4800
    mov  ip, #0x0
    ldr  r0, =gOv011_WalkGrid
    ldr  r1, =Ov011_DestructGrid
    ldr  r2, =0x021d4800
    str  ip, [r3, #0xc]
    bl   __register_global_object
    ldmia sp!, {r3, pc}
}

#pragma section INIT end

#include "game/ov011_core.h"
#include "game/destructor.h"
/* Constructs gOv011_WalkGrid before the program starts (its list has no memory yet) and registers
 * its destructor. src/overlay005/sinit_ov005_021b16e4.c explains the pattern.
 *
 * It is assembly because C ends in a jump to __register_global_object here, where the original
 * has a call and a return. The number is gOv011_WalkGridDestructor once more: the assembler would put
 * two loads of the same name into one pool entry, and the original has two. */
#include <runtime/sinit.h>

struct WalkGrid;
extern struct WalkGrid *Ov011_DestructGrid(struct WalkGrid *grid);

extern DestructorNode gOv011_WalkGridDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov011_021d3620(void) {
    stmdb sp!, {r3, lr}
    ldr  r3, =gOv011_WalkGridDestructor
    mov  ip, #0x0
    ldr  r0, =gOv011_WalkGrid
    ldr  r1, =Ov011_DestructGrid
    ldr  r2, =0x021d4800
    str  ip, [r3, #0xc]
    bl   __register_global_object
    ldmia sp!, {r3, pc}
}

#pragma section INIT end

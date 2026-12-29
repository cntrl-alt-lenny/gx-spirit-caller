/* Constructs gOv010_Tutorial when the overlay is loaded, that is its two buttons and the cursor,
 * and registers the destructor. Probably C++ in the original (a guess); as C the compiler does not
 * keep the address of the object in r4, so the instructions are written out. */

#include "../game/ov010_tutorial.h"
#include "../game/ov010_destructors.h"
#include <runtime/sinit.h>

#include "../game/ov010_core.h"

struct Tutorial;
extern struct Tutorial *Ov010_DestructTutorial(struct Tutorial *tutorial);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov010_021b88a8(void) {
    stmdb sp!, {r4, lr}
    ldr  r0, =gOv010_Tutorial+0x34
    ldr  r4, =gOv010_Tutorial
    bl   Ov010_ConstructButton
    ldr  r0, =gOv010_Tutorial+0x58
    bl   Ov010_ConstructButton
    add  r0, r4, #0x84
    bl   Ov010_ConstructCursor
    ldr  r1, =Ov010_DestructTutorial
    ldr  r2, =gOv010_TutorialDestructor
    mov  r0, r4
    bl   __register_global_object
    ldmia sp!, {r4, pc}
}

#pragma section INIT end

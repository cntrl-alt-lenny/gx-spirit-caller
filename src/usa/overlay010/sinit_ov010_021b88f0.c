/* Constructs gOv010_Puzzles when the overlay is loaded, that is its two buttons and the cursor,
 * and registers the destructor. Probably C++ in the original (a guess); as C the compiler does not
 * keep the address of the object in r4, so the instructions are written out. */

#include "../game/ov010_puzzles.h"
#include "../game/ov010_destructors.h"
#include <runtime/sinit.h>

#include "../game/ov010_core.h"

struct Puzzles;
extern struct Puzzles *Ov010_DestructPuzzles(struct Puzzles *puzzles);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov010_021b88f0(void) {
    stmdb sp!, {r4, lr}
    ldr  r0, =gOv010_Puzzles+0x3c
    ldr  r4, =gOv010_Puzzles
    bl   Ov010_ConstructButton
    ldr  r0, =gOv010_Puzzles+0x60
    bl   Ov010_ConstructButton
    add  r0, r4, #0x8c
    bl   Ov010_ConstructCursor
    ldr  r1, =Ov010_DestructPuzzles
    ldr  r2, =gOv010_PuzzlesDestructor
    mov  r0, r4
    bl   __register_global_object
    ldmia sp!, {r4, pc}
}

#pragma section INIT end

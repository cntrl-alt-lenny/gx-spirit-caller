/* __sinit_ov010_021b88a8: 0x48 sinit outlier — three ctors then register-dtor.
 *
 * 13 instructions × 4B + 5 literal-pool words × 4B = 72B = 0x48. ✓
 *
 *     char *obj = data_ov010_021b9160;
 *     func_ov010_021b275c(data_ov010_021b9194);
 *     func_ov010_021b275c(data_ov010_021b91b8);
 *     func_ov010_021b355c(obj + 0x84);
 *     __register_global_object(obj, func_ov010_021b66ec,
 *                              data_ov010_021b90b4);
 *
 * compiles to logically-identical but byte-different code under
 * mwcc -O4,p: r4 is never used (pushed as r3 for alignment instead).
 * mwcc chooses to re-materialise `obj` from the literal pool on each
 * use, and pre-folds `obj + 0x84` into a new pool entry rather than
 * emit the `add r0, r4, #0x84`. Net: same 0x48 size, different
 * register-allocation decisions, no path via plain C to pin r4 as
 * the callee-saved obj cache mwcc's cost heuristic decided against.
 *
 * Inline asm via mwcc's `asm void` keyword pins the instruction
 * stream. The body below is one-to-one with the 13 baserom
 * instructions; mwcc/mwldarm handles the literal-pool layout and
 * relocations exactly the same way they would for a plain `bl` or
 * `ldr =sym` reference.
 */

#include <runtime/sinit.h>
#include "../game/prototypes.h"

extern char data_ov010_021b9160[];
extern char data_ov010_021b90b4[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov010_021b88a8(void) {
    stmdb sp!, {r4, lr}
    ldr  r0, =data_ov010_021b9160+0x34
    ldr  r4, =data_ov010_021b9160
    bl   func_ov010_021b275c
    ldr  r0, =data_ov010_021b9160+0x58
    bl   func_ov010_021b275c
    add  r0, r4, #0x84
    bl   func_ov010_021b355c
    ldr  r1, =func_ov010_021b66ec
    ldr  r2, =data_ov010_021b90b4
    mov  r0, r4
    bl   __register_global_object
    ldmia sp!, {r4, pc}
}

#pragma section INIT end

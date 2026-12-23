/* __sinit_ov010_021b88f0: 0x48 sinit outlier — twin of _021b88a8.
 * Same shape, different addresses, and `obj + 0x8c` (vs +0x84).
 * See sinit_ov010_021b88a8.c for the full disassembly walkthrough
 * and the rationale for using `asm void` instead of plain C.
 */

#include <runtime/sinit.h>

extern void func_ov010_021b275c(void *arg);
extern void func_ov010_021b355c(void *arg);
extern void func_ov010_021b8748(void *obj);

extern char data_ov010_021b9790[];
extern char data_ov010_021b9784[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

asm void __sinit_ov010_021b88f0(void) {
    stmdb sp!, {r4, lr}
    ldr  r0, =data_ov010_021b9790+0x3c
    ldr  r4, =data_ov010_021b9790
    bl   func_ov010_021b275c
    ldr  r0, =data_ov010_021b9790+0x60
    bl   func_ov010_021b275c
    add  r0, r4, #0x8c
    bl   func_ov010_021b355c
    ldr  r1, =func_ov010_021b8748
    ldr  r2, =data_ov010_021b9784
    mov  r0, r4
    bl   __register_global_object
    ldmia sp!, {r4, pc}
}

#pragma section INIT end

/* __sinit_ov004_02209a5c: CodeWarrior per-TU static-initializer stub.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, =gOv004_Dialog       ; ctor argument (the object)
 *     bl    Ov004_ConstructDialog             ; ctor(&obj)
 *     ldr   r0, =gOv004_Dialog
 *     ldr   r1, =Ov004_DestroyDialog        ; dtor to register
 *     ldr   r2, =gOv004_DialogDestructor        ; atexit-chain slot
 *     bl    __register_global_object       ; CW runtime's dtor-chain registrar
 *     ldmia sp!, {r3, pc}
 *
 * Same 0x2c-byte CodeWarrior shape as ov005's `__sinit_*` set.
 */

#include <runtime/sinit.h>

extern void Ov004_ConstructDialog(void *obj);
extern void Ov004_DestroyDialog(void *obj);

extern char gOv004_DialogDestructor[];
extern char gOv004_Dialog[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov004_02209a5c(void) {
    Ov004_ConstructDialog(gOv004_Dialog);
    __register_global_object(gOv004_Dialog, Ov004_DestroyDialog, gOv004_DialogDestructor);
}

#pragma section INIT end

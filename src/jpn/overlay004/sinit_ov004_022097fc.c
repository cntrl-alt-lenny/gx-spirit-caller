/* __sinit_ov004_022097fc: CodeWarrior per-TU static-initializer stub.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, =data_ov004_02291388       ; ctor argument (the object)
 *     bl    func_ov004_021d8554             ; ctor(&obj)
 *     ldr   r0, =data_ov004_02291388
 *     ldr   r1, =func_ov004_021d8558        ; dtor to register
 *     ldr   r2, =data_ov004_0229137c        ; atexit-chain slot
 *     bl    __register_global_object       ; CW runtime's dtor-chain registrar
 *     ldmia sp!, {r3, pc}
 *
 * The last unmatched `__sinit_*` outlier in the named tier — closes
 * named to 39/39. Lives in ov004 (failing-module), so was historically
 * deferred. Cross-file drift check (#185) makes attempting it safer.
 *
 * Same 0x2c-byte CodeWarrior shape as ov005's `__sinit_*` set.
 */

#include <runtime/sinit.h>

extern void func_ov004_021d8554(void *obj);
extern void func_ov004_021d8558(void *obj);

extern char data_ov004_0229137c[];
extern char data_ov004_02291388[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov004_022097fc(void) {
    func_ov004_021d8554(data_ov004_02291388);
    __register_global_object(data_ov004_02291388, func_ov004_021d8558, data_ov004_0229137c);
}

#pragma section INIT end

/* __sinit_ov005_021b15dc: CodeWarrior per-TU static-initializer stub.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, =gOv005_ScrollBar      ; address of the constructed object
 *     bl    func_ov005_021aa3c4           ; ctor(&obj)
 *     ldr   r0, =gOv005_ScrollBar
 *     ldr   r1, =func_ov005_021aa3c8      ; dtor to register
 *     ldr   r2, =data_ov005_021b1c40      ; atexit-chain slot
 *     bl    __register_global_object     ; CW runtime's dtor-chain registrar
 *     ldmia sp!, {r3, pc}
 *
 * The 0x2c-byte pattern mwcc emits for every non-trivial C++ global
 * object: construct, then enqueue the destructor via
 * __register_global_object (one shared function in ARM9 main, addr
 * 0x020b4200, called by all 44 `__sinit_*` shells across 15 overlays
 * — see libs/runtime/README.md).
 *
 * The `#pragma define_section` / `#pragma section ... begin/end`
 * pair is the mwcc-ARM native form (same syntax NitroSDK uses for
 * its own `.sinit` hook in include/nitro/sinit.h) to route a symbol
 * into a specific ELF section — here, `.init`.
 */

#include <runtime/sinit.h>

extern void func_ov005_021aa3c4(void *obj);
extern void func_ov005_021aa3c8(void *obj);

extern char data_ov005_021b1c40[];
extern char gOv005_ScrollBar[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b15dc(void) {
    func_ov005_021aa3c4(gOv005_ScrollBar);
    __register_global_object(gOv005_ScrollBar, func_ov005_021aa3c8, data_ov005_021b1c40);
}

#pragma section INIT end

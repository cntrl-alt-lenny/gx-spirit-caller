/* Entry sets up separate stacks for supervisor, IRQ and system modes.
 * It hands control to main with lr set to 0xffff0000. */

#include "../game/runtime_state.h"
#include "../game/prototypes.h"

extern void init_cp15(void);
extern void INITi_CpuClear32(int value, void *dst, int size);
extern void MIi_UncompressBackward(int count);
extern void do_autoload(void);
extern void OS_IrqHandler(void);

extern char gDtcmStart[];
extern char BuildInfo[];

asm void Entry(void) {
    nofralloc
    mov  ip, #0x4000000
    str  ip, [ip, #0x208]
waitForScanlineZero:
    ldrh r0, [ip, #0x6]
    cmp  r0, #0x0
    bne  waitForScanlineZero
    bl   init_cp15
    mov  r0, #0x13
    msr  cpsr_c, r0
    ldr  r0, =gDtcmStart
    add  r0, r0, #0x3fc0
    mov  sp, r0
    mov  r0, #0x12
    msr  cpsr_c, r0
    ldr  r0, =gDtcmStart
    add  r0, r0, #0x3fc0
    sub  r0, r0, #0x40
    sub  sp, r0, #0x4
    tst  sp, #0x4
    subeq sp, sp, #0x4
    ldr  r1, =0x400
    sub  r1, r0, r1
    mov  r0, #0x1f
    msr  cpsr_fsxc, r0
    sub  sp, r1, #0x4
    mov  r0, #0x0
    ldr  r1, =gDtcmStart
    mov  r2, #0x4000
    bl   INITi_CpuClear32
    mov  r0, #0x0
    ldr  r1, =0x5000000
    mov  r2, #0x400
    bl   INITi_CpuClear32
    mov  r0, #0x200
    ldr  r1, =0x7000000
    mov  r2, #0x400
    bl   INITi_CpuClear32
    ldr  r1, =BuildInfo
    ldr  r0, [r1, #0x14]
    bl   MIi_UncompressBackward
    bl   do_autoload
    ldr  r0, =BuildInfo
    ldr  r1, [r0, #0xc]
    ldr  r2, [r0, #0x10]
    mov  r3, r1
    mov  r0, #0x0
clearBss:
    cmp  r1, r2
    strlo r0, [r1], #0x4
    blo  clearBss
    bic  r1, r3, #0x1f
invalidateCacheLines:
    mcr  p15, 0, r0, c7, c10, 4
    mcr  p15, 0, r1, c7, c5, 1
    mcr  p15, 0, r1, c7, c14, 1
    add  r1, r1, #0x20
    cmp  r1, r2
    blt  invalidateCacheLines
    ldr  r1, =0x27fff9c
    str  r0, [r1, #0x0]
    ldr  r1, =gDtcmStart
    add  r1, r1, #0x3fc0
    add  r1, r1, #0x3c
    ldr  r0, =OS_IrqHandler
    str  r0, [r1, #0x0]
    bl   Runtime_EntryStub
    bl   Runtime_BeforeStaticInitStub
    bl   __call_static_initializers
    ldr  r1, =main
    ldr  lr, =0xffff0000
    tst  sp, #0x4
    subne sp, sp, #0x4
    bx   r1
}

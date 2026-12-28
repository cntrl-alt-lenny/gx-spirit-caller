/* Entry: CRT entrypoint, ARM-mode, 0x13c bytes.
 *
 * Called by the NDS ROM header's ARM9 reset vector. Does the full
 * startup sequence: polls a hardware register for sync, runs the
 * CP15/MPU setup thunk (init_cp15), sets up three separate
 * stacks for SVC / IRQ / SYS CPU modes, zeros main RAM / WRAM / ITCM
 * regions, invalidates the data/instruction cache, patches the IRQ
 * vector table to jump to OS_IrqHandler, runs three runtime init
 * hooks, then tail-calls `main` with `lr = 0xffff0000` so that if
 * main ever returns the CPU jumps into the BIOS exception area.
 *
 *         mov r0, #0x0                   ; fill value = 0
 *         ldr r1, =data_027e0000         ; dst = main RAM base
 *         mov r2, #0x4000                ; count = 0x4000 bytes
 *         bl INITi_CpuClear32               ; memset
 *         mov r0, #0x0
 *         ldr r1, =0x5000000             ; dst = palette RAM
 *         mov r2, #0x400
 *         bl INITi_CpuClear32
 *         mov r0, #0x200                 ; fill = 0x200
 *         ldr r1, =0x7000000             ; dst = OAM
 *         mov r2, #0x400
 *         bl INITi_CpuClear32
 */

#include "../game/prototypes.h"

extern void init_cp15(void);
extern void INITi_CpuClear32(int value, void *dst, int size);
extern void MIi_UncompressBackward(int count);
extern void do_autoload(void);
extern void __call_static_initializers(void);
extern void OS_IrqHandler(void);

extern char data_027e0000[];
extern char BuildInfo[];

asm void Entry(void) {
    nofralloc
    mov  ip, #0x4000000
    str  ip, [ip, #0x208]
wait_sync:
    ldrh r0, [ip, #0x6]
    cmp  r0, #0x0
    bne  wait_sync
    bl   init_cp15
    mov  r0, #0x13
    msr  cpsr_c, r0
    ldr  r0, =data_027e0000
    add  r0, r0, #0x3fc0
    mov  sp, r0
    mov  r0, #0x12
    msr  cpsr_c, r0
    ldr  r0, =data_027e0000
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
    ldr  r1, =data_027e0000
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
bss_clear:
    cmp  r1, r2
    strlo r0, [r1], #0x4
    blo  bss_clear
    bic  r1, r3, #0x1f
cache_inv:
    mcr  p15, 0, r0, c7, c10, 4
    mcr  p15, 0, r1, c7, c5, 1
    mcr  p15, 0, r1, c7, c14, 1
    add  r1, r1, #0x20
    cmp  r1, r2
    blt  cache_inv
    ldr  r1, =0x27fff9c
    str  r0, [r1, #0x0]
    ldr  r1, =data_027e0000
    add  r1, r1, #0x3fc0
    add  r1, r1, #0x3c
    ldr  r0, =OS_IrqHandler
    str  r0, [r1, #0x0]
    bl   Runtime_EntryStub
    bl   func_02000b64
    bl   __call_static_initializers
    ldr  r1, =main
    ldr  lr, =0xffff0000
    tst  sp, #0x4
    subne sp, sp, #0x4
    bx   r1
}

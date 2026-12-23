; func_ov004_021e3a0c - byte-exact ARM disassembly of EUR overlay 4.

        .text
        .extern data_ov004_02208fb0
        .extern data_ov004_02293b5c
        .extern func_ov004_021e3924
        .extern func_ov004_021e7f04
        .extern func_ov004_021fedac
        .extern func_ov004_021fee8c
        .extern func_ov004_021ff18c
        .global func_ov004_021e3a0c
        .arm
func_ov004_021e3a0c:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x14
    mov r4, r0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021ff18c
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    mov r1, r4
    bl func_ov004_021e7f04
    mov r4, r0
    bl func_ov004_021e3924
    ldr r3, _LIT1
    mov r1, #0x2
    ldrh r2, [r3, #0x6]
    str r2, [sp]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    str r4, [sp, #0xc]
    mov r0, r5
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    bl func_ov004_021fee8c
    mov r0, r5
    bl func_ov004_021fedac
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_02293b5c
_LIT1: .word data_ov004_02208fb0

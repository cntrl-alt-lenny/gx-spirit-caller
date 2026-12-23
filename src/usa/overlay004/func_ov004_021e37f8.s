; func_ov004_021e37f8 - byte-exact ARM disassembly of USA overlay 4.

        .text
        .extern data_ov004_02208d50
        .extern data_ov004_022938fc
        .extern func_ov004_021e3710
        .extern func_ov004_021e7cf0
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fef2c
        .global func_ov004_021e37f8
        .arm
func_ov004_021e37f8:
    stmdb sp!, {r4, r5, lr}
    sub sp, sp, #0x14
    mov r4, r0
    mov r0, #0x0
    mov r1, r0
    bl func_ov004_021fef2c
    ldr r1, _LIT0
    mov r5, r0
    ldr r0, [r1]
    mov r1, r4
    bl func_ov004_021e7cf0
    mov r4, r0
    bl func_ov004_021e3710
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
    bl func_ov004_021fec2c
    mov r0, r5
    bl func_ov004_021feb4c
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, pc}
_LIT0: .word data_ov004_022938fc
_LIT1: .word data_ov004_02208d50

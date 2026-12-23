; func_ov004_021e3730 - byte-exact ARM disassembly of JPN overlay 4.

        .text
        .extern data_ov004_02208d58
        .extern data_ov004_02208d78
        .extern data_ov004_02208d7a
        .extern data_ov004_022938fc
        .extern func_ov004_021e3710
        .extern func_ov004_021e76bc
        .extern func_ov004_021e7cf0
        .extern func_ov004_021feb4c
        .extern func_ov004_021fec2c
        .extern func_ov004_021fed70
        .extern func_ov004_021fef2c
        .global func_ov004_021e3730
        .arm
func_ov004_021e3730:
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x10
    mov r5, r0
    mov r0, #0x0
    mov r6, r1
    mov r1, r0
    bl func_ov004_021fef2c
    ldr r1, _LIT0
    mov r4, r0
    ldr r0, [r1]
    mov r1, r6
    bl func_ov004_021e7cf0
    mov r6, r0
    bl func_ov004_021e3710
    ldr r3, _LIT1
    mov r1, #0x2
    ldrh r2, [r3, #0x6]
    str r2, [sp]
    str r1, [sp, #0x4]
    str r0, [sp, #0x8]
    str r6, [sp, #0xc]
    ldrh r1, [r3]
    ldrh r2, [r3, #0x2]
    ldrh r3, [r3, #0x4]
    mov r0, r4
    bl func_ov004_021fec2c
    bl func_ov004_021e76bc
    mov r6, r0
    bl func_ov004_021e76bc
    ldr r1, _LIT2
    mov r3, r0, lsl #0x2
    str r1, [sp]
    ldr r1, _LIT3
    ldr r2, _LIT4
    str r5, [sp, #0x4]
    mov ip, r6, lsl #0x2
    ldrh r2, [r2, r3]
    ldrh r1, [r1, ip]
    mov r0, r4
    mov r3, #0x2
    bl func_ov004_021fed70
    mov r0, r4
    bl func_ov004_021feb4c
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, pc}
_LIT0: .word data_ov004_022938fc
_LIT1: .word data_ov004_02208d58
_LIT2: .word 0x00000209
_LIT3: .word data_ov004_02208d78
_LIT4: .word data_ov004_02208d7a
